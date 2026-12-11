#include <vxWorks.h>
#include <stdio.h>
#include <stdlib.h>
#include <tipc\tipc.h>
#include <sys\stat.h>


#define DCFG_DEVICE_ID		0U

#define SLCR_LOCK	0xF8000004 /**< SLCR Write Protection Lock */
#define SLCR_UNLOCK	0xF8000008 /**< SLCR Write Protection Unlock */
#define SLCR_LVL_SHFTR_EN 0xF8000900 /**< SLCR Level Shifters Enable */
#define SLCR_PCAP_CLK_CTRL 0xF8000000 + 0x168 /**< SLCR
					* PCAP clock control register address
					*/

#define SLCR_PCAP_CLK_CTRL_EN_MASK 0x1
#define SLCR_LOCK_VAL	0x767B
#define SLCR_UNLOCK_VAL	0xDF0D

#define SWAP32(X)		((((X)&0xFF000000)>>24)|(((X)&0xFF0000)>>8)|(((X)&0xFF00)<<8)|(((X)&0xFF)<<24))



u32 PartialCfg = 0;



typedef struct {
	u16 DeviceId;		/**< Unique ID of device */
	u32 BaseAddr;		/**< Base address of the device */
} XDcfg_Config;

XDcfg_Config XDcfg_ConfigTable[] =
{
	{
		0U,
		0xF8007000U
	}
};

typedef void (*XDcfg_IntrHandler) (void *CallBackRef, u32 Status);

typedef struct {
	XDcfg_Config Config;	/**< Hardware Configuration */
	u32 IsReady;		/**< Device is initialized and ready */
	u32 IsStarted;		/**< Device Configuration Interface
				  * is running
				  */
	XDcfg_IntrHandler StatusHandler;  /* Event handler function */
	void *CallBackRef;	/* Callback reference for event handler */
} XDcfg;

XDcfg DcfgInstance;		/* Device Configuration Interface Instance */

int XDcfgPolledExample(XDcfg * DcfgInstance, u16 DeviceId, int dataSize);















XDcfg_Config *XDcfg_LookupConfig(u16 DeviceId)
{
	extern XDcfg_Config XDcfg_ConfigTable[];
	XDcfg_Config *CfgPtr = NULL;
	u32 Index;

	for (Index = 0U; Index < 1U; Index++) {
		if (XDcfg_ConfigTable[Index].DeviceId == DeviceId) {
			CfgPtr = &XDcfg_ConfigTable[Index];
			break;
		}
	}

	return (CfgPtr);
}

int XDcfg_CfgInitialize(XDcfg *InstancePtr, XDcfg_Config *ConfigPtr, u32 EffectiveAddress)
{
	if (InstancePtr->IsStarted == 0x22222222U) {
		return 5;
	}

	/*
	 * Copy configuration into instance.
	 */
	InstancePtr->Config.DeviceId = ConfigPtr->DeviceId;

	/*
	 * Save the base address pointer such that the registers of the block
	 * can be accessed and indicate it has not been started yet.
	 */
	InstancePtr->Config.BaseAddr = EffectiveAddress;
	InstancePtr->IsStarted = 0;


	/* Unlock the Device Configuration Interface */
	*((unsigned int *)(InstancePtr->Config.BaseAddr + 0x34)) = 0x757BDF0D;

	/*
	 * Indicate the instance is ready to use, successfully initialized.
	 */
	InstancePtr->IsReady = 0x11111111U;

	return 0;
}

int XDcfg_SelfTest(XDcfg *InstancePtr)
{
	u32 OldCfgReg;
	u32 CfgReg;
	int Status = 0;
	
	OldCfgReg = *(unsigned int *)(InstancePtr->Config.BaseAddr);
	
	*((unsigned int *)(InstancePtr->Config.BaseAddr)) = (OldCfgReg | 0x10);

	CfgReg = *(unsigned int *)(InstancePtr->Config.BaseAddr);

	if ((CfgReg & 0x10) != 0x10) {

		Status = 1;
	}

	/*
	 * Restore the original values of the register
	 */
	*((unsigned int *)(InstancePtr->Config.BaseAddr)) = (OldCfgReg | CfgReg);

	return Status;
}

void XDcfg_EnablePCAP(XDcfg *InstancePtr)
{
	u32 CtrlReg;
	
	CtrlReg = *(unsigned int *)(InstancePtr->Config.BaseAddr);

	*((unsigned int *)(InstancePtr->Config.BaseAddr)) = (CtrlReg | 0x04000000);

}

void XDcfg_IntrClear(XDcfg *InstancePtr, u32 Mask)
{
	*((unsigned int *)(InstancePtr->Config.BaseAddr + 0x0c)) = (Mask);

}

u32 XDcfg_IsDmaBusy(XDcfg *InstancePtr)
{

	u32 RegData;
	
	/* Read the PCAP status register for DMA status */
	RegData = *(unsigned int *)(InstancePtr->Config.BaseAddr + 0x14);
	
	if ((RegData & 0x80000000) == 0x80000000){
		return 0;
	}

	return 1;
}

void XDcfg_SetControlRegister(XDcfg *InstancePtr, u32 Mask)
{
	u32 CtrlReg;

	CtrlReg = *(unsigned int *)(InstancePtr->Config.BaseAddr + 0x00);

	*((unsigned int *)(InstancePtr->Config.BaseAddr + 0x00)) = (CtrlReg | Mask);

}

void XDcfg_InitiateDma(XDcfg *InstancePtr, u32 SourcePtr, u32 DestPtr,
				u32 SrcWordLength, u32 DestWordLength)
{

	*((unsigned int *)(InstancePtr->Config.BaseAddr + 0x18)) = (SourcePtr);

	*((unsigned int *)(InstancePtr->Config.BaseAddr + 0x1c)) = (DestPtr);

	*((unsigned int *)(InstancePtr->Config.BaseAddr + 0x20)) = (SrcWordLength);

	*((unsigned int *)(InstancePtr->Config.BaseAddr + 0x24)) = (DestWordLength);
}

u32 XDcfg_IntrGetEnabled(XDcfg *InstancePtr)
{
	/*
	 * Return the value read from the Interrupt Mask Register.
	 */
	return (~ *(unsigned int *)(InstancePtr->Config.BaseAddr + 0x10));
}

void XDcfg_IntrDisable(XDcfg *InstancePtr, u32 Mask)
{
	u32 RegValue;
	/*
	 * Disable the specified interrupts in the Interrupt Mask Register.
	 */
	RegValue = *(unsigned int *)(InstancePtr->Config.BaseAddr + 0x10);
	RegValue |= (Mask & 0x00F7F8EF);
	*((unsigned int *)(InstancePtr->Config.BaseAddr + 0x10)) = (RegValue);
}

void XDcfg_IntrEnable(XDcfg *InstancePtr, u32 Mask)
{
	u32 RegValue;
	/*
	 * Enable the specified interrupts in the Interrupt Mask Register.
	 */
	RegValue = *(unsigned int *)(InstancePtr->Config.BaseAddr + 0x10);
	RegValue &= ~(Mask & 0x00F7F8EF);
	*((unsigned int *)(InstancePtr->Config.BaseAddr + 0x10)) = (RegValue);
}






static u32 XDcfg_PcapReadback(XDcfg *InstancePtr, u32 SourcePtr,
				u32 SrcWordLength, u32 DestPtr,
				u32 DestWordLength)
{
	u32 IntrReg;

	/*
	 * Send READ Frame command to FPGA
	 */
	XDcfg_InitiateDma(InstancePtr, SourcePtr, 0xFFFFFFFF, SrcWordLength, 0);

	/*
	 * Store the enabled interrupts to enable before the actual read
	 * transfer is initiated and Disable all the interrupts temporarily.
	 */
	IntrReg = XDcfg_IntrGetEnabled(InstancePtr);
	XDcfg_IntrDisable(InstancePtr, 0x00F7F8EF);

	/*
	 * Wait till you get the DMA done for the read command sent
	 */
	 while (((*(unsigned int *)(InstancePtr->Config.BaseAddr + 0x0c)) &
			0x00001000) != 0x00001000);
	/*
	 * Enable the previously stored Interrupts .
	 */
	XDcfg_IntrEnable(InstancePtr, IntrReg);

	/*
	 * Initiate the DMA write command.
	 */
	XDcfg_InitiateDma(InstancePtr, 0xFFFFFFFF, (u32)DestPtr, 0, DestWordLength);

	return 0;
}

u32 XDcfg_Transfer(XDcfg *InstancePtr,
			void *SourcePtr, u32 SrcWordLength,
			void *DestPtr, u32 DestWordLength,
			u32 TransferType)
{

	u32 CtrlReg;
	
	if (XDcfg_IsDmaBusy(InstancePtr) == 0) {
		return 21;
	}

	/*
	 * Check whether the fabric is in initialized state
	 */
	if (((*(unsigned int *)(InstancePtr->Config.BaseAddr + 0x14))
			& 0x00000010) == 0) {
		/*
		 * We don't need to check PCFG_INIT to be high for
		 * non-encrypted loopback transfers.
		 */
		if (TransferType != 5) {
			return 1;
		}
	}

	if ((TransferType == 2) || (TransferType == 1)) {

		/* Check for valid source pointer and length */
		if ((!SourcePtr) || (SrcWordLength == 0)) {
			return 15;
		}

		/* Clear internal PCAP loopback */
		CtrlReg = *(unsigned int *)(InstancePtr->Config.BaseAddr + 0x80);
		*((unsigned int *)(InstancePtr->Config.BaseAddr + 0x80)) = (CtrlReg & ~0x00000010);

		if (TransferType == 1) {
			/*
			 * Clear QUARTER_PCAP_RATE_EN bit
			 * so that the PCAP data is transmitted every clock
			 */
			CtrlReg = *(unsigned int *)(InstancePtr->Config.BaseAddr + 0x00);

			*((unsigned int *)(InstancePtr->Config.BaseAddr + 0x00)) = (CtrlReg & ~0x02000000);
			

		}
		if (TransferType == 2) {
			/*
			 * AES engine handles only 8 bit data every clock cycle.
			 * Hence, Encrypted PCAP data which is 32 bit data can
			 * only be sent in every 4 clock cycles. Set the control
			 * register QUARTER_PCAP_RATE_EN bit to achieve this
			 * operation.
			 */
			XDcfg_SetControlRegister(InstancePtr, 0x02000000);
		}

		XDcfg_InitiateDma(InstancePtr, (u32)SourcePtr, (u32)DestPtr, SrcWordLength, DestWordLength);

	}

	if (TransferType == 3) {

		if ((!DestPtr) || (DestWordLength == 0)) {

			return 15;
		}

		/* Clear internal PCAP loopback */
		CtrlReg = *(unsigned int *)(InstancePtr->Config.BaseAddr + 0x80);
		*((unsigned int *)(InstancePtr->Config.BaseAddr + 0x80)) = (CtrlReg & ~0x00000010);

		/*
		 * For PCAP readback of FPGA configuration register or memory,
		 * the read command is first sent (written) to the FPGA fabric
		 * which responds by returning the required read data. Read data
		 * from the FPGA is captured if pcap_radata_v is active.A DMA
		 * read transfer is required to obtain the readback command,
		 * which is then sent to the FPGA, followed by a DMA write
		 * transfer to support this mode of operation.
		 */
		return XDcfg_PcapReadback(InstancePtr, (u32)SourcePtr, SrcWordLength, (u32)DestPtr, DestWordLength);
	}


	if ((TransferType == 4) || (TransferType == 5)) {

		if ((!SourcePtr) || (SrcWordLength == 0) || (!DestPtr) || (DestWordLength == 0)) {
			return 15;
		}

		if (TransferType == 5) {
			/* Enable internal PCAP loopback */
			CtrlReg = *(unsigned int *)(InstancePtr->Config.BaseAddr + 0x80);
			*((unsigned int *)(InstancePtr->Config.BaseAddr + 0x80)) = (CtrlReg | 0x00000010);

			/*
			 * Clear QUARTER_PCAP_RATE_EN bit
			 * so that the PCAP data is transmitted every clock
			 */
			CtrlReg = *(unsigned int *)(InstancePtr->Config.BaseAddr + 0x00);

			*((unsigned int *)(InstancePtr->Config.BaseAddr + 0x00)) = (CtrlReg & ~0x02000000);

		}
		if (TransferType == 4) {
			/* Clear internal PCAP loopback */
			CtrlReg = *(unsigned int *)(InstancePtr->Config.BaseAddr + 0x80);
			*((unsigned int *)(InstancePtr->Config.BaseAddr + 0x80)) = (CtrlReg & ~0x00000010);

			/*
			 * Set the QUARTER_PCAP_RATE_EN bit
			 * so that the PCAP data is transmitted every 4 clock
			 * cycles, this is required for encrypted data.
			 */
			XDcfg_SetControlRegister(InstancePtr,
					0x02000000);
		}

		XDcfg_InitiateDma(InstancePtr, (u32)SourcePtr,
				(u32)DestPtr, SrcWordLength, DestWordLength);
	}

	return 0;
}

u32 XDcfg_IntrGetStatus(XDcfg *InstancePtr)
{
	/*
	 * Return the value read from the Interrupt Status register.
	 */
	return *(unsigned int *)(InstancePtr->Config.BaseAddr + 0x0c);
}

void writeDDR(unsigned int *buf,int len)
{
	int i;
	unsigned int data;
	
	for(i = 0; i < len; i++)
	{
		data = *(buf + i);
		data = SWAP32(data);
		*((unsigned int *)(0x20000000 + i * 4)) = data;
	}
}

void resetPL(void)
{
	u32 ctrl_reg = 0;
	
	ctrl_reg = *(unsigned int *)(0xF8007000);
	*((unsigned int *)(0xF8007000)) = (ctrl_reg | 0x40000000);
	
	ctrl_reg = *(unsigned int *)(0xF8007000);
	*((unsigned int *)(0xF8007000)) = (ctrl_reg & ~0x40000000);
	
	ctrl_reg = *(unsigned int *)(0xF8007000 + 0x14);
	while((ctrl_reg & 0x00000010) == 1)
	{
		ctrl_reg = *(unsigned int *)(0xF8007000 + 0x14);
	}
	
	ctrl_reg = *(unsigned int *)(0xF8007000);
	*((unsigned int *)(0xF8007000)) = (ctrl_reg | 0x40000000);
	
	ctrl_reg = *(unsigned int *)(0xF8007000 + 0x14);
	while((ctrl_reg & 0x00000010) == 0)
	{
		ctrl_reg = *(unsigned int *)(0xF8007000 + 0x14);
	}
	
	printf("PL program erased!!!\n");
}






int getBit(char *fileName)
{
	int Status;
	int dataDev = 0;
	int dataSize = 0;
	char *fileData = NULL;
	struct stat buf;
	FILE *fp = NULL;
	
	
	
	/*
	 * *************************************************************************************
	 */
	
	
	
	stat(fileName, &buf);
	
	fileData = malloc(buf.st_size);
	fp = fopen(fileName, "rb");
	fread(fileData, buf.st_size, 1, fp);
	printf("pl load size:%d\n",buf.st_size);
	
	for(;dataDev < 512; dataDev++)
	{
		if((*(fileData + dataDev) == 0xFF) && (*(fileData + dataDev + 1) == 0xFF) && (*(fileData + dataDev + 2) == 0xFF) && (*(fileData + dataDev + 3) == 0xFF))
		{
			break;
		}
	}
	if(dataDev == 512)
	{
		printf("file error\n");
		return 1;
	}
	if((buf.st_size - dataDev)%4 == 0)
	{
		dataSize = (buf.st_size - dataDev)/4;
	}
	else
	{
		dataSize = (buf.st_size - dataDev)/4 + 1;
	}
	
	fileData = fileData + dataDev;
	writeDDR((unsigned int *)fileData,dataSize);
	
	free(fileData);
	fclose(fp);
	
	
	
	/*
	 * ***********************************************************************************
	 */
	
	
	
	resetPL();
	
	Status = XDcfgPolledExample(&DcfgInstance, DCFG_DEVICE_ID, dataSize);
	if (Status != 0) {
		printf("Dcfg Polled Example Test Failed\r\n");
		return 1;
	}

	printf("Successfully ran Dcfg Polled Example Test\r\n");
	return 0;
}

int XDcfgPolledExample(XDcfg *DcfgInstPtr, u16 DeviceId, int dataSize)
{
	int Status;
	u32 IntrStsReg = 0;
	u32 StatusReg;
	
	XDcfg_Config *ConfigPtr;
	

	
	ConfigPtr = XDcfg_LookupConfig(DeviceId);
	
	Status = XDcfg_CfgInitialize(DcfgInstPtr, ConfigPtr, ConfigPtr->BaseAddr);
	if (Status != 0) {
		return 1;
	}


	Status = XDcfg_SelfTest(DcfgInstPtr);
	if (Status != 0) {
		return 1;
	}

	/*
	 * Check first time configuration or partial reconfiguration
	 */
	IntrStsReg = *(unsigned int *)(DcfgInstPtr->Config.BaseAddr + 0x0c);
	if (IntrStsReg & 0x00002000) {
		PartialCfg = 1;
	}

	/*
	 * Enable the pcap clock.
	 */
	StatusReg = *(unsigned int *)(SLCR_PCAP_CLK_CTRL);
	if (!(StatusReg & SLCR_PCAP_CLK_CTRL_EN_MASK)) {
		*((unsigned int *)(SLCR_UNLOCK)) = (SLCR_UNLOCK_VAL);
		*((unsigned int *)(SLCR_PCAP_CLK_CTRL)) = (StatusReg | SLCR_PCAP_CLK_CTRL_EN_MASK);
		*((unsigned int *)(SLCR_LOCK)) = (SLCR_LOCK_VAL);
	}

	/*
	 * Disable the level-shifters from PS to PL.
	 */
	if (!PartialCfg) {
		*((unsigned int *)(SLCR_UNLOCK)) = (SLCR_UNLOCK_VAL);
		*((unsigned int *)(SLCR_LVL_SHFTR_EN)) = (0xA);
		*((unsigned int *)(SLCR_LOCK)) = (SLCR_LOCK_VAL);
	}

	/*
	 * Select PCAP interface for partial reconfiguration
	 */
	if (PartialCfg) {
		XDcfg_EnablePCAP(DcfgInstPtr);
		XDcfg_SetControlRegister(DcfgInstPtr, 0x08000000);
	}

	/*
	 * Clear the interrupt status bits
	 */
	XDcfg_IntrClear(DcfgInstPtr, (0x00000004 | 0x00001000 | 0x00002000));

	/* Check if DMA command queue is full */
	StatusReg = *(unsigned int *)(DcfgInstPtr->Config.BaseAddr + 0x14);
	if ((StatusReg & 0x80000000) == 0x80000000) {
		return 1;
	}

	/*
	 * Download bitstream in non secure mode
	 */
	XDcfg_Transfer(DcfgInstPtr, (u8 *)(0x20000001), dataSize, (u8 *)0xFFFFFFFF, 0, 1);

	/* Poll IXR_DMA_DONE */
	IntrStsReg = XDcfg_IntrGetStatus(DcfgInstPtr);
	while ((IntrStsReg & 0x00002000) != 0x00002000) {
		IntrStsReg = XDcfg_IntrGetStatus(DcfgInstPtr);
	}

	if (PartialCfg) {
		/* Poll IXR_D_P_DONE */
		while ((IntrStsReg & 0x00001000) !=
				0x00001000) {
			IntrStsReg = XDcfg_IntrGetStatus(DcfgInstPtr);
		}
	} else {
		/* Poll IXR_PCFG_DONE */
		while ((IntrStsReg & 0x00000004) !=
				0x00000004) {
			IntrStsReg = XDcfg_IntrGetStatus(DcfgInstPtr);
		}
		/*
		 * Enable the level-shifters from PS to PL.
		 */
		*((unsigned int *)(SLCR_UNLOCK)) = (SLCR_UNLOCK_VAL);
		*((unsigned int *)(SLCR_LVL_SHFTR_EN)) = (0xF);
		*((unsigned int *)(SLCR_LOCK)) = (SLCR_LOCK_VAL);
	}
	
	return 0;
}





































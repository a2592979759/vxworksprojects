#include "uartlite.h"



static void Xil_Out32( unsigned int Addr, unsigned int Value)
{
	volatile unsigned int *LocalAddr = (volatile unsigned int *)Addr;
	*LocalAddr = Value;
}
static  unsigned int Xil_In32( unsigned int Addr)
{
	return *(volatile unsigned int *) Addr;
}

int XUartLite_Initialize(unsigned int offset)
{


	/* Write to the control register to disable the interrupts, don't
	 * reset the FIFOs are the user may want the data that's present
	 */
	Xil_Out32(XPAR_UARTLITE_BASEADDR + offset + XUL_CONTROL_REG_OFFSET,0);


	return 0;
}

int XUartLite_SelfTest(unsigned int offset)
{
	unsigned int Register;
	unsigned int StatusRegister;
	/*
	 * Reset the FIFO's before reading the status register.
	 * It is likely that the Uartlite IP may not always have an 
	 * empty Tx and Rx FIFO when a selftest is performed if more than one 
	 * uartlite instance is present in the h/w design.
	 */

	/*
	 * Read the status register 1st such that the next write to the control
	 * register won't destroy the state of the interrupt enable bit
	 */
	Register = Xil_In32(XPAR_UARTLITE_BASEADDR + offset + XUL_STATUS_REG_OFFSET);

	/*
	 * Mask off the interrupt enable bit to maintain it's state.
	 */
	Register &= XUL_SR_INTR_ENABLED;

	/*
	 * Write to the control register to reset both FIFOs, these bits are
	 * self-clearing such that there's no need to clear them
	 */
	Xil_Out32(XPAR_UARTLITE_BASEADDR + offset + XUL_CONTROL_REG_OFFSET,
			Register | XUL_CR_FIFO_TX_RESET | XUL_CR_FIFO_RX_RESET);

	/*
	 * Read the Status register value to check if it is the correct value
	 * after a reset
	 */
	StatusRegister = Xil_In32(XPAR_UARTLITE_BASEADDR + offset + XUL_STATUS_REG_OFFSET);
	/*
	 * If the status register is any other value other than
	 * XUL_SR_TX_FIFO_EMPTY then the test is a failure since this is
	 * the not the value after reset
	 */
	if (StatusRegister != XUL_SR_TX_FIFO_EMPTY) {
		return -1;
	}
	return 0;
}

static unsigned int XUartLite_SendBuffer(unsigned char* DataBufferPtr,unsigned int NumBytes,unsigned int offset)
{
	unsigned int SentCount = 0;
	unsigned char StatusRegister;
	unsigned char IntrEnableStatus;
	int i = 0;
	for(i = 0; i < NumBytes; i++)
	{
//		printf("DataBufferPtr[%d]: %X\n",i,DataBufferPtr[i]);
	}
	/*
	 * Read the status register to determine if the transmitter is full
	 */
	StatusRegister = Xil_In32(XPAR_UARTLITE_BASEADDR + offset + XUL_STATUS_REG_OFFSET);

	/*
	 * Enter a critical region by disabling all the UART interrupts to allow
	 * this call to stop a previous operation that may be interrupt driven
	 */
	StatusRegister = Xil_In32(XPAR_UARTLITE_BASEADDR + offset + XUL_STATUS_REG_OFFSET);
	Xil_Out32(XPAR_UARTLITE_BASEADDR + offset + XUL_CONTROL_REG_OFFSET, 0);

	/*
	 * Save the status register contents to restore the interrupt enable
	 * register to it's previous value when that the critical region is
	 * exited
	 */
	IntrEnableStatus = StatusRegister;

	/*
	 * Fill the FIFO from the the buffer that was specified
	 * 判断发送FIFO是否为空 并且 数据是否每发送完
	 */
	while( ( (StatusRegister & XUL_SR_TX_FIFO_FULL) == 0 ) && (SentCount < NumBytes) )
	{
		/*发送数据 每次发送一个字节*/
		Xil_Out32(XPAR_UARTLITE_BASEADDR + offset + XUL_TX_FIFO_OFFSET,DataBufferPtr[SentCount]);

		SentCount = SentCount + 1;
		/*发送完一个字节后获取一下状态进行判断*/
		StatusRegister = Xil_In32(XPAR_UARTLITE_BASEADDR + offset + XUL_STATUS_REG_OFFSET);

	}

	/*
	 * Restore the interrupt enable register to it's previous value such
	 * that the critical region is exited
	 */
	IntrEnableStatus &= XUL_CR_ENABLE_INTR;
	Xil_Out32(XPAR_UARTLITE_BASEADDR + offset + XUL_CONTROL_REG_OFFSET,
			IntrEnableStatus);

	return SentCount;	
}
unsigned int XUartLite_Send(unsigned char* DataBufferPtr,unsigned int NumBytes,unsigned int offset)
{
	unsigned int BytesSent;
	unsigned int StatusRegister;

	/*
	 * Enter a critical region by disabling the UART interrupts to allow
	 * this call to stop a previous operation that may be interrupt driven.
	 */
	StatusRegister = Xil_In32(XPAR_UARTLITE_BASEADDR + offset + XUL_STATUS_REG_OFFSET);

	Xil_Out32(XPAR_UARTLITE_BASEADDR + offset + XUL_CONTROL_REG_OFFSET, 0);

	/*
	 * Restore the interrupt enable register to it's previous value such
	 * that the critical region is exited.
	 * This is done here to minimize the amount of time the interrupt is
	 * disabled since there is only one interrupt and the receive could
	 * be filling up while interrupts are blocked.
	 */

	StatusRegister &= XUL_CR_ENABLE_INTR;
	Xil_Out32(XPAR_UARTLITE_BASEADDR + offset + XUL_CONTROL_REG_OFFSET, StatusRegister);

	/*
	 * Send the buffer using the UART and return the number of bytes sent
	 */
	BytesSent = XUartLite_SendBuffer(DataBufferPtr,NumBytes,offset);

	return BytesSent;	
}

static unsigned int XUartLite_ReceiveBuffer(unsigned char *DataBufferPtr,unsigned int NumBytes,unsigned int offset)
{
	unsigned char StatusRegister;
	unsigned char StatusRegisterVal;
	unsigned int ReceivedCount = 0;
	/*
	 * Enter a critical region by disabling all the UART interrupts to allow
	 * this call to stop a previous operation that may be interrupt driven
	 */
	Xil_In32(XPAR_UARTLITE_BASEADDR + offset + XUL_STATUS_REG_OFFSET);
	Xil_Out32(XPAR_UARTLITE_BASEADDR + offset + XUL_CONTROL_REG_OFFSET, 0);
	/*
	 * Loop until there is not more data buffered by the UART or the
	 * specified number of bytes is received
	 */
	while(ReceivedCount < NumBytes)
	{
		/*
		 * Read the Status Register to determine if there is any data in
		 * the receiver/FIFO
		 */
		StatusRegister = Xil_In32(XPAR_UARTLITE_BASEADDR + offset + XUL_STATUS_REG_OFFSET);
		/*
		 * If there is data ready to be removed, then put the next byte
		 * received into the specified buffer and update the stats to
		 * reflect any receive errors for the byte
		 */
		if (StatusRegister & XUL_SR_RX_FIFO_VALID_DATA)
		{
			/*读取一个字节的数据*/
			DataBufferPtr[ReceivedCount] = Xil_In32(XPAR_UARTLITE_BASEADDR + offset + XUL_RX_FIFO_OFFSET);
//			printf("DataBufferPtr[%d]:%X\n",ReceivedCount,DataBufferPtr[ReceivedCount]);
			ReceivedCount = ReceivedCount + 1;
			/*判断状态寄存器中的值*/
			if(StatusRegister & XUL_SR_OVERRUN_ERROR)
			{
				printf("XUL_SR_OVERRUN_ERROR\n");
			}
			if(StatusRegister & XUL_SR_PARITY_ERROR)
			{
				printf("XUL_SR_PARITY_ERROR\n");
			}
			if(StatusRegister & XUL_SR_FRAMING_ERROR)
			{
				printf("XUL_SR_FRAMING_ERROR\n");
			}
		}
		else
		{
			break;
		}
	}
	/*
	 * Restore the interrupt enable register to it's previous value such
	 * that the critical region is exited
	 */
	StatusRegisterVal &= XUL_CR_ENABLE_INTR;
	Xil_Out32(XPAR_UARTLITE_BASEADDR + offset + XUL_CONTROL_REG_OFFSET, StatusRegisterVal);
	return ReceivedCount;
}
unsigned int XUartLite_Recv(unsigned char *DataBufferPtr,unsigned int NumBytes,unsigned int offset)
{
	unsigned int ReceivedCount;
	unsigned int StatusRegister;

	/*
	 * Enter a critical region by disabling all the UART interrupts to allow
	 * this call to stop a previous operation that may be interrupt driven
	 */
	StatusRegister = Xil_In32(XPAR_UARTLITE_BASEADDR + offset + XUL_STATUS_REG_OFFSET);
	Xil_Out32(XPAR_UARTLITE_BASEADDR + offset + XUL_CONTROL_REG_OFFSET, 0);

	/*
	 * Restore the interrupt enable register to it's previous value such
	 * that the critical region is exited
	 */
	StatusRegister &= XUL_CR_ENABLE_INTR;
	Xil_Out32(XPAR_UARTLITE_BASEADDR + offset + XUL_CONTROL_REG_OFFSET, StatusRegister);

	/*
	 * Receive the data from the UART and return the number of bytes
	 * received
	 * This is done here to minimize the amount of time the interrupt is
	 * disabled since there is only one interrupt and the transmit could
	 * be emptying out while interrupts are blocked.
	 */
	ReceivedCount = XUartLite_ReceiveBuffer(DataBufferPtr,NumBytes,offset);

	return ReceivedCount;
}


void testuartlite()
{
	unsigned char sendBuffer[3] = {0x01,0x02,0x03};
	unsigned char recvBuffer[1024] = {0};
	unsigned int ReceivedCount = 0;
	unsigned int temp = 0;
	unsigned int offset = 0x02C00000;
	/*初始化串口*/
	XUartLite_Initialize(offset);

	if( XUartLite_SelfTest(offset) != 0 )
	{
		printf("XUartLite_SelfTest !ok\n");
	}

	/*发送数据*/
	XUartLite_Send(sendBuffer,sizeof(sendBuffer)/sizeof(sendBuffer[0]),offset);

	/*接收数据 只接收3个字符的数据*/
	while(1)
	{
		temp = XUartLite_Recv(recvBuffer + ReceivedCount,3-ReceivedCount,offset);
		ReceivedCount = ReceivedCount + temp;
		/*实际收到的字节数*/
		if( ReceivedCount == 3)
		{
			break;
		}
	}
	printf("ReceivedCount:%d\n",ReceivedCount);
	printf("recvBuffer[0]:%X,recvBuffer[1]:%X,recvBuffer[2]:%X\n",
			recvBuffer[0],recvBuffer[1],recvBuffer[2]);
}

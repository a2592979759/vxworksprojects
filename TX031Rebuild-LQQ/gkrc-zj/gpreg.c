#include "gpreg.h"
#include <sys/mman.h>
#include <stdio.h>
#include "common_allfile.h"
unsigned int PowerStatusGet()
{
	unsigned int reg = *(unsigned int *)(GP_BASE+CLK_POWER_SR);
	return (reg&POWER_STATUS)>>2;
}

unsigned int AdPllStatusGet()
{
	unsigned int reg = *(unsigned int *)(GP_BASE+CLK_POWER_SR);
	return (reg&AD_PLL)>>0;
}

unsigned int DaPllStatusGet()
{
	unsigned int reg = *(unsigned int *)(GP_BASE+CLK_POWER_SR);
	return (reg&DA_PLL)>>1;
}

float Z7TempGet()
{
	unsigned int reg = *(unsigned int *)(GP_BASE+Z7_TEMP_SR);
	float val = (((reg >> 20) & 0x00000FFF) * 0.123) - 273.15;
//	printf("Z7 Temp:%.2f\n",val);
	return val;
}

void FpgaSelectmpSel(unsigned int fpgaSel)
{
//	*(unsigned int *)(GP_BASE+FPGA_BIT_LOAD_CR) = (~FPGA_EN);
//	*(unsigned int *)(GP_BASE+FPGA_BIT_LOAD_CR) = (FPGA_EN);
	if(fpgaSel == 1)
	{
		sysOutLong(GP_BASE+FPGA_BIT_LOAD_CR,2);
		taskDelay(1);
		sysOutLong(GP_BASE+FPGA_BIT_LOAD_CR,3);
		taskDelay(1);
		sysOutLong(GP_BASE+FPGA_BIT_LOAD_CR,2);
	}
	if(fpgaSel == 3)
	{
		sysOutLong(GP_BASE+FPGA_BIT_LOAD_CR,6);
		taskDelay(1);
		sysOutLong(GP_BASE+FPGA_BIT_LOAD_CR,7);
		taskDelay(1);
		sysOutLong(GP_BASE+FPGA_BIT_LOAD_CR,6);
	}
}

void FpgaSelectmpLow()
{
	*(unsigned int *)(GP_BASE+FPGA_BIT_LOAD_CR) = FPGA_DISEN;
}

void BoardInit()
{
		
	*(unsigned int *)(GP_BASE+BD_INIT_CR) = 0;
	taskDelay(sysClkRateGet());
	*(unsigned int *)(GP_BASE+BD_INIT_CR) = 1;
}

void SelectMapPacket(unsigned short packCount, unsigned short packNumber)
{
	unsigned int value = 0;
	value = (((packCount & 0xFFFF) << 16) | (packNumber & 0xFFFF)) & 0xFFFFFFFF;
//	printf("SelectMap GP:%08X\n",value);
	*(unsigned int *)(GP_BASE+SELECT_MAP_PACKET_OFFSET) = value;
}

#include "interruptGic.h"
#include "intLib.h"
#include "main.h"
unsigned int intCountNumber = 0;

unsigned int g_uwKey_flag = 0;
unsigned int g_debug_number = 0;
unsigned int g_debug_number2 = 0;
u8 intrr_type;
u8 micro_intrr_flag;

void isrFromPLHandler()
{
//	logMsg("INT_LVL_PL_0\n", 1, 2, 3, 4, 5, 6);
	intCountNumber++;
#if ZZW_PARAMETER_SET	
	u32 read_data;
	u32 read_data1;
	read_data = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR + 0x1000);
	read_data1 = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR + 0x1020);
	if (1 == read_data)
	{
		g_debug_number++;
		intrr_type = 1;
		micro_intrr_flag = 1;

		Xil_Out32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+ 0x1000, 0);


	}
	if (2 == read_data1)
	{
		g_debug_number2++;
		intrr_type = 2;
		micro_intrr_flag = 2;
		Xil_Out32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+ 0x1020, 0);
	}
#endif
}

void PLIsrInit()
{
	int ret;
//	vx_FGicPs_Set_PrioTrigType(62, 128, 3);
	logMsg("PLIsr0Init Start\n", 1, 2, 3, 4, 5, 6);
	ret = intConnect((VOIDFUNCPTR *)INT_LVL_PL_0, isrFromPLHandler, 0);
	if(ret == ERROR)
	{
		logMsg("INT_LVL_PL_0 handler cannot be built\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	ret = intEnable(INT_LVL_PL_0);
	if(ret == ERROR)
	{
		logMsg("INT_LVL_PL_0 intEnable error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	return ;
}

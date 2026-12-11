#include "interruptGic.h"
#include "intLib.h"
unsigned int intCountNumber = 0;
/*vxworks Interrupt Gic*/
void isr0FromPLHandler()
{
	logMsg("INT_LVL_PL_0\n", 1, 2, 3, 4, 5, 6);
	intCountNumber++;
}

void isr1FromPLHandler()
{
//	logMsg("INT_LVL_PL_1\n", 1, 2, 3, 4, 5, 6);
	intCountNumber++;
}

void isr2FromPLHandler()
{
//	logMsg("INT_LVL_PL_2\n", 1, 2, 3, 4, 5, 6);
	intCountNumber++;
}

void isr3FromPLHandler()
{
//	logMsg("INT_LVL_PL_3\n", 1, 2, 3, 4, 5, 6);
	intCountNumber++;
}
void isr4FromPLHandler()
{
//	logMsg("INT_LVL_PL_4\n", 1, 2, 3, 4, 5, 6);
	intCountNumber++;
}
void isr5FromPLHandler()
{
//	logMsg("INT_LVL_PL_4\n", 1, 2, 3, 4, 5, 6);
	intCountNumber++;
}
void PLIsr0Init()
{
	int ret;
//	vx_FGicPs_Set_PrioTrigType(62, 128, 3);
	logMsg("PLIsr0Init Start\n", 1, 2, 3, 4, 5, 6);
	ret = intConnect((VOIDFUNCPTR *)INT_LVL_PL_0, isr0FromPLHandler, 0);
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

void PLIsr1Init()
{
	int ret;
//	vx_FGicPs_Set_PrioTrigType(62, 128, 3);
	logMsg("PLIsr1Init Start\n", 1, 2, 3, 4, 5, 6);
	ret = intConnect((VOIDFUNCPTR *)INT_LVL_PL_1, isr1FromPLHandler, 0);
	if(ret == ERROR)
	{
		logMsg("INT_LVL_PL_1 handler cannot be built\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	ret = intEnable(INT_LVL_PL_1);
	if(ret == ERROR)
	{
		logMsg("INT_LVL_PL_1 intEnable error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	return ;
}

void PLIsr2Init()
{
	int ret;
//	vx_FGicPs_Set_PrioTrigType(62, 128, 3);
	logMsg("PLIsr2Init Start\n", 1, 2, 3, 4, 5, 6);
	ret = intConnect((VOIDFUNCPTR *)INT_LVL_PL_2, isr2FromPLHandler, 0);
	if(ret == ERROR)
	{
		logMsg("INT_LVL_PL_2 handler cannot be built\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	ret = intEnable(INT_LVL_PL_2);
	if(ret == ERROR)
	{
		logMsg("INT_LVL_PL_2 intEnable error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	return ;
}

void PLIsr3Init()
{
	int ret;
//	vx_FGicPs_Set_PrioTrigType(62, 128, 3);此代码能否使用直接控制中断寄存器来达到目的？
	logMsg("PLIsr3Init Start\n", 1, 2, 3, 4, 5, 6);
	ret = intConnect((VOIDFUNCPTR *)INT_LVL_PL_3, isr3FromPLHandler, 0);
	if(ret == ERROR)
	{
		logMsg("INT_LVL_PL_3 handler cannot be built\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	ret = intEnable(INT_LVL_PL_2);
	if(ret == ERROR)
	{
		logMsg("INT_LVL_PL_3 intEnable error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	return ;
}

void PLIsr4Init()
{
	int ret;
//	vx_FGicPs_Set_PrioTrigType(62, 128, 3);此代码能否使用直接控制中断寄存器来达到目的？
	logMsg("PLIsr3Init Start\n", 1, 2, 3, 4, 5, 6);
	ret = intConnect((VOIDFUNCPTR *)47, isr4FromPLHandler, 0);
	if(ret == ERROR)
	{
		logMsg("INT_LVL_PL_4 handler cannot be built\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	ret = intEnable(47);
	if(ret == ERROR)
	{
		logMsg("INT_LVL_PL_4 intEnable error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	return ;
}

void PLIsr5Init()
{
	int ret;
//	vx_FGicPs_Set_PrioTrigType(62, 128, 3);此代码能否使用直接控制中断寄存器来达到目的？
	logMsg("PLIsr3Init Start\n", 1, 2, 3, 4, 5, 6);
	ret = intConnect((VOIDFUNCPTR *)48, isr5FromPLHandler, 0);
	if(ret == ERROR)
	{
		logMsg("INT_LVL_PL_5 handler cannot be built\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	ret = intEnable(48);
	if(ret == ERROR)
	{
		logMsg("INT_LVL_PL_5 intEnable error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	return ;
}

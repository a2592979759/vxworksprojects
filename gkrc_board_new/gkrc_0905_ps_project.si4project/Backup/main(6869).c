/*
 * @File:main.c
 * @Author:zhouyu
 * @Date:2025-11-20
 * @Description: LS20250905 PS 工程主函数
 *     (1)SOC
 * @Other
 *
 *
 */
#include <stdio.h>
//#include "RF/ad9361_main.h"
//#include "AD9361/AD9361Driver.h"
#include "main.h"

unsigned int g_emioPin58 = 0;


int g_isrFlag = 0;
unsigned int g_SendMsgFlag = 0;
unsigned int g_SendTimeFlag = 0;


int main(void)
{

//	int i;

	printf("\r\n/*********************  LS0905 GKRC_OLD OS APP START  *********************/\r\n");
#ifdef ZHU_ZHAN//主站
	printf("/********************************  主 站   ********************************/\r\n");
#endif
#ifdef CONG_ZHAN//从站
	printf("/********************************  从 站   ********************************/\r\n");
#endif
//	testdeviceInit();//测试接口
//	usleep(10);
	sysClkRateSet(1000);
	logMsg("\nSYS_CLK_RATE:%d\n", sysClkRateGet(), 2, 3, 4, 5, 6);

//	loadfpga("/sdcard1/cx9261_project_top.bit");
//	taskDelay(5);


	GpioEmioInit();
	taskDelay(5);
	printf("GpioEmioInit OK.\r\n");

	XGpioPs_WritePin(&Gpio, EMIO4_R_T_STATUS, 0x0);
//	CX9261SInit();//配置9261s芯片
//	taskDelay(5);
//	printf("CX9261SInit OK.\n");
	taskDelay(2000); // 2s
	XGpioPs_WritePin(&Gpio, EMIO4_R_T_STATUS, 0x1);




	int_pldriver_work();
	printf("int_pldriver_work OK.\r\n");
	taskDelay(4);

	printf("running OK.\r\n");
#if 1

//	printf("SendMsg_t: %dByte %d.\r\n", sizeof(SendMsg_t), sizeof(SendMsg_t)/4);
//	printf("RecvMsg_t: %dByte %d.\r\n", sizeof(RecvMsg_t), sizeof(RecvMsg_t)/4);

	taskDelay(4);
	BramCtrlWrite(0, 0xFFFFFFFF);//握手

#if 1
	XGpioPs_WritePin(&Gpio, EMIO5_SLOTMODE1, 1);//时隙模式1
	XGpioPs_WritePin(&Gpio, EMIO6_SLOTMODE2, 0);
	g_SlotMode = 1;//时隙模式1
#else	
	XGpioPs_WritePin(&Gpio, EMIO5_SLOTMODE1, 0);//时隙模式2
	XGpioPs_WritePin(&Gpio, EMIO6_SLOTMODE2, 1);
	g_SlotMode = 2;//时隙模式2
#endif

	printf("PS PL Shake hands.\r\n");
#ifdef ZHU_ZHAN//主站
	XGpioPs_WritePin(&Gpio, EMIO2_SYNCSTATUS, 0x1);//握手后全部拉低
	XGpioPs_WritePin(&Gpio, EMIO3_TIMEBASE, 0x1);
#endif
#ifdef CONG_ZHAN//从站
	XGpioPs_WritePin(&Gpio, EMIO2_SYNCSTATUS, 0x1);//握手后全部拉低
	XGpioPs_WritePin(&Gpio, EMIO3_TIMEBASE, 0x0);
#endif
	getTotalVersion();
	taskDelay(4);

//	logMsg("logMsg test OK !!!!!!\n", 1, 2, 3, 4, 5, 6);


	printf("PS Compile time:%s %s\r\n", __TIME__,__DATE__);
	printf("/*************************  APP INIT SUCCEEDED  *************************/\r\n\r\n\r\n");
#endif
	while(1)
	{
//		if(g_SendMsgFlag == 1)
//		{
//			g_SendMsgFlag = 0;
//			test_slotParaTask();
////			xil_printf("send Msg\r\n");
//		}
//		if(g_SendTimeFlag == 1)
//		{
//			g_SendTimeFlag = 0;
//			readMsgTask();
////			xil_printf("Set time...\r\n");
//		}
//		printf("/*************  APP INIT SUCCEEDED  ************/\r\n\r\n\r\n");
		taskDelay(4);

	}
	return 0;
}


////应用程序入口函数
//int usrAppMain(void)
//{
//	int ret;
//	ret = taskSpawn("main", 120, 0, 0x40000, (FUNCPTR)main, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
//	if (ret == ERROR)
//	{
//		logMsg("main create error\n", 1, 2, 3, 4, 5, 6);
//		return -1;
//	}
//	printf("usrAppInit OK\n");
//	return 0;
//}


//带标志位控制的printf
void debug_printf(int enable, const char *format, ...)
{
	if(enable == 1)
	{
		va_list args;
		va_start(args, format);
		vprintf(format, args);
		va_end(args);
	}
	else
	{
		return;
	}
}
//带标志位控制的printf ＋                   fprintf
void Status_printf(int enable, FILE *fp, const char *format, ...)
{

	va_list args;

	va_start(args, format);
	if(enable == 1)
	{
		vprintf(format, args);//printf
	}
	vfprintf(fp, format, args);//fprintf
	va_end(args);
}
//打印数组8位，                                   使能位，              字符串，                       数组内容，需要打印的字节数
void Debug_PrintArr( int enable, char *Promt, unsigned char *buf, int len)
{
	int i;
    if (enable)
    {
		printf("%s, len:%d\n", Promt, len);
		for (i = 0; i <  len; i++)
		{
			printf("%#02X ", *(buf + i));
            if(i%20 == 19)printf("\r\n");
		}
		printf("\n");
	}
}
//打印数组32位，                                   使能位，              字符串，                       数组内容，需要打印的32bit的数的数量,打印方式10进制、16进制
void Debug_PrintArrUint32( int enable, char *Promt, unsigned int *buf, int len, int jinzhi)
{
	int i;
    if (enable)
    {
    	printf("%s, len:%d\n", Promt, len);
    	if(jinzhi == 10)
    	{
    		for (i = 0; i <  len; i++)
			{
				printf("%d ", *(buf + i));

			}
    	}
    	else if(jinzhi == 16)
    	{
    		for (i = 0; i <  len; i++)
			{
				printf("%#08x ", *(buf + i));

			}
    	}
		printf("\r\n\r\n");
	}
}







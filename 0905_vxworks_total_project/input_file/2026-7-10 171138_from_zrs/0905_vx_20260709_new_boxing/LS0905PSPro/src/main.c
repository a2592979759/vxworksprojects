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
#include "commen.h"
#include "ap_getcmd.h"
#include <mac_main_task.h>
#include "mac_task_init.h"
#include "set_node_id_and_ip.h"
#include "xvc_server.h"
#include "spectrum_detection.h"
#include "hop_freq_sequence.h"
unsigned int g_emioPin58 = 0;

u32 flag_ofmnquit = 0;
int g_isrFlag = 0;
unsigned int g_SendMsgFlag = 0;
unsigned int g_SendTimeFlag = 0;
u8 ap_get_cmd;
u8 ap_cmd_type;
unsigned int g_SlotMode = 1;
unsigned int g_SyncMode = 2;
u8  g_uc_read_ad_data_flag;
u8  g_uc_write_ad_data_flag;
ControlFrame_and_para PARA_frame_address;
NodeLocalParams my_node_para;
volatile int speed_level_ct_param;
volatile int cascade_ct_param;
volatile int speed_level_ctrl_model;
volatile int cascade_ct_model;
int MAC_INTRASYNC_RxCCData_first_flag;
char g_au8path[20]={'\0'};
volatile int g_execute_flag = 1;  // 添加全局控制标志
extern unsigned int g_uw_my_node_id;
extern unsigned int g_uw_work_mode;
u32 beidou_rtc = 0;
u8 active_quitnet = 0;
u8 changged =0;
u8 u8shoudongtuiwang = 0;
u32 u32shoudongtuiwang_cnt = 0;
//TODO：完善簇内组网
int main(void)
{
	printf("\r\n/*********************  LS0905 GKRC_OLD OS APP START  *********************/\r\n");
	printf("20260707,ruwangzhen net_weihu.\r\n");
	printf("PS APP version:%s %s\r\n",__DATE__,__TIME__);
	printf("version modify1:hop and fixed freq jion net function\r\n");
	printf("version modify2:test iperf recv and send function\r\n");
	printf("version modify3:add set_node_id_and_ip.c and set_node_id_and_ip.h function\r\n");
	printf("version modify4:add mac_frequency_hopper.c and mac_frequency_hopper.h function\r\n");

	read_and_set_ipaddr();
	hop_freq_sequence_init();
	xvcServerInit();
	printf("ID = %d.\r\n",g_uw_my_node_id);
	sysClkRateSet(1000);
	logMsg("\nSYS_CLK_RATE:%d\n", sysClkRateGet(), 2, 3, 4, 5, 6);
	GpioEmioInit();
	taskDelay(1);
	printf("GpioEmioInit OK.\r\n");

	XGpioPs_WritePin(&Gpio, EMIO4_R_T_STATUS, 0x0);
	taskDelay(2000); // 2s
	XGpioPs_WritePin(&Gpio, EMIO4_R_T_STATUS, 0x1);

	init_task_work();
	spectrum_detection_task_init();
	printf("int_pldriver_work OK.\r\n");
	taskDelay(1);
	printf("running OK.\r\n");
	
	while(g_execute_flag == 0) 
	{
		printf("Waiting for activation...\r\n");
		taskDelay(100); // 每100个tick检查一次（避免忙等待）
	}
	
	printf("g_execute_flag = %d.\r\n",g_execute_flag);
	
	
	
//	memcpy(&g_uw_work_mode, (unsigned int*)PS2PL_DATETIME_SET + 4, sizeof(g_uw_work_mode));
	
	zzw_init();
	
	//内存申请
	RRM_Init();
    MacInitGlobalPara();
	
	
	taskDelay(2);
	BramCtrlWrite(0, 0xFFFFFFFF);//握手


	XGpioPs_WritePin(&Gpio, EMIO5_SLOTMODE1, 1);//时隙模式1
	XGpioPs_WritePin(&Gpio, EMIO6_SLOTMODE2, 0);
	g_SlotMode = 1;//时隙模式1

	XGpioPs_WritePin(&Gpio, EMIO2_SYNCSTATUS, 0x0);//握手后全部拉低
	XGpioPs_WritePin(&Gpio, EMIO3_TIMEBASE, 0x0);
	
//	XGpioPs_WritePin(&Gpio, EMIO11_NODESTATE, 0x0);//状态
	//XGpioPs_WritePin(&Gpio, EMIO12_NODEROLE, 0x0);
	//getTotalVersion();
	taskDelay(1);
	
	while(1)
	{
//		if(g_SendMsgFlag == 1)
//		{
//			g_SendMsgFlag = 0;
//			test_slotParaTask();
//			xil_printf("send Msg\r\n");
//		}
//		if(g_SendTimeFlag == 1)
//		{
//			g_SendTimeFlag = 0;
//			readMsgTask();
//			xil_printf("Set time...\r\n");
//		}
		taskDelay(4);

	}
	return 0;
}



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



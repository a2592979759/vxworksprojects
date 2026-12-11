
/*
 *
 * create�� zhao��2023.12.06
 *
*/
#include <mac_task_init.h>
#include "mac_main_task.h"
#include "main.h"
#include "CRC.h"
#include <stdio.h>
#include "xil_exception.h"
#include "stdint.h"
#include "ap_getcmd.h"
#include "wire_order_creat.h"
#include "xparameters.h"
#include "hm_uplink.h"
#include "xstatus.h"
#include "xil_io.h"
#include "bsp_instance_handles.h"
#include "xil_zynq_load_z7.h"
#include "hop_freq_sequence.h"
#define XPAR_BRAM_0_ADDR  0x40040020
#define XPAR_BRAM_1_ADDR  0x42001000
#define XPAR_BRAM_0_1_ADDR  0x400400E0

#define XGPIOPS_DIRM_OFFSET	     0x00000204U  /* Direction Mode Register, RW */
#define XGPIOPS_OUTEN_OFFSET	 0x00000208U  /* Output Enable Register, RW */
#define XGPIOPS_DATA_LSW_OFFSET  0x00000000U  /* Mask and Data Register LSW, WO */
#define XGPIOPS_DATA_MSW_OFFSET  0x00000004U  /* Mask and Data Register MSW, WO */
#define XGPIOPS_DATA_OFFSET	     0x00000040U  /* Data Register, RW */
#define XGPIOPS_DATA_RO_OFFSET	 0x00000060U  /* Data Register - Input, RO */




//#define XPAR_BRAM_1_ADDR  0x40000010
u32 u32error = 0;
u32 g_u32frompcdata[100] = {0};
u32 u32reportlen = 0;
u8 g_u8frompcdata[100] = {0};

//u32 read_data_1 = 0;
u32 read_data_pre_1 = 0;
u32 pl_report_data_count = 0;

int g_IntrFlag = 0;
int result_test;
u32 slot_jisuan = 0;
u8 u8firstrx_flag = 0;
u8 u8secondrx_flag = 0;
u8 u8Chfirstrx_flag = 0;
NodeLocalParams my_node_para;
node_time_para my_time_para;
node_time_para new_time;
ControlParams ctrl_para;
int beam_buffer[4] = {0, 1, 2, 3};

unsigned int beidou_rtc = 0;
//volatile u32 pl_bram_flag;
volatile u32 ps_bram_flag;
volatile u32 micro_intrr_flag;
volatile u32 u32MicroSlotNum;
volatile u32 intrr_type;
volatile u32 u32TimeSlotnum;
u32 report_data_count;
extern int sysClkRateGet(void);
extern	int	sysClkRateSet (int ticksPerSecond);
unsigned int g_uw_dynamic_freq_switch = 21;
unsigned int g_puw_test_check[30] = {0};
unsigned int g_puw_test_code[10] = {0};
unsigned int g_uw_switch_time = 0;
unsigned int g_uw_memcpy_time_swi = 0;
unsigned int g_puw_test_memcpy[5000] = {0};
unsigned int g_puw_test_memcpy2[5000] = {0};
extern int start_web_service(void);
int main(void)
{
	int status;
	printf("App version:%s %s\r\n",__DATE__,__TIME__);
	sysClkRateSet(1000);
	printf("\nSYS_CLK_RATE:%d\n", sysClkRateGet());
	(void)xLoadOfZ7Handle();
	g_sDrivers_istances_init.drivers_istances_init();
	hop_freq_sequence_init();
	TS_INIT();
	if(g_uw_dynamic_freq_switch == 21)
	{
		memcpy(&g_puw_test_check[0] , &g_pw_generate_hop_sync_new[0]   ,sizeof(g_pw_generate_hop_sync_new));
		memcpy(&g_puw_test_check[4] , &g_pw_generate_hop_sync_new[0]   ,sizeof(g_pw_generate_hop_sync_new));
		memcpy(&g_puw_test_check[8] , &g_pw_generate_hop_sync_new[0]   ,sizeof(g_pw_generate_hop_sync_new));
		memcpy(&g_puw_test_check[12], &g_pw_generate_hop_sync_new[0]   ,sizeof(g_pw_generate_hop_sync_new));
		memcpy(&g_puw_test_check[16], &g_pw_generate_hop_sync_new[0]   ,sizeof(g_pw_generate_hop_sync_new));
		memcpy(&g_puw_test_check[20], &g_puw_generate_hop_data_init[0] ,sizeof(g_puw_generate_hop_data_init));
	}
	status = start_web_service();
	taskDelete(0);
	while(1)
	{
		beidou_rtc++;
		new_time.slot_number++;
		if(new_time.slot_number == 200)
		{
			new_time.slot_number = 0;
			new_time.superframe_number++;
			if(new_time.superframe_number == 5)
			{
				new_time.superframe_number = 0;
			}
		}
		if(g_uw_dynamic_freq_switch == 21)
		{
			if(g_uw_switch_time)
				TS_START();
			generate_data_sequence_total();
			memcpy(g_puw_test_code, g_puw_generate_hop_data_new, sizeof(g_puw_generate_hop_data_new));
			if(g_uw_switch_time)
				printf("generate sequence time:%.3f us\n",TS_END_US());
			
			
		}
		if(g_uw_memcpy_time_swi)
		{
			TS_START();
			memcpy(g_puw_test_memcpy,g_puw_test_memcpy2,sizeof(g_puw_test_memcpy));
			printf("memcpy time:%.3f us\n",TS_END_US());
		}
	}
	return XST_SUCCESS;
}

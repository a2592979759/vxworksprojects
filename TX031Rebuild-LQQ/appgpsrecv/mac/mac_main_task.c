/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: mac_task.c
*
* 功能说明: (源文件的描述)
*
* 修改历史: 
* 编号    日期          修改人              内容描述
* 001   20230531    liujisheng      创建基础版本
*******************************************************************************/


#include "main.h"
#include <commen.h>
#include <hm_uplink.h>
#include "mac_main_task.h"
#include "hm_downlink.h"
#include "ap_getcmd.h"
#include "xil_io.h"
//物理层接收MAC的消息队列ID
volatile u8 node_state;
extern u8 speed_level;
extern node_time_para my_time_para;
//u8 cnt_tem1 = 3;
u8 frame_flag;

extern ZZW_SYSTEM_CONFIG_TYPE system_para;
/*******************************************************************************
* 函数名称: MAC_Main
*
* 功能说明: (函数功能描述)
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pvoidMsg      void *      输入         xxxxx
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void MAC_Main()
{	
	u32 id;


	id = intrr_type;
//	printf("zzw_main:mac Received message:%d\n",id);
	switch(id)
	{
		case 1:
//			收到微时隙中断

//			计算模块
			mac_time_control();
			mac_zsm();
			//mac_zsm();

//			1.mac receive
			hm_uplink();
//			2.control prepare ok
			send_control_para();
//			3.ap_para prepare ok
			send_to_ap();
//

			break;
		case 2:
//			收到数据上传中断
//			printf("receive data and then data analysis\n");
//			1.mac receive
			hm_downlink();
//			2.control_prepare ok
			rec_control_para();
//			3.ap_para prepare ok
			ap_get_cmd();
			Xil_Out32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+ 0x1020, 0);
			break;
		default:
		break;
	}
}

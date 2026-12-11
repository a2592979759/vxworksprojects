#include "main.h"
#include "commen.h"
#include "hm_uplink.h"
#include "mac_main_task.h"
#include "hm_downlink.h"
#include "ap_getcmd.h"


/*------------------------ 外部变量声明 ------------------------*/
extern u8 speed_level;              
extern node_time_para my_time_para; 
extern uint8_t net_dest_node_addr;  
extern u8 g_u8slotdelay;
extern sUdp_and_iperf_t g_sUdp_and_iperf;
/*------------------------ 全局变量 ------------------------*/
u8 frame_length;    
u32 intrr_type;   

/*******************************************************************************
 * 函数名称: MAC_Main
 * 功能说明: MAC层主任务 - 处理来自物理层的消息和事件
 * 参数说明: 无
 * 函数返回: void
 * 工作流程:
 *   1. 初始化接收缓冲区
 *   2. 循环等待物理层消息
 *   3. 根据消息类型执行相应操作:
 *       - 微时隙中断: 时间控制、状态机转换、上行链路处理
 *       - 数据中断: 下行链路数据处理
 *       - 未知消息: 记录错误日志
 *******************************************************************************/

void MAC_Main(u8 msg_id)
{

	switch (msg_id)
	{
		// 微时隙中断处理
		case MAC_MSG_MICROSLOT_INT:

			mac_time_control();

			mac_zsm_transition();

			hm_uplink();

			frame_length = SendToPhy();
			XGpioPs_WritePin(&Gpio, EMIO0_SENDMSG, 0x0);
			XGpioPs_WritePin(&Gpio, EMIO0_SENDMSG, 0x1);
            
            hm_voice_down();
            hm_voice_up();

            if(g_sUdp_and_iperf.eSend_to_ap_cmd_flag == eSend_to_ap_cmd_flag_allow)
            {
                send_to_ap();
            }
            rec_to_ap();

            RRM_PeriodProc((u16)my_time_para.slot_number);
            if((my_node_para.my_node_state == DT_state)&&(my_node_para.my_node_role <= 4))
            {
				Mac_UpdateTsInfoBaseOnResTable((u16)my_time_para.slot_number);
            }
                        
			break;

		// 数据中断处理
		case MAC_MSG_DATA_INT:

			hm_downlink(); 
			
			break;

		// 未知消息类型处理
		default:
//			AOM_DebugInfo("[MAC] WARNING: Unknown message ID: %d\n", msg_id);
			break;
	}
        
}

u16 get_cluster_head()
{
    // 直接返回簇首
	if(my_node_para.my_node_role == CH_Node)
	{
		return my_node_para.my_node_id;
	}
	else
	{
		return my_node_para.par_id;
	}
  
}


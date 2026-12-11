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

u16 my_node_id;          //
u8  my_node_role;        //
u8  my_node_state;       // 
u32  my_lifetime;         //


u8  spd_lvl;             
u8  cas;                 
u8  tx_pwr;              // 
u8  ch;                  // 

u16 clst_id;             
u16 par_id;              
u16 par_id_lifetime;
u16 sync_time;           
u16 sync_id;
u8  sync_valid;
u8  IS_Node_flag;

u8 tx1_slot[5];
u8 tx2_slot[5];
u8  src_check_slot;
int delayof_parid;
int delayof_parid1;

u8  bat_lvl;
u8  GW_Node_of_CH;
u8  allocated_slot;      
u8  allocated_slot_flag;


u16 slottime;
u16 superslottime;

u16 u16_mninnet_time;
u16 par_id_2;
u16 par_id_2_flag;
u16 quit_flag;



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


			mac_shoudong_quit();
			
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
            
            
            my_node_id = my_node_para.my_node_id;          //
            my_node_role = my_node_para.my_node_role;        //
            my_node_state = my_node_para.my_node_state;       // 
            my_lifetime = my_node_para.my_lifetime;         //


            spd_lvl = my_node_para.spd_lvl;             
            cas = my_node_para.cas;                 
            tx_pwr = my_node_para.tx_pwr;              // 
            ch = my_node_para.ch;                  // 

            clst_id = my_node_para.clst_id;             
            par_id = my_node_para.par_id;              
            par_id_lifetime = my_node_para.par_id_lifetime;
            sync_time = my_node_para.sync_time;           
            sync_id = my_node_para.sync_id;
            sync_valid = my_node_para.sync_valid;
            IS_Node_flag = my_node_para.IS_Node_flag;

            src_check_slot = my_node_para.src_check_slot;
            delayof_parid = my_node_para.delayof_parid;
            delayof_parid1 = my_node_para.delayof_parid1;

            bat_lvl = my_node_para.bat_lvl;
            GW_Node_of_CH = my_node_para.GW_Node_of_CH;
            allocated_slot = my_node_para.allocated_slot;      
            allocated_slot_flag = my_node_para.allocated_slot_flag;


            slottime = my_node_para.slottime;
            superslottime = my_node_para.superslottime;

            u16_mninnet_time = my_node_para.u16_mninnet_time;
            par_id_2 = my_node_para.par_id_2;
            par_id_2_flag = my_node_para.par_id_2_flag;
            quit_flag = my_node_para.quit_flag;
            
            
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

void mac_shoudong_quit()
{
	//手动退网
	if(u8shoudongtuiwang == 1)
	{
		//重新入网
//		u8shoudongtuiwang = 0;
		zzw_init();
		XGpioPs_WritePin(&Gpio, EMIO5_SLOTMODE1, 1);//时隙模式1
		XGpioPs_WritePin(&Gpio, EMIO6_SLOTMODE2, 0);
		g_SlotMode = 1;//时隙模式1
		u32shoudongtuiwang_cnt ++;
		XGpioPs_WritePin(&Gpio, EMIO2_SYNCSTATUS, 0x0);//握手后全部拉低
		XGpioPs_WritePin(&Gpio, EMIO3_TIMEBASE, 0x0);
	}
}

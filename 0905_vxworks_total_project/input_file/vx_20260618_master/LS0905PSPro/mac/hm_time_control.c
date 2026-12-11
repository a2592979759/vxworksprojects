
/*
 * zrs
 * 提前三微时隙版本
 * MAC
 *
1. 如果 frame_flag 的值为 0，hello帧发送时隙。

2. 如果 frame_flag 的值为 1，hello反馈帧发送时隙。

3. 如果 frame_flag 的值为 2，簇内精同步帧发送时隙。

4. 如果 frame_flag 的值为 3，状态确认帧发送时隙。

5. 如果 frame_flag 的值为 4，选举帧发送时帧。

6. 如果 frame_flag 的值为 5，全网信息同步和网络维护帧发送时隙。

7. 如果 frame_flag 的值为 6，数据帧发送时隙。

8. 如果 frame_flag 的值为 7，网络维护帧发送时隙。

9. 如果 frame_flag 的值为 8，预留发送发送时隙。

10. 如果 frame_flag 的值为 9，预留发送时隙。

对应发送的接收时隙
11. 如果 frame_flag 的值为 10，选举帧接收时隙。

12. 如果 frame_flag 的值为 11，粗同步帧接收时隙。

13. 如果 frame_flag 的值为 12，精同步帧接收时隙。

14. 如果 frame_flag 的值为 13，精同步反馈帧接收时隙。

15. 如果 frame_flag 的值为 14，邻居发现帧接收时帧。

16. 如果 frame_flag 的值为 15，全网信息同步和网络维护帧接收时隙。

17. 如果 frame_flag 的值为16，数据帧接收时隙。

18. 如果 frame_flag 的值为17，预留接收时隙。

19. 如果 frame_flag 的值为 18，预留发送接收时隙。

20. 如果 frame_flag 的值为 19，预留接收时隙。

21. 如果 frame_flag 的初始值为 99，则表示不进行任何操作。
 * 
 * 
 *
 * */
//#include <time.h>

#include <math.h>
#include <main.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "commen.h"
#include "xparameters.h"
//#include "xil_io.h"
#include "mac_task_init.h"
#include "math.h"
#include <pldriver.h>
#include <sys/cdefs.h>
#include "hm_downlink.h"
#include "hm_IAR_route.h"
#include "hm_rtt.h"
//#include "py_timer.h"
#include "hl_com.h"
#include "hm_uplink.h"

ControlParams ctrl_para;
node_time_para my_time_para;
node_time_para new_time;
u32 cascade;
u8 frame_flag;
u32 speed_level;
u32 SR_flag;
u32 code_blocks;
u8 NET_dest_node;
u8 NET_next_node;
u8 NET_rec_node;
u8 ND_dest_node;
u8 ND_rec_node;
int last_rec_addr;
u8 cnt_complex_num;
int Election_cnt = 0;
u8 destAddr = 0;
u32 IS_cnt = 0;
u32 ND_cnt = 0;
u32 corres_node4;
uint16_t slot_jisuan;
uint16_t microslot_jisuan;

extern double floor (double);
extern Center_node_time_para CENTER_RTT_T1;
extern RoutingTable routing_table;
//extern TimeCounters counters;
uint8_t net_dest_node_addr;
extern NeighborTable neighbor_table;
extern ICN_Table CH_ICN_table;
extern Source_of_ctrl_slot S_of_node[4];
u8 allo_node_id;
TimeSet_Res TimeGap_buf;
u8 node_state_chaxun;
u8 node_id_chaxun;
u8 node_role_chaxun;

/*
 * 时隙规划
 *
 */
unsigned int g_uw_show_zzw_state = 0;
void mac_time_control()
{
    u32 state_xianshi = 0;
    if(DT_state == my_node_para.my_node_state)
    {
    	memcpy(&TimeGap_buf, (unsigned int*)PL2PS_TIMEUP_CHN_A, sizeof(TimeSet_Res));
		my_time_para.slot_number = TimeGap_buf.timeGap.shixi;
		my_time_para.superframe_number = TimeGap_buf.timeGap.chaozhen;
		new_time.slot_number = my_time_para.slot_number + 3;
//		new_time.slot_number = my_time_para.slot_number;

		if (new_time.slot_number >= 200)
		{
			new_time.superframe_number = my_time_para.superframe_number + new_time.slot_number / 200;
			new_time.slot_number %= 200;

			
			
			if (new_time.superframe_number >= 5)
			{
				new_time.superframe_number %= 5;
				if(my_node_para.my_node_role == CH_Node)
				{
					beidou_rtc = beidou_rtc + 1;
				}
				else
				{
					beidou_rtc = beidou_rtc + 1;
				}
				//簇首二级节点备选算法
				if((my_node_para.my_node_role == CH_Node)&&(my_node_para.par_id_2_flag == 0))
				{
					my_node_para.par_id_2 = select_secondary_node(&routing_table,my_node_para.my_node_id);
					if(my_node_para.par_id_2 > 0)
					{
						my_node_para.par_id_2_flag = 1;
					}
				}
			}
			if(my_node_para.my_node_role == MN_Node)
			{
				//组网后每个超帧-1；
		//		主节点定时器
				 my_node_para.u16_mninnet_time = my_node_para.u16_mninnet_time - 1;
			}
			
			mac_quitnet();			
		}
		else
		{
			new_time.superframe_number = my_time_para.superframe_number;
		}
		check_cluster_head_transition();
    }
    else
    {
    	memcpy(&TimeGap_buf, (unsigned int*)PL2PS_TIMEUP_CHN_A, sizeof(TimeSet_Res));
    	
		my_time_para.slot_number = TimeGap_buf.timeGap.shixi;
		my_time_para.superframe_number = TimeGap_buf.timeGap.chaozhen;
//		my_time_para.corres_node = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+16 + 0x1000);
		
		new_time.superframe_number = my_time_para.superframe_number;
		new_time.slot_number = my_time_para.slot_number + 3;
		my_node_para.my_lifetime = my_time_para.slot_number;
//      AOM_DebugInfo("my_time_para.slot_number=%d,new_time.slot_number = %d, my_node_state=%d\n", my_time_para.slot_number,new_time.slot_number, my_node_para.my_node_state);

		check_cluster_head_transition();
//		if((my_time_para.slot_number == 10000)&&(my_node_para.my_node_state != DT_state))
//		{
//			RTT_time.superframe_number = 0;
//			RTT_time.slot_number = 0;
//			RTT_time.time_offset = 0;
//
//			slotCalib(RTT_time.superframe_number, RTT_time.slot_number,RTT_time.time_offset);
//			my_node_para.my_node_state = INIT_state;
//		}

    }
    node_state_chaxun = my_node_para.my_node_state;
    node_id_chaxun = my_node_para.my_node_id;
    node_role_chaxun = my_node_para.my_node_role;
	/*XXX:temp_g_uw_show_zzw_state*/
	state_xianshi = my_node_para.my_node_state;              
	state_xianshi |= (uint32_t)my_node_para.my_node_role << 8; 
	*((unsigned int *)(0x42000020)) = state_xianshi;
	g_uw_show_zzw_state = state_xianshi;
	
}


/*
 *
 */
void mac_zsm_transition()
{
    int Return = 0;

	slot_jisuan = new_time.slot_number  / 3;
	microslot_jisuan = new_time.slot_number  % 3;

//  AOM_DebugInfo("slot_jisuan=%d, my_node_state=%d\n", slot_jisuan, my_node_para.my_node_state);
//  AOM_DebugInfo("my_node_state=%d\n", my_node_para.my_node_state);
//  AOM_DebugInfo("microslot_jisuan=%d\n", microslot_jisuan);
	mac_state_change();
	
    switch (my_node_para.my_node_state)
    {
         case INIT_state:
             Return = mac_INIT_state_control();
             if (Return != KOS_SUCCESS) {
//            	 AOM_DebugInfo("mac_INIT_state_control error\n");
             }
             break;
        
        case SCAN_state:
            Return = mac_SCAN_state_control();
            if (Return != KOS_SUCCESS) {
//            	AOM_DebugInfo("mac_CS_state_control error\n");
            }
            break;
        
        case Election_state:
            Return = mac_Election_state_control();
            if (Return != KOS_SUCCESS) {
//            	AOM_DebugInfo("mac_PS_state_control error\n");
            }
            break;
        
        case IS_state:
            Return = mac_IS_state_control();
            if (Return != KOS_SUCCESS) {
//            	AOM_DebugInfo("mac_PS2_state_control error\n");
            }
            break;

        case IS2_state:
			Return = mac_IS2_state_control();
			if (Return != KOS_SUCCESS) {
//				AOM_DebugInfo("mac_PS2_state_control error\n");
			}
			break;

		case ICN_state:
			Return = mac_ICN_state_control();
			if (Return != KOS_SUCCESS) {
//				AOM_DebugInfo("mac_IS_state_control error\n");
			}
			break;
		

        case DT_state:
            Return = mac_DT_state_control();
			if (Return != KOS_SUCCESS) 
			{
//				AOM_DebugInfo("mac_IS_state_control error\n");
			}
            break;
        
        default:

//        	AOM_DebugInfo("Unknown state: %d\n", my_node_para.my_node_state);
            break;
    }
}

void mac_state_change()
{

    
//     检查节点角色是否变化
//    if(my_node_para.my_node_role != last_node_role)
//    {
//        if(my_node_para.my_node_role == CH_Node)
//        {
//            XGpioPs_WritePin(&Gpio, EMIO12_NODEROLE, 0x1);
//        }
//        else
//        {
//            XGpioPs_WritePin(&Gpio, EMIO12_NODEROLE, 0x0);
//        }
//        
//        last_node_role = my_node_para.my_node_role;
//    }
//    
//     检查第二个条件相关的变量是否变化
//    
//    if((my_node_para.my_node_state != last_node_state) ||
//       (my_node_para.my_node_role != last_node_role_for_condition))
//    {   
        if((my_node_para.my_node_state == DT_state) &&  (my_node_para.my_node_role <= 4))
        {
            XGpioPs_WritePin(&Gpio, EMIO11_NODESTATE, 0x1);
        }
        else
        {
            XGpioPs_WritePin(&Gpio, EMIO11_NODESTATE, 0x0);
        }
        
//         更新缓存值
//        last_node_state = my_node_para.my_node_state;
//        last_node_role_for_condition = my_node_para.my_node_role;
//    }
}

void check_cluster_head_transition()
{

	if ((my_node_para.sync_time > 0) &&(my_node_para.sync_valid == 1)&&(my_node_para.my_node_state < DT_state))
	{
		my_node_para.sync_time--;
		my_node_para.par_id_lifetime++;
		if (my_node_para.sync_time == 0) 
		{
			my_node_para.my_node_state = IS_state;  
			my_node_para.sync_valid = 0;
			RTT_time.superframe_number = 0;
			RTT_time.slot_number = 1350;
			RTT_time.time_offset = 0;
			if(RTT_time.slot_number < 10000)
			{
				RTT_time.flag = 1;
			}
			else
			{
				RTT_time.flag = 0;
			}
			slotCalib(RTT_time.slot_number, RTT_time.superframe_number,RTT_time.time_offset);
//			change_time(0x02);
		}
	}
	else if((my_node_para.sync_time > 0) &&(my_node_para.sync_valid == 1)&&(my_node_para.my_node_state == DT_state))
	{
		my_node_para.sync_time--;
		
		if (my_node_para.sync_time == 0)
		{
			my_node_para.sync_valid = 0;
			RTT_time.superframe_number = my_node_para.superslottime;
			RTT_time.slot_number = my_node_para.slottime;
			RTT_time.time_offset = 0;
			if(RTT_time.slot_number < 10000)
			{
				RTT_time.flag = 1;
			}
			else
			{
				RTT_time.flag = 0;
			}
			slotCalib(RTT_time.slot_number, RTT_time.superframe_number,RTT_time.time_offset);
//			change_time(0x02);
		}
	}
}

int mac_INIT_state_control()
{

	ctrl_para.frame_flag = FRAME_RX_HELLO;  	//接收Hello帧
	ctrl_para.SR_flag = RADIO_RX;
	ctrl_para.speed_level = RATE_ruwang;
	ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
	my_node_para.my_node_state = SCAN_state;
//	AOM_DebugInfo("my_node_para.my_node_role: %d\n", my_node_para.my_node_role);
	return KOS_SUCCESS;

}

int mac_SCAN_state_control()
{
	uint16_t SCAN_cnt =0;
	SCAN_cnt = slot_jisuan;
	if(microslot_jisuan == 0)
	{
		if (SCAN_cnt < 200)
		{
			ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
			ctrl_para.SR_flag = RADIO_RX;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			return KOS_SUCCESS;
		}
		else 
		{
			return Error;  
		}
	}
	else if(microslot_jisuan == 1)
	{
		ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
		ctrl_para.SR_flag = RADIO_IDLE;
		ctrl_para.speed_level = RATE_ruwang;
		ctrl_para.cascade = 1;
		return KOS_SUCCESS;  
	}
	else if(microslot_jisuan == 2)
	{
		ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
		ctrl_para.SR_flag = RADIO_IDLE;
		ctrl_para.speed_level = RATE_ruwang;
		ctrl_para.cascade = 1;
		
		if (SCAN_cnt == 199)
		{	
			my_node_para.my_node_state = Election_state;  
			my_node_para.my_node_role = CH_Node;		  
			my_node_para.par_id = my_node_para.my_node_id;
	        my_node_para.spd_lvl = RATE_ruwang;
	        my_node_para.cas = 1;
	        my_node_para.tx_pwr = 1;
	        my_node_para.ch = 1;
//			AOM_DebugInfo("my_node_para.my_node_role: %d\n", my_node_para.my_node_role);
			calculate_timeofmn();
		}
		
		return KOS_SUCCESS;  
	}
}

void calculate_timeofmn()
{
	my_node_para.tx2_slot[0] = calculate_backoff(1, my_node_para.my_node_id,0);
	my_node_para.tx2_slot[1] = calculate_backoff(2, my_node_para.my_node_id,0);
	my_node_para.tx2_slot[2] = calculate_backoff(3, my_node_para.my_node_id,0);
	my_node_para.tx2_slot[3] = calculate_backoff(4, my_node_para.my_node_id,0);
//	AOM_DebugInfo("my_node_para.tx2_slot[0]: %d\n", my_node_para.tx2_slot[0]);
//	AOM_DebugInfo("my_node_para.tx2_slot[1]: %d\n", my_node_para.tx2_slot[1]);
//	AOM_DebugInfo("my_node_para.tx2_slot[2]: %d\n", my_node_para.tx2_slot[2]);
//	AOM_DebugInfo("my_node_para.tx2_slot[3]: %d\n", my_node_para.tx2_slot[3]);
}

int mac_Election_state_control()
{
	int current_super;
	uint16_t Election_cnt;
	Election_cnt = slot_jisuan - 200;
	if(microslot_jisuan == 0)
	{

		if(my_node_para.my_node_role == MN_Node)
		{
			if((Election_cnt >=0)&&(Election_cnt <50))
			{
				ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
				ctrl_para.SR_flag = RADIO_RX;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			}
			else if((Election_cnt >=50)&&(Election_cnt <100))
			{
				ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
				ctrl_para.SR_flag = RADIO_RX;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			}
			else if((Election_cnt >=100)&&(Election_cnt <150))
			{
				ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
				ctrl_para.SR_flag = RADIO_RX;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			}
			else if((Election_cnt >=150)&&(Election_cnt <200))
			{
				ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
				ctrl_para.SR_flag = RADIO_RX;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			}
			else if((Election_cnt >=200)&&(Election_cnt <250))
			{
				ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
				ctrl_para.SR_flag = RADIO_RX;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			}
			else
			{
				
			}
			return KOS_SUCCESS;
		}
		else if(my_node_para.my_node_role == CH_Node)
		{
			if((Election_cnt >=0)&&(Election_cnt <50))
			{
				if(Election_cnt % 50 == 0)
				{
					current_super = 1;
					my_node_para.tx1_slot[0] = calculate_backoff(current_super,my_node_para.par_id,Election_cnt);
					ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
					ctrl_para.SR_flag = RADIO_RX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}	
				else if(Election_cnt % 50 == my_node_para.tx1_slot[0])
				{
					ctrl_para.frame_flag = FRAME_HELLO;  // Hello帧
					ctrl_para.SR_flag = RADIO_TX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
//					AOM_DebugInfo("TX:Election_cnt: %d\n", Election_cnt);
				}
				else
				{
					ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
					ctrl_para.SR_flag = RADIO_RX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}
			}
			else if((Election_cnt >=50)&&(Election_cnt <100))
			{
				if(Election_cnt % 50 == 0)
				{
					current_super = 2;
					my_node_para.tx1_slot[1] = calculate_backoff(current_super,my_node_para.par_id,Election_cnt);
					ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
					ctrl_para.SR_flag = RADIO_RX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}	
				else if(Election_cnt % 50 == my_node_para.tx1_slot[1])
				{
					ctrl_para.frame_flag = FRAME_HELLO;  // Hello帧
					ctrl_para.SR_flag = RADIO_TX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
//					AOM_DebugInfo("TX:Election_cnt: %d\n", Election_cnt);
				}
				else
				{
					ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
					ctrl_para.SR_flag = RADIO_RX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}
			}
			else if((Election_cnt >=100)&&(Election_cnt <150))
			{
				if(Election_cnt % 50 == 0)
				{
					current_super = 3;
					my_node_para.tx1_slot[2] = calculate_backoff(current_super,my_node_para.par_id,Election_cnt);
					ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
					ctrl_para.SR_flag = RADIO_RX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}	
				else if(Election_cnt % 50 == my_node_para.tx1_slot[2])
				{
					ctrl_para.frame_flag = FRAME_HELLO;  // Hello帧
					ctrl_para.SR_flag = RADIO_TX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
//					AOM_DebugInfo("TX:Election_cnt: %d\n", Election_cnt);
				}
				else
				{
					ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
					ctrl_para.SR_flag = RADIO_RX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}
			}
			else if((Election_cnt >=150)&&(Election_cnt <200))
			{
				if(Election_cnt % 50 == 0)
				{
					current_super = 4;
					my_node_para.tx1_slot[3] = calculate_backoff(current_super,my_node_para.par_id,Election_cnt);
					ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
					ctrl_para.SR_flag = RADIO_RX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}	
				else if(Election_cnt % 50 == my_node_para.tx1_slot[3])
				{
					ctrl_para.frame_flag = FRAME_HELLO;  // 接收Hello帧
					ctrl_para.SR_flag = RADIO_TX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
//					AOM_DebugInfo("TX:Election_cnt: %d\n", Election_cnt);
				}
				else
				{
					ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
					ctrl_para.SR_flag = RADIO_RX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}
			}
			else if((Election_cnt >=200)&&(Election_cnt <250))
			{
				if(Election_cnt % 50 == 0)
				{
					current_super = 5;
					my_node_para.tx1_slot[4] = calculate_backoff(current_super,my_node_para.par_id,Election_cnt);
					ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
					ctrl_para.SR_flag = RADIO_RX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}	
				else if(Election_cnt % 50 == my_node_para.tx1_slot[4])
				{
					ctrl_para.frame_flag = FRAME_HELLO;  // Hello帧
					ctrl_para.SR_flag = RADIO_TX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
//					AOM_DebugInfo("TX:Election_cnt: %d\n", Election_cnt);
				}
				else
				{
					ctrl_para.frame_flag = FRAME_RX_HELLO;  // 接收Hello帧
					ctrl_para.SR_flag = RADIO_RX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}
			}
			else
			{
				
			}
			return KOS_SUCCESS;
		}
		else
		{
			return Error;
		}

	}
	else if(microslot_jisuan == 1)
	{
		ctrl_para.frame_flag = 99;  // 无效帧
		ctrl_para.SR_flag = RADIO_IDLE;
		ctrl_para.speed_level = RATE_ruwang;
		ctrl_para.cascade = 1;
		return KOS_SUCCESS;
	}
	else if(microslot_jisuan == 2)
	{
		ctrl_para.frame_flag = 99;  // 无效帧
		ctrl_para.SR_flag = RADIO_IDLE;
		ctrl_para.speed_level = RATE_ruwang;
		ctrl_para.cascade = 1;
		
		if(Election_cnt == 249)
		{
			my_node_para.my_node_state = IS_state;
		}
		else
		{
			
		}
		
		return KOS_SUCCESS;
	}
				
}

int mac_IS_state_control()
{
    int current_super;
    uint16_t IS_cnt = 0;
    IS_cnt = slot_jisuan - 450;
	if(microslot_jisuan == 0)
	{

		if(my_node_para.my_node_role == CH_Node)
		{
			ctrl_para.frame_flag = FRAME_RX_HELLO_ACK;
			ctrl_para.SR_flag = RADIO_RX;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			return KOS_SUCCESS;
		}
		else if(my_node_para.my_node_role == MN_Node)
		{
			// 0-99周期
			if(IS_cnt >= 0 && IS_cnt < 100)
			{
				if(IS_cnt % 100 == 0)
				{
//                  current_super = 1;
//                  my_node_para.tx2_slot[0] = calculate_backoff(current_super, my_node_para.par_id, IS_cnt);
					ctrl_para.frame_flag = FRAME_RX_HELLO_ACK;
					ctrl_para.SR_flag = RADIO_RX;
				}    
//				else if(IS_cnt % 100 == my_node_para.tx2_slot[0] + my_node_para.my_node_id)
//				{
//					AOM_DebugInfo("[Helloback] IS_cnt : %d\n", IS_cnt);
//					ctrl_para.frame_flag = FRAME_HELLO_BACK;
//					ctrl_para.SR_flag = RADIO_TX;
//				}
				else 
				{
					ctrl_para.frame_flag = FRAME_RX_HELLO_ACK;
					ctrl_para.SR_flag = RADIO_RX;
				}
				
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				return KOS_SUCCESS;
			}
			// 100-199周期
			else if(IS_cnt >= 100 && IS_cnt < 200)
			{
				if(IS_cnt % 100 == 0)
				{
//                  current_super = 2;
//                  my_node_para.tx2_slot[1] = calculate_backoff(current_super, my_node_para.par_id, IS_cnt);
					ctrl_para.frame_flag = FRAME_RX_HELLO_ACK;
					ctrl_para.SR_flag = RADIO_RX;
				}    
//				else if(IS_cnt % 100 == my_node_para.tx2_slot[1] + my_node_para.my_node_id)
//				{
//					ctrl_para.frame_flag = FRAME_HELLO_BACK;
//					ctrl_para.SR_flag = RADIO_TX;
//				}
				else
				{
					ctrl_para.frame_flag = FRAME_RX_HELLO_ACK;
					ctrl_para.SR_flag = RADIO_RX;
				}
				
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				return KOS_SUCCESS;
			}
			// 200-299周期
			else if(IS_cnt >= 200 && IS_cnt < 300)
			{
				if(IS_cnt % 100 == 0) 
				{
//                  current_super = 3;
//                  my_node_para.tx2_slot[2] = calculate_backoff(current_super, my_node_para.par_id, IS_cnt);
					ctrl_para.frame_flag = FRAME_RX_HELLO_ACK;
					ctrl_para.SR_flag = RADIO_RX;
				}    
//				else if(IS_cnt % 100 == my_node_para.tx2_slot[2] + my_node_para.my_node_id) {
//					ctrl_para.frame_flag = FRAME_HELLO_BACK;
//					ctrl_para.SR_flag = RADIO_TX;
//				}
				else 
				{
					ctrl_para.frame_flag = FRAME_RX_HELLO_ACK;
					ctrl_para.SR_flag = RADIO_RX;
				}
				
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				return KOS_SUCCESS;
			}
			// 300-399周期
			else if(IS_cnt >= 300 && IS_cnt < 400)
			{
				if(IS_cnt % 100 == 0) 
                {
					current_super = 4;
					my_node_para.tx2_slot[3] = calculate_backoff(current_super, my_node_para.my_node_id, IS_cnt);
					ctrl_para.frame_flag = FRAME_RX_HELLO_ACK;
					ctrl_para.SR_flag = RADIO_RX;
				}
				else if(IS_cnt % 100 == my_node_para.tx2_slot[3] + my_node_para.my_node_id)
//				else if(IS_cnt % 100 == 2)
				{
					ctrl_para.frame_flag = FRAME_HELLO_BACK;
					ctrl_para.SR_flag = RADIO_TX;
				}
				else 
				{
					ctrl_para.frame_flag = FRAME_RX_HELLO_ACK;
					ctrl_para.SR_flag = RADIO_RX;
				}
				
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				return KOS_SUCCESS;
			}
			// IS_cnt >= 400 的情况
			else 
			{
			
				ctrl_para.frame_flag = FRAME_RX_HELLO_ACK;
				ctrl_para.SR_flag = RADIO_RX;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				return KOS_SUCCESS;  
			}
		}
		// 其他节点类型
		else 
		{
			return Error;  
		}
	}
	else if(microslot_jisuan == 1)
	{
		ctrl_para.frame_flag = 99;  
		ctrl_para.SR_flag = RADIO_IDLE;
		ctrl_para.speed_level = RATE_ruwang;
		ctrl_para.cascade = 1;
		return KOS_SUCCESS;  
	}
	else if(microslot_jisuan == 2)
	{
		
		ctrl_para.frame_flag = 99;  
		ctrl_para.SR_flag = RADIO_IDLE;
		ctrl_para.speed_level = RATE_ruwang;
		ctrl_para.cascade = 1;

		if(IS_cnt == 399)
		{
			if((my_node_para.my_node_role == CH_Node)&&(neighbor_table.Neighber_count == 0))
			{
				
				my_node_para.my_node_role = IS_Node;
				my_node_para.my_node_state = IS2_state;
				my_node_para.par_id = 0;
				my_node_para.IS_Node_flag = 1;

//		        RTT_time.superframe_number = 0;
//		        RTT_time.slot_number = 0+1;
//		        RTT_time.flag = 1;
//		        RTT_time.time_offset = 0;
//		        slotCalib(RTT_time.slot_number, RTT_time.superframe_number,RTT_time.time_offset);
//		        change_time(0x02);
//		        AOM_DebugInfo("[MAC] change time\n");
			}
			else
			{
				my_node_para.my_node_state = IS2_state;
			}
		}
		return KOS_SUCCESS;  
	}
}

int mac_IS2_state_control()
{
	
	int current_super;
	uint16_t IS2_cnt = 0;
	IS2_cnt = slot_jisuan - 850;
	int i;
	
	if(microslot_jisuan == 0)
	{
		if(my_node_para.my_node_role == MN_Node)
		{
			if((IS2_cnt >=0)&&(IS2_cnt <80))
			{
				if(IS2_cnt % 80 < 40)
				{
					ctrl_para.frame_flag = FRAME_RX_INTRA_SYNC;  
					ctrl_para.SR_flag = RADIO_RX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}	
				else if(IS2_cnt % 80 >= 40)
				{
					ctrl_para.frame_flag = FRAME_RX_INTRA2_SYNC;  
					ctrl_para.SR_flag = RADIO_RX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}
				else
				{
	
				}
			}
			else if((IS2_cnt >= 80)&&(IS2_cnt <240))
			{
				if((IS2_cnt % 240 >= 80)&&(IS2_cnt % 240 < 100))
				{
					
					ctrl_para.frame_flag = FRAME_RX_STATE_CONFIRM;  // 0x0E 
					ctrl_para.SR_flag = RADIO_RX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}	
				else if((IS2_cnt % 240 >= 100)&&(IS2_cnt % 50 == my_node_para.allocated_slot))
				{
					ctrl_para.frame_flag = FRAME_STATE_CONFIRM_ACK;  // 0x06 
					ctrl_para.SR_flag = RADIO_TX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}
				else if((IS2_cnt % 240 >= 100)&&(IS2_cnt != my_node_para.allocated_slot))
				{
					ctrl_para.frame_flag = FRAME_RX_STATE_CONFIRM_ACK;  // 0x0A (2)
					ctrl_para.SR_flag = RADIO_RX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}
				else
				{
					
				}
			}
			
	
			return KOS_SUCCESS;
		}
		else if(my_node_para.my_node_role == CH_Node)
		{
			if((IS2_cnt >=0)&&(IS2_cnt <80))
			{
				if(IS2_cnt % 80 < 40)
				{
					destAddr = 	IS2_cnt % 10; //0-9,3
					ctrl_para.frame_flag = FRAME_INTRA_SYNC;  // 0x03 (3)
					ctrl_para.SR_flag = RADIO_TX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}
				else if(IS2_cnt % 80 >= 40)
				{
					if(IS2_cnt % 80 == 40)
					{
						select_gateways(&CH_ICN_table);
					}
					//发送路由同步帧
					destAddr = 	IS2_cnt % 10;
					ctrl_para.frame_flag = FRAME_INTRAINFOR_SYNC;  // 0x04 (4)
					ctrl_para.SR_flag = RADIO_TX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}
				else
				{
					ctrl_para.frame_flag = FRAME_INTRA_SYNC;  // 0x03 (3)
					ctrl_para.SR_flag = RADIO_RX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}
			}
			else if((IS2_cnt >= 80)&&(IS2_cnt <240))
			{
				if((IS2_cnt % 240 >= 80)&&(IS2_cnt % 240 < 100))
				{
					
					destAddr = IS2_cnt % 5;
					ctrl_para.frame_flag = FRAME_STATE_CONFIRM;  // 0x0b (10)
					ctrl_para.SR_flag = RADIO_TX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}	
				else if(IS2_cnt % 240 >= 100)
				{
					ctrl_para.frame_flag = FRAME_RX_STATE_CONFIRM_ACK;  // 0x0A (2)
					ctrl_para.SR_flag = RADIO_RX;
					ctrl_para.speed_level = RATE_ruwang;
					ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				}
				else
				{
	
				}
			}
			else
			{
				
			}
			return KOS_SUCCESS;
		}
		else if(my_node_para.my_node_role == IS_Node)
		{
			ctrl_para.frame_flag = FRAME_RX_HELLO;  // 0x0A (2)
			ctrl_para.SR_flag = RADIO_RX;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			return KOS_SUCCESS;
		}
		else
		{
			return Error;
		}
	}
	else if(microslot_jisuan == 1)
	{
		ctrl_para.frame_flag = 99; 
		ctrl_para.SR_flag = RADIO_IDLE;
		ctrl_para.speed_level = RATE_ruwang;
		ctrl_para.cascade = 1;
		return KOS_SUCCESS;
	}
	else if(microslot_jisuan == 2)
	{
        if(IS2_cnt == 239)
		{
//			AOM_DebugInfo("[MAC] change time,\n",);
			if((my_node_para.allocated_slot == 0)&&(my_node_para.my_node_role == MN_Node))
			{

				my_node_para.my_node_state = ICN_state;
				my_node_para.my_node_role = IS_MN_Node;
			}
			else if(my_node_para.my_node_role == CH_Node)
			{

				for (i = 0; i < 50; i++)
				{
					if((routing_table.entries[i].back_sure != 1)&&(routing_table.entries[i].dest_id != my_node_para.my_node_id))
					{
						delete_route(routing_table.entries[i].dest_id);
					}
				}
				my_node_para.my_node_state = ICN_state;
			}
			else
			{
				
				my_node_para.my_node_state = ICN_state;
			}
		}
          
		ctrl_para.frame_flag = 99; 
		ctrl_para.SR_flag = RADIO_IDLE;
		ctrl_para.speed_level = RATE_ruwang;
		ctrl_para.cascade = 1;
		return KOS_SUCCESS;
	}
}


int mac_ICN_state_control()
{
	
	u32 ICN_cnt;
	ICN_cnt = slot_jisuan - 1090;
	if(microslot_jisuan == 0)
	{
		if((my_node_para.my_node_role == IS_Node)||(my_node_para.my_node_role == IS_MN_Node))
		{
			ctrl_para.frame_flag = FRAME_RX_HELLO;  // 0x0A (2)
			ctrl_para.SR_flag = RADIO_RX;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			return KOS_SUCCESS;
		}
		return KOS_SUCCESS;
	}
	else if(microslot_jisuan == 1)
	{

		return KOS_SUCCESS;
	}
	else if(microslot_jisuan == 2)
	{
		if((ICN_cnt == 10)&&(my_node_para.my_node_role != IS_MN_Node))
		{
			my_node_para.my_node_state = DT_state;
//			sort_routing_table();
			my_node_para.u16_mninnet_time = 5;
			if(my_node_para.my_node_role == IS_Node)
			{
				my_node_para.my_node_role = CH_Node;
			}
			if(g_SlotMode == 1)
			{
				XGpioPs_WritePin(&Gpio, EMIO5_SLOTMODE1, 0);
				XGpioPs_WritePin(&Gpio, EMIO6_SLOTMODE2, 1);//时隙模式2
				g_SlotMode = 2;//时隙模式2
//				printf("时隙模式2\r\n");
			}
//			change_time(0x01);
		}
		else if((ICN_cnt == 10)&&(my_node_para.my_node_role == IS_MN_Node))
		{

			my_node_para.my_node_state = SCAN_state;
			my_node_para.my_node_role = MN_Node;
			RTT_time.superframe_number = 0;
			RTT_time.slot_number = 0;
			RTT_time.time_offset = 0;
			if(RTT_time.slot_number < 10000)
			{
				RTT_time.flag = 1;

			}
			else
			{
				RTT_time.flag = 0;
			}
			slotCalib(RTT_time.slot_number, RTT_time.superframe_number,RTT_time.time_offset);

		}
		return KOS_SUCCESS;
	}

}

int mac_DT_state_control()
{
  	u8 u8Frametype = 0;  // 存储帧类型
	u8 u8RxTxFlag = 0;   // 存储收发标志
	u8 u8speedlev = 0;   //速率档
	u8 u8OccupyId = 0;
	int i;
	
	if((flag_ofmnquit == 1)&&(my_node_para.my_node_role == CH_Node))
	{
		if (new_time.superframe_number <= 4 )  // 处理0-199时隙
		{
		    // 计算时隙分组（每3个时隙为一组）
		    int slot_group = new_time.slot_number % 3;
		    
		    if (slot_group == 0)  // 每组第一个时隙（0, 3, 6, ..., 198）
		    {

		            ctrl_para.frame_flag = FRAME_RX_SYNC;
		            ctrl_para.SR_flag = RADIO_RX;
		            ctrl_para.speed_level = RATE_ruwang;
		            ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
		            return KOS_SUCCESS;
		    }
		    else if (slot_group == 1)  // 每组第二个时隙（1, 4, 7, ..., 199）
		    {
		        ctrl_para.frame_flag = 99;  // 0x0A (10)
		        ctrl_para.SR_flag = RADIO_IDLE;
		        ctrl_para.speed_level = RATE_ruwang;
		        ctrl_para.cascade = 1;
		        return KOS_SUCCESS;
		    }
		    else if (slot_group == 2)  // 每组第三个时隙（2, 5, 8, ..., 197）
		    {
		        ctrl_para.frame_flag = 99;  // 0x0A (10)
		        ctrl_para.SR_flag = RADIO_IDLE;
		        ctrl_para.speed_level = RATE_ruwang;
		        ctrl_para.cascade = 1;
		        return KOS_SUCCESS;
		    }
		}
		
	}
	else
	{
	if (new_time.superframe_number <= 4 && new_time.slot_number >= 0 && new_time.slot_number <= 2 )//0\1\2
	{
		if(my_node_para.my_node_role == CH_Node)
		{
			ctrl_para.frame_flag = FRAME_RX_DATA;  
			ctrl_para.SR_flag = RADIO_RX;
			ctrl_para.speed_level = RATE_250K;
			ctrl_para.cascade = 1;
                        
            for (i = 0; i < 4; i++)
            {
				if(new_time.slot_number == S_of_node[i].slot - 1)
				{
					ctrl_para.node_of_delay = S_of_node[i].node_id;
				}
            }
            

            
                                   
			return KOS_SUCCESS;
		}
		else if((my_node_para.my_node_role == MN_Node)&&(new_time.slot_number == (my_node_para.allocated_slot - 1)))
		{
			ctrl_para.frame_flag = FRAME_DATA;  
			ctrl_para.SR_flag = RADIO_TX;
			ctrl_para.speed_level = RATE_250K;
			ctrl_para.cascade = 1;
			return KOS_SUCCESS;
		}
		else if ((my_node_para.my_node_role == DL_MN_Node)&&(new_time.slot_number == 0))
		{
			ctrl_para.frame_flag = FRAME_RX_SYNC;
			ctrl_para.SR_flag = RADIO_RX;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			return KOS_SUCCESS;			
		}
		else
		{
			ctrl_para.frame_flag = 99;  
			ctrl_para.SR_flag = RADIO_IDLE;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = 1;
			return KOS_SUCCESS;
		}
	}
//	else if (new_time.superframe_number <= 4 && new_time.slot_number == 29)
	else if (new_time.superframe_number <= 4 && new_time.slot_number == 10)
	{
		if(my_node_para.my_node_role == CH_Node)
		{
			ctrl_para.frame_flag = FRAME_CHCTRL;  
			ctrl_para.SR_flag = RADIO_TX;
			ctrl_para.speed_level = RATE_250K;
			ctrl_para.cascade = 1;
			return KOS_SUCCESS;
		}
		else if(my_node_para.my_node_role == MN_Node)
		{
			ctrl_para.frame_flag = FRAME_RX_CHCTRL;  
			ctrl_para.SR_flag = RADIO_RX;
			ctrl_para.speed_level = RATE_250K;
			ctrl_para.cascade = 1;
			return KOS_SUCCESS;
		}
		else
		{
			ctrl_para.frame_flag = 99;  // 0x0A (10)
			ctrl_para.SR_flag = RADIO_IDLE;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = 1;
			return KOS_SUCCESS;
		}
	}
    else if (new_time.superframe_number <= 4 && new_time.slot_number >= 17 && new_time.slot_number <= 19)
	{
		if((my_node_para.my_node_role == CH_Node)&&(changged != 1))
		{
			ctrl_para.frame_flag = FRAME_RX_FIXED_DATA;  // 0x03 (3)
			ctrl_para.SR_flag = RADIO_RX;
			ctrl_para.speed_level = RATE_250K;
			ctrl_para.cascade = 1;
                        
			for (i = 0; i < 4; i++)
			{
				if(new_time.slot_number - 17 == S_of_node[i].slot - 1)
				{
					ctrl_para.node_of_delay = S_of_node[i].node_id;
				}
			}
                        
			return KOS_SUCCESS;
		}
		else if((my_node_para.my_node_role == CH_Node)&&(changged == 1)&&(new_time.slot_number == 16 + my_node_para.allocated_slot))
		{
			ctrl_para.frame_flag = FRAME_FIXED_DATA;  
			ctrl_para.SR_flag = RADIO_TX;
			ctrl_para.speed_level = RATE_250K;
			ctrl_para.cascade = 1;
			changged = 0;
			return KOS_SUCCESS;
		}
		else if((my_node_para.my_node_role == MN_Node)&&(new_time.slot_number == 16 + my_node_para.allocated_slot))
		{
			ctrl_para.frame_flag = FRAME_FIXED_DATA;  
			ctrl_para.SR_flag = RADIO_TX;
			ctrl_para.speed_level = RATE_250K;
			ctrl_para.cascade = 1;
			return KOS_SUCCESS;
		}
		else
		{
			ctrl_para.frame_flag = 99;  // 0x0A (10)
			ctrl_para.SR_flag = RADIO_IDLE;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = 1;
			return KOS_SUCCESS;
		}
	}

//	else if (new_time.slot_number == 102 || new_time.slot_number == 100)
//	{
//		if(my_node_para.my_node_role == CH_Node)
//		{
//			ctrl_para.frame_flag = FRAME_ceshi;  // 0x03 (3)
//			ctrl_para.SR_flag = RADIO_RX;
//			ctrl_para.speed_level = RATE_250K;
//			ctrl_para.cascade = 1;
//			return KOS_SUCCESS;
//		}
//		else if(my_node_para.my_node_role == MN_Node)
//		{
//			ctrl_para.frame_flag = FRAME_ceshi;  // 发送时间精同步请求帧
//			ctrl_para.SR_flag = RADIO_TX;
//			ctrl_para.speed_level = RATE_250K;
//			ctrl_para.cascade = 1;
//			return KOS_SUCCESS;
//		}
//		else
//		{
//			ctrl_para.frame_flag = 99;  // 0x0A (10)
//			ctrl_para.SR_flag = RADIO_IDLE;
//			ctrl_para.speed_level = RATE_ruwang;
//			ctrl_para.cascade = 1;
//			return KOS_SUCCESS;
//		}
//	}
//	else if (new_time.slot_number == 103 || new_time.slot_number == 101)
//	{
//		if(my_node_para.my_node_role == CH_Node)
//		{
//			ctrl_para.frame_flag = FRAME_ceshi;  // 0x03 (3)
//			ctrl_para.SR_flag = RADIO_TX;
//			ctrl_para.speed_level = RATE_250K;
//			ctrl_para.cascade = 1;
//			return KOS_SUCCESS;
//		}
//		else if(my_node_para.my_node_role == MN_Node)
//		{
//			ctrl_para.frame_flag = FRAME_ceshi;  // 发送时间精同步请求帧
//			ctrl_para.SR_flag = RADIO_RX;
//			ctrl_para.speed_level = RATE_250K;
//			ctrl_para.cascade = 1;
//			return KOS_SUCCESS;
//		}
//		else
//		{
//			ctrl_para.frame_flag = 99;  // 0x0A (10)
//			ctrl_para.SR_flag = RADIO_IDLE;
//			ctrl_para.speed_level = RATE_ruwang;
//			ctrl_para.cascade = 1;
//			return KOS_SUCCESS;
//		}
//	}
	else if (new_time.superframe_number <= 4 && new_time.slot_number == 3)
	{
		if(my_node_para.my_node_role == CH_Node)
		{
			ctrl_para.frame_flag = FRAME_SYNC;
			ctrl_para.SR_flag = RADIO_TX;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			return KOS_SUCCESS;
		}
		else if(my_node_para.my_node_role == DL_MN_Node)
		{
			ctrl_para.frame_flag = FRAME_RX_SYNC;
			ctrl_para.SR_flag = RADIO_RX;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			return KOS_SUCCESS;
		}
		else
		{
			ctrl_para.frame_flag = 99;  // 0x0A (10)
			ctrl_para.SR_flag = RADIO_IDLE;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = 1;
			return KOS_SUCCESS;
		}
	}
	else if (new_time.superframe_number <= 4 && new_time.slot_number == 4)
	{
		ctrl_para.frame_flag = 99;  // 0x0A (10)
		ctrl_para.SR_flag = RADIO_IDLE;
		ctrl_para.speed_level = RATE_ruwang;
		ctrl_para.cascade = 1;
		return KOS_SUCCESS;
	}
	else if (new_time.superframe_number <= 4 && new_time.slot_number == 5)
	{
		ctrl_para.frame_flag = 99;  // 0x0A (10)
		ctrl_para.SR_flag = RADIO_IDLE;
		ctrl_para.speed_level = RATE_ruwang;
		ctrl_para.cascade = 1;
		return KOS_SUCCESS;
	}
	else if (new_time.superframe_number <= 4 && new_time.slot_number >= 7 && new_time.slot_number <= 9 &&(my_node_para.my_node_role != DL_MN_Node))
	{
		ctrl_para.frame_flag = 99;  // 0x0A (10)
		ctrl_para.SR_flag = RADIO_TXRX;
		ctrl_para.speed_level = RATE_ruwang;
		ctrl_para.cascade = 1;
		return KOS_SUCCESS;
	}
	
	
	
	else if (new_time.superframe_number <= 4 && new_time.slot_number == 11)
	{
		if(my_node_para.my_node_role == CH_Node)
		{
			ctrl_para.frame_flag = FRAME_RX_JOIN;
			ctrl_para.SR_flag = RADIO_RX;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			return KOS_SUCCESS;
		}
		else if((my_node_para.my_node_role == DL_MN_Node)&&(my_node_para.allocated_slot == 1))
		{
			ctrl_para.frame_flag = FRAME_JOIN;
			ctrl_para.SR_flag = RADIO_TX;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			return KOS_SUCCESS;
		}
		else
		{
			ctrl_para.frame_flag = 99;  // 0x0A (10)
			ctrl_para.SR_flag = RADIO_IDLE;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = 1;
			return KOS_SUCCESS;
		}
	}
	else if (new_time.superframe_number <= 4 && new_time.slot_number == 12)
	{
		ctrl_para.frame_flag = 99;  // 0x0A (10)
		ctrl_para.SR_flag = RADIO_IDLE;
		ctrl_para.speed_level = RATE_ruwang;
		ctrl_para.cascade = 1;
		return KOS_SUCCESS;
	}
	else if (new_time.superframe_number <= 4 && new_time.slot_number == 13)
	{
		ctrl_para.frame_flag = 99;  // 0x0A (10)
		ctrl_para.SR_flag = RADIO_IDLE;
		ctrl_para.speed_level = RATE_ruwang;
		ctrl_para.cascade = 1;
		return KOS_SUCCESS;
	}
	else if (new_time.superframe_number <= 4 && new_time.slot_number == 14)
	{
		if(my_node_para.my_node_role == CH_Node)
		{
			ctrl_para.frame_flag = FRAME_RX_JOIN;
			ctrl_para.SR_flag = RADIO_RX;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			return KOS_SUCCESS;
		}
		else if((my_node_para.my_node_role == DL_MN_Node)&&(my_node_para.allocated_slot == 2))
		{
			ctrl_para.frame_flag = FRAME_JOIN;
			ctrl_para.SR_flag = RADIO_TX;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			return KOS_SUCCESS;
		}
		else
		{
			ctrl_para.frame_flag = 99;  // 0x0A (10)
			ctrl_para.SR_flag = RADIO_IDLE;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = 1;
			return KOS_SUCCESS;
		}
	}
	else if (new_time.superframe_number <= 4 && new_time.slot_number == 15)
	{
		ctrl_para.frame_flag = 99;  // 0x0A (10)
		ctrl_para.SR_flag = RADIO_IDLE;
		ctrl_para.speed_level = RATE_ruwang;
		ctrl_para.cascade = 1;
		return KOS_SUCCESS;
	}
	else if (new_time.superframe_number <= 4 && new_time.slot_number == 16)
	{
		ctrl_para.frame_flag = 99;  // 0x0A (10)
		ctrl_para.SR_flag = RADIO_IDLE;
		ctrl_para.speed_level = RATE_ruwang;
		ctrl_para.cascade = 1;
		return KOS_SUCCESS;
	}
	
	else if (((new_time.slot_number >= 20 && new_time.slot_number <= 199)||(6 == new_time.slot_number))&&(my_node_para.my_node_role != DL_MN_Node))
	{
		RRM_ReturnPara(new_time.slot_number,&u8Frametype,&u8RxTxFlag,&u8speedlev,&u8OccupyId);
		ctrl_para.frame_flag = u8Frametype;
		ctrl_para.SR_flag = u8RxTxFlag;
		ctrl_para.speed_level = u8speedlev;
		ctrl_para.cascade = 1;
		ctrl_para.node_of_delay = u8OccupyId;
		
		
		return KOS_SUCCESS;

	}

	else
	{
		ctrl_para.frame_flag = 99;  
		ctrl_para.SR_flag = RADIO_IDLE;
		ctrl_para.speed_level = RATE_ruwang;
		ctrl_para.cascade = 1;
		return KOS_SUCCESS;
	}
	}
	
}




u8 start_network_allo(u8 allo_cnt)
{
	u8 node_id;
	if(allo_cnt < routing_table.route_num)
	{
		node_id = routing_table.entries[allo_cnt].dest_id;
		return node_id;
	}
	else
	{
		return 0;
	}
//	for (int i = 0; i < 50; i++)
//	{
//		if(routing_table.entries[i].is_valid == 1)
//		{
//			allo_cnt --;
//		}
//		if(allo_cnt == 0)
//		{
//			node_id = routing_table.entries[i].dest_id;
//			return node_id;
//		}
//	}
//	return 0;
}



/* 级联控制函数 */
uint32_t cascade_control(u32 link_slot)
{
    // 确保时隙在有效范围内（0-199）
    if (new_time.slot_number < 10 || new_time.slot_number > 199)
    {
        return 1; // 非后190个时隙，返回0
    }

//    // 第一部分：前10个单时隙（时隙10-19）
//    if (new_time.slot_number < 20)
//    {
//        return 1; // 每个时隙都输出1
//    }
//
//    // 第二部分：80个2级联时隙（时隙20-99）
//    if (new_time.slot_number < 100)
//    {
//        // 每两个时隙为一组：第一时隙输出2，第二时隙输出0
//        return ((new_time.slot_number - 20) % 2 == 0) ? 2 : 0;
//    }
    if ((new_time.slot_number >= 10) && (new_time.slot_number < 200))
    {
        // 第三部分：100个可修改时隙（时隙100-199）
        // 每10个时隙为一组：第一时隙输出link_slot值，其余输出0
    	if (link_slot == 1)
    	{
            return ((new_time.slot_number - 10) % (link_slot * 10) == 0) ? (link_slot * 10) : 0;
    	}
    	else if ((link_slot <=100) && (link_slot > 1))
    	{
    		return ((new_time.slot_number - 10) % link_slot == 0) ? link_slot : 0;
    	}
    	else if (link_slot == 11)
    	{
    		return ((new_time.slot_number - 10) % 1  == 0) ? 1 : 0;
    	}
    	else
    	{
    		return ((new_time.slot_number - 10) % (1 * 10) == 0) ? (1 * 10) : 0;
    	}

    }

}


uint32_t speed_control(int con_speed_control)
{
	if(con_speed_control == 1)
	{
		cnt_complex_num = new_time.superframe_number + 2;//2.9
		// 确保时隙在有效范围内（0-199）
		if (new_time.slot_number < 10)
		{
			return 1; // 非后190个时隙，返回1
		}
		else
		{

			return cnt_complex_num;
		}
	}
	else if(con_speed_control == 0)
	{
		cnt_complex_num = new_time.superframe_number + 2;//2.9
		// 确保时隙在有效范围内（0-199）
		if (new_time.slot_number < 10)
		{
			return 1; // 非后190个时隙，返回1
		}
		else
		{

			return cnt_complex_num;
		}

	}
	else if ((con_speed_control >1) && (con_speed_control <= 9))
	{
		if (new_time.slot_number < 10)
		{
			return 1; // 非后190个时隙，返回1
		}
		else
		{

			return con_speed_control;
		}
	}
	else
	{
		return 1;
	}


}







int calculate_backoff(int current_super, u16 prid_id,u16 Election_cnt) 
{   
	u8 backoff_value;
	u8 next_tx_slot;
    
    if (prid_id != my_node_para.my_node_id) 
    {
        return 0;
    }

    static int seed_initialized = 0;
    if (!seed_initialized) 
    {
        srand((unsigned int)time(NULL));
        seed_initialized = 1;
    }

    
    backoff_value = rand() % (MAX_BACKOFF + 1);
    
    
    next_tx_slot = (Election_cnt + backoff_value) % SUPERFRAME_SLOTS;
    
    
    return next_tx_slot;

}

void mac_quitnet()
{
	//检测意外退网

	//主节点意外退网检测
	//TODO：需要排查
	mac_chabnormal_quit();
	
	
	//子节点意外退网检测
	mac_mnabnormal_quit();
	
	
	
	
	
	
	
	
	//主动退网
	if(my_node_para.my_node_role == CH_Node)
	{
		mac_chactive_quit();
	}
	else if(my_node_para.my_node_role == MN_Node)
	{
		mac_mnactive_quit();
	}

}


#include "mac_task_init.h"
#include "main.h"
#include "hm_rtt.h"
#include "commen.h"
#include "hm_downlink.h"
#include "math.h"
#include "hm_IAR_route.h"

RTT_Engine engine;
RTT_node_time_para Dis_RTT_time;
extern node_time_para my_time_para;
extern node_time_para new_time;
int RTT_number = 0;
CH_node_time_para CH_RTT_T1= {0};
CH_node_time_para CH_RTT_data_T1= {0};
CH_node_time_para CH_RTT_T3 = {0};
extern Time_delay ch_time_table1;
u32 time_offset[100] = {0};
u32 time_cnt = 0;
u32 u32yiwaituiwang_cnt = 0;
u32 u32CHdelete_cnt0 = 0;
u32 u32CHdelete_cnt = 0;
u32 u32CHdelete_cnt1 = 0;
u32 u32CHdelete_cnt11 = 0;
u32 u32CHdelete_cnt2 = 0;
u32 u32CHdelete_cnt3 = 0;
u32 u32CHdelete_cnt4 = 0;
u32 u32CHdelete_cnt5 = 0;
u32 u32neighber_cnt,u32neighber_cnt1;
u32 test_T3num = 0;
void rtt_engine_init()
{
	int rtt_i = 0;
    memset(&engine, 0, sizeof(RTT_Engine));

    for (rtt_i = 0; rtt_i < MAX_NEIGHBORS; rtt_i++)
    {
    	engine.neighbors[rtt_i].dest_node_id = rtt_i + 1;
    }
    memset(&CH_RTT_T1, 0, sizeof(CH_node_time_para));

}



// 查找并更新邻居节点
void rtt_updata(uint8_t node_id,uint8_t t1_flag,uint32_t slot_offset,NET_Control_Frame* frame)
{

}

void valid_jisuan(uint8_t destAddr)
{
	engine.neighbors[destAddr-1].valid_cnt = 0;

}

void T1_jisuan(uint8_t destAddr)
{
	engine.neighbors[destAddr-1].T0.superframe_number = new_time.superframe_number;
	engine.neighbors[destAddr-1].T0.slot_number = new_time.slot_number;
}

void rtt_jisuan(int i)
{

}

// 清零时间参数
void clear_time_para(node_time_para *para)
{
    memset(para, 0, sizeof(node_time_para));
}


void avg_rtt_jisuan()
{

}


void rtt_rec(NET_Control_Frame* frame,uint32_t slot_offset)
{

}

int T1(ControlFrame_and_para* frame,uint32_t slot_offset,uint8_t sender_id)
{
	int i;
	for (i = 0; i < CH_RTT_T1.neighber_cnt; i++) 
	{
		//AOM_DebugInfo("updata T1:CH_RTT_T1.neighber_cnt=%d\n",CH_RTT_T1.neighber_cnt);
		if(CH_RTT_T1.CENTER_RTT_T1[i].node_id == sender_id)
		{
			CH_RTT_T1.CENTER_RTT_T1[i].valid = 1;
			CH_RTT_T1.CENTER_RTT_T1[i].superframe_number = frame->rx_super_number;
			CH_RTT_T1.CENTER_RTT_T1[i].slot_number = frame->rx_slot_number;
			CH_RTT_T1.CENTER_RTT_T1[i].time_offset = frame->rx_slot_offset;
			CH_RTT_T1.CENTER_RTT_T1[i].frehop_num = frame->frehop_num;
			return 1;
		}
	}
	if(CH_RTT_T1.neighber_cnt < MAX_NEIGHBORS)
	{
		//AOM_DebugInfo("add T1:CH_RTT_T1.neighber_cnt=%d\n",CH_RTT_T1.neighber_cnt);
		CH_RTT_T1.CENTER_RTT_T1[CH_RTT_T1.neighber_cnt].node_id = sender_id;
		CH_RTT_T1.CENTER_RTT_T1[CH_RTT_T1.neighber_cnt].valid = 1;
		CH_RTT_T1.CENTER_RTT_T1[CH_RTT_T1.neighber_cnt].superframe_number = frame->rx_super_number;
		CH_RTT_T1.CENTER_RTT_T1[CH_RTT_T1.neighber_cnt].slot_number = frame->rx_slot_number;
		CH_RTT_T1.CENTER_RTT_T1[CH_RTT_T1.neighber_cnt].time_offset = frame->rx_slot_offset;
		CH_RTT_T1.CENTER_RTT_T1[CH_RTT_T1.neighber_cnt].frehop_num = frame->frehop_num;
		CH_RTT_T1.neighber_cnt ++;
		//AOM_DebugInfo("add T1:frame->sender_id=%d\n",sender_id);
		//AOM_DebugInfo("add T1:frame->rx_slot_number=%d\n",frame->rx_slot_number);
		//AOM_DebugInfo("add T1:frame->rx_slot_offset=%d\n",frame->rx_slot_offset);
		//AOM_DebugInfo("add T1:CH_RTT_T1.neighber_cnt=%d\n",CH_RTT_T1.neighber_cnt);
		return 1;
	}
	
	return 1;
}

int T2(ControlFrame_and_para* frame,int retime_offset,uint8_t sender_id)
{
	signed char s;
	int i;
	s = (signed char)retime_offset;
	for (i = 0; i < CH_RTT_data_T1.neighber_cnt; i++)
	{

		//AOM_DebugInfo("updata T1:CH_RTT_T1.neighber_cnt=%d\n",CH_RTT_T1.neighber_cnt);
		if(CH_RTT_data_T1.CENTER_RTT_T1[i].node_id == sender_id)
		{
			CH_RTT_data_T1.CENTER_RTT_T1[i].valid = 1;
			CH_RTT_data_T1.CENTER_RTT_T1[i].superframe_number = frame->timestamp.superframe_number;
			CH_RTT_data_T1.CENTER_RTT_T1[i].slot_number = frame->timestamp.slot_number - 1; 
			CH_RTT_data_T1.CENTER_RTT_T1[i].lifetime = 6;
			for (i = 0; i < 4; i++)
			{
			  if(ch_time_table1.delayofnode[i].source_node_id == sender_id)
			  {
				CH_RTT_data_T1.CENTER_RTT_T1[i].time_offset = ch_time_table1.delayofnode[i].delayofnode + s;
			  }
			}
			
			
			if(time_cnt<100)
			{
					time_offset[time_cnt] = CH_RTT_data_T1.CENTER_RTT_T1[i].time_offset;
					time_cnt ++;
			}
			
			

			
			u32neighber_cnt1 ++;	
			return 1;
		}
	}
	if(CH_RTT_data_T1.neighber_cnt < MAX_NEIGHBORS)
	{
		//AOM_DebugInfo("add T1:CH_RTT_T1.neighber_cnt=%d\n",CH_RTT_T1.neighber_cnt);
		CH_RTT_data_T1.CENTER_RTT_T1[CH_RTT_data_T1.neighber_cnt].node_id = sender_id;
		CH_RTT_data_T1.CENTER_RTT_T1[CH_RTT_data_T1.neighber_cnt].valid = 1;
		CH_RTT_data_T1.CENTER_RTT_T1[CH_RTT_data_T1.neighber_cnt].superframe_number = frame->timestamp.superframe_number;
		CH_RTT_data_T1.CENTER_RTT_T1[CH_RTT_data_T1.neighber_cnt].slot_number = frame->timestamp.slot_number - 1;
		CH_RTT_data_T1.CENTER_RTT_T1[CH_RTT_data_T1.neighber_cnt].lifetime = 6;
		
		for (i = 0; i < 4; i++)
		{
		  if(ch_time_table1.delayofnode[i].source_node_id == sender_id)
		  {
			CH_RTT_data_T1.CENTER_RTT_T1[i].time_offset = ch_time_table1.delayofnode[i].delayofnode + s;
		  }
		}
		
    	if(time_cnt<100)
    	{
    		time_offset[time_cnt] = CH_RTT_data_T1.CENTER_RTT_T1[CH_RTT_data_T1.neighber_cnt].time_offset;
    		time_cnt ++;
    	}
    	
    	
    	CH_RTT_data_T1.neighber_cnt  = CH_RTT_data_T1.neighber_cnt + 1;
    	u32neighber_cnt = CH_RTT_data_T1.neighber_cnt;
    	
    	
		return 1;
	}


}

int T3(ControlFrame_and_para* frame,uint32_t slot_offset,uint8_t sender_id)
{
	int i;
	for (i = 0; i < CH_RTT_T3.neighber_cnt; i++)
	{
		//AOM_DebugInfo("updata T1:CH_RTT_T1.neighber_cnt=%d\n",CH_RTT_T1.neighber_cnt);
		if(CH_RTT_T3.CENTER_RTT_T1[i].node_id == sender_id)
		{
			CH_RTT_T3.CENTER_RTT_T1[i].valid = 1;
			CH_RTT_T3.CENTER_RTT_T1[i].superframe_number = frame->rx_super_number;
			CH_RTT_T3.CENTER_RTT_T1[i].slot_number = frame->rx_slot_number;
			CH_RTT_T3.CENTER_RTT_T1[i].time_offset = frame->rx_slot_offset;
			CH_RTT_T3.CENTER_RTT_T1[i].frehop_num = frame->frehop_num;
			CH_RTT_T3.CENTER_RTT_T1[i].lifetime = 1;
			CH_RTT_T3.u8current_nodeid = sender_id;
			return 1;
		}
	}
	if(CH_RTT_T3.neighber_cnt < MAX_NEIGHBORS)
	{
		//AOM_DebugInfo("add T1:CH_RTT_T1.neighber_cnt=%d\n",CH_RTT_T1.neighber_cnt);
		CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt].node_id = sender_id;
		CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt].valid = 1;
		CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt].lifetime = 1;
		
		CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt].superframe_number = frame->rx_super_number;
		CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt].slot_number = frame->rx_slot_number;
		CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt].time_offset = frame->rx_slot_offset;
		CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt].frehop_num = frame->frehop_num;

		CH_RTT_T3.neighber_cnt ++;
		CH_RTT_T3.u8current_nodeid = sender_id;
		test_T3num ++;
		return 1;
	}


}

void mac_chabnormal_quit()
{
	//簇首意外退网子节点的处理策略
	if((my_node_para.u16_mninnet_time == 1)&&(my_node_para.my_node_role == MN_Node))
	{
		flag_ofmnquit = 1;
		//重新入网
		zzw_init();
		XGpioPs_WritePin(&Gpio, EMIO5_SLOTMODE1, 1);//时隙模式1
		XGpioPs_WritePin(&Gpio, EMIO6_SLOTMODE2, 0);
		g_SlotMode = 1;//时隙模式1
		u32yiwaituiwang_cnt ++;
		XGpioPs_WritePin(&Gpio, EMIO2_SYNCSTATUS, 0x0);//握手后全部拉低
		XGpioPs_WritePin(&Gpio, EMIO3_TIMEBASE, 0x0);
	}
//	if((my_node_para.u16_mninnet_time == 0)&&(my_node_para.par_id_2_flag == 1)&&(my_node_para.my_node_role == MN_Node))
//	{
//		//如果检测不到簇首，且我是二级簇首，那么我提升为簇首
////		my_node_para.my_node_role = CH_Node;
////		my_node_para.par_id = my_node_para.my_node_id;
////    	my_node_para.par_id_2_flag = 0;
////    	my_node_para.par_id_2 = 0;
////    	changged = 1;
//		
//	}
//	else if((my_node_para.u16_mninnet_time == 0)&&(my_node_para.par_id_2_flag != 1)&&(my_node_para.my_node_role == MN_Node))
//	{
//		//检测不到簇首，我也不是二级簇首，那么我更换一个簇首
//		if(my_node_para.par_id_2 != 0)
//		{
//			my_node_para.par_id = my_node_para.par_id_2;
//		}
//		else
//		{
//			//还未来得及有二级节点
//			zzw_init();
//			XGpioPs_WritePin(&Gpio, EMIO5_SLOTMODE1, 1);//时隙模式1
//			XGpioPs_WritePin(&Gpio, EMIO6_SLOTMODE2, 0);
//			g_SlotMode = 1;//时隙模式1
//
//			XGpioPs_WritePin(&Gpio, EMIO2_SYNCSTATUS, 0x0);//握手后全部拉低
//			XGpioPs_WritePin(&Gpio, EMIO3_TIMEBASE, 0x0);
//		}
//	}

}

void mac_chactive_quit()
{
	//簇首主动退网策略
    
	if(active_quitnet == 1)
    {
        // 1. 通知二级节点准备接替
		my_node_para.quit_flag == 1;
		active_quitnet = 0;
//        // 2. 更新路由表，将主节点的路由权重降低
//        degrade_primary_routes(rt, primary_id);
//        
//        // 3. 广播新的主节点信息
//        broadcast_new_primary(secondary_id);
//        
//        // 4. 等待网络稳定
//        wait_for_network_stable();
//        
//        // 5. 执行实际切换
//        execute_handover(primary_id, secondary_id);

    } 
    else 
    {
        
        // 可能需要重新组网或采取其他恢复策略
    }

}

void mac_mnabnormal_quit()
{
	//子节点意外退网，簇首的处理
	int i;
	u32CHdelete_cnt ++;
	u32CHdelete_cnt0 = CH_RTT_data_T1.neighber_cnt;
	for (i = 0; i < CH_RTT_data_T1.neighber_cnt; i++)
	{
		u32CHdelete_cnt1 ++;
		u32CHdelete_cnt11 = CH_RTT_data_T1.CENTER_RTT_T1[i].lifetime;
		if((CH_RTT_data_T1.CENTER_RTT_T1[i].lifetime > 0)&&(my_node_para.my_node_role == CH_Node))
		{
			CH_RTT_data_T1.CENTER_RTT_T1[i].lifetime = CH_RTT_data_T1.CENTER_RTT_T1[i].lifetime - 1;
			u32CHdelete_cnt2 ++;
		}
		else if((CH_RTT_data_T1.CENTER_RTT_T1[i].lifetime == 1)&&(my_node_para.my_node_role == CH_Node))
		{
			u32CHdelete_cnt3 ++;
			delete_route(CH_RTT_data_T1.CENTER_RTT_T1[i].node_id);
            for (i = 0; i < 4; i++)
            {
//				if(S_of_node[i].node_id == CH_RTT_data_T1.CENTER_RTT_T1[i].node_id)
//				{
//					//清除
//					u32CHdelete_cnt4 ++;
//					S_of_node[i].valid = 0;
//				}
            }
			
		}
		else
		{
			u32CHdelete_cnt5 ++;
		}
	}
	
}

void mac_mnactive_quit()
{
	if(active_quitnet == 2)
	{
		my_node_para.quit_flag = 0;
		active_quitnet = 0;
		zzw_init();
		XGpioPs_WritePin(&Gpio, EMIO5_SLOTMODE1, 1);//时隙模式1
		XGpioPs_WritePin(&Gpio, EMIO6_SLOTMODE2, 0);
		g_SlotMode = 1;//时隙模式1

		XGpioPs_WritePin(&Gpio, EMIO2_SYNCSTATUS, 0x0);//握手后全部拉低
		XGpioPs_WritePin(&Gpio, EMIO3_TIMEBASE, 0x0);
		
//		XGpioPs_WritePin(&Gpio, EMIO11_NODESTATE, 0x0);//状态
//		XGpioPs_WritePin(&Gpio, EMIO12_NODEROLE, 0x0);
	}
	
	
	//子节点主动退网
	if((active_quitnet == 1)&&(my_node_para.quit_flag == 0))
	{
		//begin quit net
		my_node_para.quit_flag = 1;
		active_quitnet = 2;
	}
	else
	{
		
	}
	


	
}

// 选择二级节点的主函数
uint8_t select_secondary_node(RoutingTable *rt, uint8_t primary_id) 
{
    CandidateNode candidates[50] = {0};
    uint8_t candidate_count = 0;
    uint8_t selected_id = 0; // 0表示无效
    int i;
    
    // 1. 筛选候选节点：有效的邻居节点（下一跳是主节点，且跳数为1）
    for (i = 0; i < 50; i++) 
    {
        RoutingEntry *entry = &rt->entries[i];
        
        // 跳过无效条目和主节点自身
        if (entry->is_valid == 0 || entry->dest_id == primary_id) 
        {
            continue;
        }
        
        // 候选条件：下一跳是主节点，跳数为1（直接邻居）
        if (entry->next_hop == primary_id && entry->hop_count == 1) 
        {
        	return entry->dest_id;
        }
    }
    
    // 2. 如果没有候选节点，返回无效值
    if (candidate_count == 0) {
        return 0;
    }
    

    
    return selected_id;
}



// 主节点主动退网前，进行二级节点切换准备
void prepare_for_primary_handover(RoutingTable *rt, uint8_t primary_id) 
{

}

// 辅助函数：降低主节点路由权重
static void degrade_primary_routes(RoutingTable *rt, uint8_t primary_id) 
{
	int i;
    for ( i = 0; i < 50; i++) {
        if (rt->entries[i].dest_id == primary_id && rt->entries[i].is_valid) {
            // 增加跳数，降低优先级
            rt->entries[i].hop_count += 2;
            // 标记为临时路由
            rt->entries[i].back_sure = 0;
        }
    }
}



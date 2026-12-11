#include "mac_task_init.h"
#include "main.h"
#include "hm_rtt.h"
#include "commen.h"
#include "hm_downlink.h"
#include "math.h"
//#include "py_timer.h"

RTT_Engine engine;
RTT_node_time_para Dis_RTT_time;
extern node_time_para my_time_para;
extern node_time_para new_time;
int RTT_number = 0;
CH_node_time_para CH_RTT_T1;
CH_node_time_para CH_RTT_data_T1;
CH_node_time_para CH_RTT_T3;
extern Time_delay ch_time_table1;
u32 time_offset[100] = {0};
u32 time_cnt = 0;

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
		for (i = 0; i < 4; i++)
		{
		  if(ch_time_table1.delayofnode[i].source_node_id == sender_id)
		  {
			CH_RTT_data_T1.CENTER_RTT_T1[i].time_offset = ch_time_table1.delayofnode[i].delayofnode + s;
		  }
		}
		CH_RTT_data_T1.neighber_cnt ++;
    	if(time_cnt<100)
    	{
    		time_offset[time_cnt] = CH_RTT_data_T1.CENTER_RTT_T1[CH_RTT_data_T1.neighber_cnt].time_offset;
    		time_cnt ++;
    	}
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
			return 1;
		}
	}
	if(CH_RTT_T3.neighber_cnt < MAX_NEIGHBORS)
	{
		//AOM_DebugInfo("add T1:CH_RTT_T1.neighber_cnt=%d\n",CH_RTT_T1.neighber_cnt);
		CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt].node_id = sender_id;
		CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt].valid = 1;
		CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt].superframe_number = frame->rx_super_number;
		CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt].slot_number = frame->rx_slot_number;
		CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt].time_offset = frame->rx_slot_offset;
		CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt].frehop_num = frame->frehop_num;
		CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt].lifetime = 1;
		CH_RTT_T3.neighber_cnt ++;

		return 1;
	}


}

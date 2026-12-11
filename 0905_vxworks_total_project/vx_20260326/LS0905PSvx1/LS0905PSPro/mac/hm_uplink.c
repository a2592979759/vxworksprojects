#include <hm_IAR_route.h>
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
//#include "time.h"
#include "main.h"
#include "commen.h"
#include "stdint.h"
#include "ap_getcmd.h"
#include "mac_task_init.h"
#include "hm_uplink.h"
#include "hm_downlink.h"
#include <stdio.h>
#include "hm_rtt.h"
#include "xparameters.h"
#include <hm_ICR_route.h>
#include <stdio.h>
#include "hm_uplink.h"


extern NeighborTable neighbor_table;
extern unsigned int g_SyncMode;
extern UDP_Packet* head;  // 链表头节点指针

extern node_time_para new_time;

extern u32 cascade;
extern u32 speed_level;
extern u32 SR_flag;
extern u32 code_blocks;
extern u32 dest_node;
extern Center_node_time_para CENTER_RTT_T1;
extern UpdateDecisionState pending_route_table;
extern CH_node_time_para CH_RTT_T1;
//extern CH_node_time_para CH_RTT_T3;

extern ZZW_SYSTEM_CONFIG_TYPE system_para;
extern u8 tem_complete;
extern u8 temflag;
extern Wire_State_Infor_Local wire1_information;
extern Wire_Time_Infor_All wire1_time;
extern u8 ap_cmd_type;
u8 rec_beam_num = 1;
u32 slot_flag;
extern Wire_State_Infor wire_state;
extern u8 destAddr;
cp_to_ap send_ap;
extern u8 node_net_state;
AP_frame to_ap_frame;
cpwire_to_ap send_ap_long;
AP_frame2 to_ap_frame_long;
extern ap_wire_para wire_para1;
extern ap_wire_para wire_para2;
extern ap_wire_para wire_para3;
extern ap_wire_para wire_para4;
cpwireID_to_ap send_ap_date;
AP_frame3 to_ap_frame_date;
heartbeat_to_ap send_ap_heartbeat;
AP_frame4 to_ap_frame_heartbeat;
u32 frame_type = 3;
u16 g_u16DestId = 0;
u16 g_u16InitSrcId = 0;
Heart_Frame Heart_jump_Frame;
Source_of_ctrl_slot S_of_node[4];


extern Wire_State_Infor_Local wire1_information;
extern Wire_State_Infor_Local wire2_information;
extern Wire_State_Infor_Local wire3_information;
extern Wire_Time_Infor_All wire1_time;
extern Wire_Time_Infor_All wire2_time;
extern Wire_Time_Infor_All wire3_time;
int i;
int repotr_cnt;
extern u32 recv_frame_flag;
extern u8 speedlv;
extern u8 p2p_role;
extern uint16_t slot_jisuan;
extern u8 NET_dest_node;
extern u8 NET_next_node;
extern u8 NET_rec_node;
extern u8 ND_dest_node;
extern u8 ND_rec_node;
extern RTT_Engine engine;
extern RoutingTable routing_table;
extern ControlParams ctrl_para;
extern InterClusterNeighborTable cluster_list; // 相邻簇列表
extern ICN_Table CH_ICN_table;
extern Time_delay ch_time_table;
extern Time_delay ch_time_table1;
u16 cnt_back=0;
u32 g_u32SendTrackFdbkNum=0;
u8 g_u8HeartJumpDelaySend = 0;

u8 g_u8AbnormalStatus = 0;
u16 g_u16ZzwSelectFreq = 0;
u16 frame_len;
Location_Info Location_Info_Frame;
FreqSpec_Monitor_Info FreqSpec_Monitor_Info_Frame;
node_time_para RTT_T0;
RTT_node_time_para NET_RTT_T0;
RTT_node_time_para chNET_RTT_T0;
u8 cnt_ps2_frame_num = 0;
SendMsg_t g_SendMsg = {0};
u32 hello_packet_cnt = 0;
u32 helloback_packet_cnt = 0;
u32 INTRASYNC_cnt = 0;
u32 INTRAINFORSYNC_cnt = 0;
u32 STATECONFIRM_cnt = 0;
u32 STATECONFIRM_BACK = 0;
u32 FIXED_DATA_cnt = 0;
u32 BEACON_FRAME_cnt = 0;
u32 DATA_fasong_cnt = 0;
u32 CHCTRL_fasong_cnt = 0;
u32 frame2580 = 0;
u32 frame2580len = 0;
u32 frame0len = 0;
u32 frame_slot;
int ceshi;
u32 ceshi_DATA_cnt;
u16 g_u16SendValidData = 0;
u16 g_u16SendValidData1 = 0;
u16 g_au16SendSlotArray[24]={0};

/*XXX:temp_g_uw_total*/
unsigned int g_uw_work_mode = 1;
unsigned int g_uw_freq_code_data[300] = {0};
extern unsigned int g_uw_frehop_num;
unsigned int g_uw_speed_show     = 0;
unsigned int g_uw_recv_send_show = 0;	
unsigned int g_uw_member_show    = 0; 
unsigned int g_uw_frame_flag_show = 0;	
unsigned int g_uw_my_node_id_show = 0;	
unsigned int g_uw_par_node_id_show = 0;	

extern CH_node_time_para CH_RTT_data_T1;
/*XXX:2026-3-14 14:32:47*/
typedef struct{
	unsigned int hello_frame;
	unsigned int hello_back_frame;
	unsigned int intra_sync_frame;
	unsigned int intrainfor_sync_frame;
	unsigned int state_confirm_frame;
	unsigned int state_confirm_back_frame;
	unsigned int beacon_frame;
	unsigned int delay_entry_frame;
	unsigned int chctrl_frame;
	unsigned int delayed_join_frame;
	unsigned int data_frame;
	unsigned int fixed_data_frame;
	unsigned int test_data_frame;
	unsigned int mac_assembledata_frame;
}sSend_frame_count_t;
sSend_frame_count_t g_sSend_frame_count;
void hm_uplink()
{

	if(my_node_para.my_node_state == DT_state)
	{
//		AOM_DebugInfo("[hm_uplink] ctrl_para.frame_flag = %d\n",ctrl_para.frame_flag);
	}
	
	switch (ctrl_para.frame_flag)
	{
	case 0x00:
	

		break;
	case 0x01:
		frame_len = Hello_control();
//		hello帧发送，
		hello_packet_cnt = hello_packet_cnt + 1;
		g_sSend_frame_count.hello_frame++;
		break;
	case 0x02:
		frame_len = Hello_Back_control();
		RTT_T0.superframe_number = new_time.superframe_number;
		RTT_T0.slot_number = new_time.slot_number;
//		hello反馈帧发送时隙，
		helloback_packet_cnt = helloback_packet_cnt + 1;
		g_sSend_frame_count.hello_back_frame++;
		break;
	case 3:
		
		frame_len = INTRA_SYNC_control();
		cnt_ps2_frame_num++;

		INTRASYNC_cnt = INTRASYNC_cnt + 1;
		g_sSend_frame_count.intra_sync_frame++;
		break;
	case 4:
		frame_len = INTRAINFOR_SYNC_control();

		INTRAINFORSYNC_cnt = INTRAINFORSYNC_cnt + 1;
		g_sSend_frame_count.intrainfor_sync_frame++;
		break;
	case 5:
		frame_len = STATE_CONFIRM_control();

		STATECONFIRM_cnt = STATECONFIRM_cnt + 1;
		g_sSend_frame_count.state_confirm_frame++;
		break;
	case 6:

		frame_len = STATE_CONFIRM_BACK_control();
		STATECONFIRM_BACK = STATECONFIRM_BACK + 1;
		g_sSend_frame_count.state_confirm_back_frame++;
		break;

	case 7:
		//网络控制帧发送时隙
//		frame_len = NET_control();

		break;
	case 8:
//      扫描帧组帧


		break;
	case 9:

//		扫描帧接收时隙，计算接收波束


		break;
	case 10:

//		扫描帧接收时隙，计算接收波束


		break;
	case 11:

//		扫描帧接收时隙，计算接收波束


		break;
	case 12:

//		扫描帧接收时隙，计算接收波束


		break;
	case 13:

//		扫描帧接收时隙，计算接收波束


		break;
	case 14:
//		rx_beam_module(ND_rec_node);
//		邻居发现接收时隙，计算接收波束


		break;
	case 15:
		
//		全网信息同步帧接收时隙，计算接收波束


		break;
	case 16:
		
//		数据帧接收时隙，计算接收波束


		break;
	case 17:
		
//		网络控制帧接收时隙，根据接收节点查找该节点对应的接收波束


		break;
	case 18:
		
//		邻居发现接收时隙，计算接收波束


		break;
	case 20:
		BEACON_FRAME_control();
		BEACON_FRAME_cnt = BEACON_FRAME_cnt + 1;
		g_sSend_frame_count.beacon_frame++;
//		信标帧发送


		break;
	case 21:
		Delayed_Entry_Frame();
		NET_RTT_T0.superframe_number = new_time.superframe_number;
		NET_RTT_T0.slot_number = new_time.slot_number;
		NET_RTT_T0.flag = 1;
		g_sSend_frame_count.delay_entry_frame++;


		break;
	case 22:
		
//		邻居发现接收时隙，计算接收波束


		break;
	case 23:
		CHCTRL_FRAME_control();
		CHCTRL_fasong_cnt = CHCTRL_fasong_cnt + 1;
		g_sSend_frame_count.chctrl_frame++;

		break;
		
	case 24:
		DELAYED_JOIN_Frame();
		RTT_T0.superframe_number = new_time.superframe_number;
		RTT_T0.slot_number = new_time.slot_number;
		g_sSend_frame_count.delayed_join_frame++;
		break;
	case 25:
		
//		邻居发现接收时隙，计算接收波束

		break;
	case 26:
		
//		邻居发现接收时隙，计算接收波束

		break;
	case 27:
		DATA_FRAME();
//		邻居发现接收时隙，计算接收波束
		DATA_fasong_cnt = DATA_fasong_cnt + 1;
		chNET_RTT_T0.superframe_number = new_time.superframe_number;
		chNET_RTT_T0.slot_number = new_time.slot_number;
		chNET_RTT_T0.flag = 1;
		g_sSend_frame_count.data_frame++;
		break;
	case 28:
		FIXED_DATA_FRAME_control();
		FIXED_DATA_cnt = FIXED_DATA_cnt + 1;
//		固定数传时隙发送帧
//		NET_RTT_T0.superframe_number = new_time.superframe_number;
//		NET_RTT_T0.slot_number = new_time.slot_number;
//		NET_RTT_T0.flag = 1;
		g_sSend_frame_count.fixed_data_frame++;
		break;

	case 29:
		ceshi_DATA_FRAME_control();
		ceshi_DATA_cnt = ceshi_DATA_cnt + 1;
//		邻居发现接收时隙，计算接收波束
		g_sSend_frame_count.test_data_frame++;

		break;
	case 30:
		
//		邻居发现接收时隙，计算接收波束


		break;
	case 31:
		
//		邻居发现接收时隙，计算接收波束


		break;
	case 32:
		
//		邻居发现接收时隙，计算接收波束


		break;
	case 33:
		
//		邻居发现接收时隙，计算接收波束


		break;
	case 34:
		
//		邻居发现接收时隙，计算接收波束


		break;
	case 35:
		
//		邻居发现接收时隙，计算接收波束


		break;
	case 36:
		
//		邻居发现接收时隙，计算接收波束


		break;
	case 37:
		
//		邻居发现接收时隙，计算接收波束


		break;
	case 38:
		
//		邻居发现接收时隙，计算接收波束


		break;
	case 50:
		RRM_TxMain(new_time.slot_number);

		break;
	case 51:
		MAC_AssembleData(new_time.slot_number);
        g_au16SendSlotArray[g_u16SendValidData] = new_time.slot_number;
        g_u16SendValidData++;
        g_u16SendValidData %= 24;
        if (new_time.slot_number%50 == 30)
        {
            if (g_u16SendValidData < 11)
            {
                 g_u16SendValidData1++;
            }
            g_u16SendValidData = 0;
        }
		g_sSend_frame_count.mac_assembledata_frame++;
		break;

	case 99:

//		printf("don't do nothing\n");


    default:
    break;
	}

}

u32 Hello_control()
{
	//hello帧
	HelloFrame hello_frame = {0};
	u16 frame_maxlen = 0;
	u16 checksum;
	static u16 cnt = 0;


	frame_maxlen = sizeof(HelloFrame);
	
	hello_frame.frame_type = ctrl_para.frame_flag;//00
	hello_frame.frame_len = frame_maxlen;
	hello_frame.src_node_id = my_node_para.my_node_id;
	hello_frame.dest_node_id = 0xff;
	hello_frame.cluster_head = my_node_para.my_node_id;
	hello_frame.lifetime = new_time.slot_number;
//	AOM_DebugInfo("hello_control frame hello_frame.lifetime = %d-\n",hello_frame.lifetime);
	hello_frame.superframe_number = new_time.superframe_number;
	hello_frame.slot_number = new_time.slot_number;
	hello_frame.tx2_slot[0] = my_node_para.tx2_slot[0];
	hello_frame.tx2_slot[1] = my_node_para.tx2_slot[1];
	hello_frame.tx2_slot[2] = my_node_para.tx2_slot[2];
	hello_frame.tx2_slot[3] = my_node_para.tx2_slot[3];


	hello_frame.crc = 0x1111;


	memcpy(g_SendMsg.data,&hello_frame,sizeof(HelloFrame));
	
	
	frame0len = sizeof(HelloFrame);
	return frame_maxlen;

}

u32 Hello_Back_control()
{
	//hello反馈帧
	HelloBackFrame hello_backframe = {0};
	u16 frame_maxlen = 0;
	static u16 cnt = 0;
	u16 checksum;
	int i ;
	frame_maxlen = sizeof(HelloBackFrame);
	
	hello_backframe.frame_type = ctrl_para.frame_flag;//00
	hello_backframe.frame_len = frame_maxlen;
	hello_backframe.src_node_id = my_node_para.my_node_id;
	hello_backframe.dest_node_id = 0xff;
	hello_backframe.cluster_head = my_node_para.par_id;
	hello_backframe.superframe_number = new_time.superframe_number;
	hello_backframe.slot_number = new_time.slot_number;
	
	

    for (i = 0; i < cluster_list.cluster_count; i++) 
    {

        if (cluster_list.entries[i].cluster_head_id != my_node_para.par_id && 
        	cluster_list.entries[i].cluster_head_id != 0xFF &&  
        	cluster_list.entries[i].hop_count > 0)             
        {
        	hello_backframe.N_CH[i].head_id = cluster_list.entries[i].cluster_head_id;
        	hello_backframe.N_CH[i].hop_count = cluster_list.entries[i].hop_count;
        }
    }	
	


	hello_backframe.crc = 0x1111;

	memcpy(g_SendMsg.data,&hello_backframe,sizeof(HelloBackFrame));
	return frame_maxlen;

}


u32 INTRA_SYNC_control()
{
	//精同步帧
	IntraSyncFrame IntraSync_control_Frame = {0};
	u16 frame_maxlen = 0;
	u8 copy_count = 0;
	u16 cnt = 0;
	u8 max_entries = 0;
	u16 checksum;
	int i ;
	
	frame_maxlen = sizeof(IntraSync_control_Frame);

	IntraSync_control_Frame.frame_type = ctrl_para.frame_flag;//00
	IntraSync_control_Frame.src_node_id = my_node_para.my_node_id;
	IntraSync_control_Frame.slot_number = new_time.slot_number;

	max_entries = CH_RTT_T1.neighber_cnt;
	for ( i = 0; i < 4; i++)
	{
        //4ge
		u8 current_index = destAddr*4 + i;
		if (current_index < max_entries)
		{
			if(CH_RTT_T1.CENTER_RTT_T1[current_index].valid == 1)
            {
				IntraSync_control_Frame.MN_T1[i].RTT_node_id = CH_RTT_T1.CENTER_RTT_T1[current_index].node_id;
				IntraSync_control_Frame.MN_T1[i].T1_frehop_num = CH_RTT_T1.CENTER_RTT_T1[current_index].frehop_num;
				IntraSync_control_Frame.MN_T1[i].T1_slot = CH_RTT_T1.CENTER_RTT_T1[current_index].slot_number;
				IntraSync_control_Frame.MN_T1[i].T1_time_offset = CH_RTT_T1.CENTER_RTT_T1[current_index].time_offset;
//				IntraSync_control_Frame.MN_T1[i].RTT_node_id = CH_RTT_T1.CENTER_RTT_T1[0].node_id;			
//				IntraSync_control_Frame.MN_T1[i].T1_superslot = CH_RTT_T1.CENTER_RTT_T1[0].superframe_number;
//				IntraSync_control_Frame.MN_T1[i].T1_slot = CH_RTT_T1.CENTER_RTT_T1[0].slot_number;
//				IntraSync_control_Frame.MN_T1[i].T1_time_offset = CH_RTT_T1.CENTER_RTT_T1[0].time_offset;
							
				frame_slot = IntraSync_control_Frame.MN_T1[i].T1_slot;
            }
		}
		else
		{
			
			IntraSync_control_Frame.MN_T1[i].RTT_node_id = 0;
			IntraSync_control_Frame.MN_T1[i].T1_frehop_num = 0;
			IntraSync_control_Frame.MN_T1[i].T1_slot = 0;
			IntraSync_control_Frame.MN_T1[i].T1_time_offset = 0;
//			memcpy(&result[i], &ZERO_CENTER, sizeof(Center_node_time_para));
		}
	 }

	IntraSync_control_Frame.crc = 0x1111;
	memcpy(g_SendMsg.data,&IntraSync_control_Frame,sizeof(IntraSyncFrame));

	if(new_time.slot_number == 2580)
	{
		cnt = 2;
	}
	frame2580len = sizeof(IntraSyncFrame);
	
	return frame_maxlen;
}



u32 INTRAINFOR_SYNC_control()
{
	
	INTRAINFOR_SYNC Intrainfor_Sync_control_Frame = {0};
	u16 frame_maxlen = 0;
	u8 copy_count = 0;
	u16 cnt = 0;
	u8 max_entries = 0;
	u8 max_entries1 = 0;
	u16 checksum;
	int i;
	int j;
	frame_maxlen = sizeof(Intrainfor_Sync_control_Frame);
	
	Intrainfor_Sync_control_Frame.frame_type = ctrl_para.frame_flag;//00
	Intrainfor_Sync_control_Frame.frame_len = frame_maxlen;
	Intrainfor_Sync_control_Frame.src_node_id = my_node_para.my_node_id;
	Intrainfor_Sync_control_Frame.dest_node_id = destAddr;
	Intrainfor_Sync_control_Frame.cluster_head = my_node_para.par_id;
	Intrainfor_Sync_control_Frame.slot_number = new_time.slot_number;
	
	max_entries = CH_ICN_table.CH_cnt;
    for (i = 0; i < 2; i++) 
    {
		u8 current_index = destAddr*2 + i;
		
		if (current_index < max_entries) 
		{
			
			Intrainfor_Sync_control_Frame.NC_infor[i].cluster_head_id = CH_ICN_table.C_infor[current_index].cluster_head_id;
			Intrainfor_Sync_control_Frame.NC_infor[i].GW_node_id = CH_ICN_table.C_infor[current_index].selected_gw_id;
//			memcpy(&result[i], &ch_time->CENTER_RTT_T1[current_index], sizeof(Center_node_time_para));
		} 
		else 
		{
			
			Intrainfor_Sync_control_Frame.NC_infor[i].cluster_head_id = 0;
			Intrainfor_Sync_control_Frame.NC_infor[i].GW_node_id = 0;
//			memcpy(&result[i], &ZERO_CENTER, sizeof(Center_node_time_para));
		}
	 }
	    
    max_entries1 = routing_table.route_num;
    for (j = 0; j < 5; j++) 
    {
		u8 current_index1 = destAddr*5 + j;
		
		if (current_index1 < max_entries1) 
		{
			
			Intrainfor_Sync_control_Frame.neighber_route[j].dest_id = routing_table.entries[current_index1].dest_id;
			Intrainfor_Sync_control_Frame.neighber_route[j].source_id = routing_table.self_id;
			Intrainfor_Sync_control_Frame.neighber_route[j].hop_count = routing_table.entries[current_index1].hop_count;
			Intrainfor_Sync_control_Frame.neighber_route[j].seq_num = routing_table.entries[current_index1].seq_num;
//			memcpy(&result[i], &ch_time->CENTER_RTT_T1[current_index], sizeof(Center_node_time_para));
		} 
		else 
		{
			
			Intrainfor_Sync_control_Frame.neighber_route[j].dest_id = 0;
			Intrainfor_Sync_control_Frame.neighber_route[j].source_id = 0;
			Intrainfor_Sync_control_Frame.neighber_route[j].hop_count = 0;
			Intrainfor_Sync_control_Frame.neighber_route[j].seq_num = 0;
//			memcpy(&result[i], &ZERO_CENTER, sizeof(Center_node_time_para));
		}
	 }
    

	Intrainfor_Sync_control_Frame.crc = 0x1111;
	
	memcpy(g_SendMsg.data,&Intrainfor_Sync_control_Frame,sizeof(INTRAINFOR_SYNC));
	
	return frame_maxlen;

}

u32 STATE_CONFIRM_control()
{
	//状态确认帧
	STAT_CONF Stat_Conf_control_Frame = {0};
	u16 frame_maxlen = 0;
	u8 copy_count = 0;
	u16 cnt = 0;
	u8 max_entries = 0;
	u8 max_entries1 = 0;
	u16 checksum;
	int i;
	
	
	frame_maxlen = sizeof(Stat_Conf_control_Frame);
	
	Stat_Conf_control_Frame.frame_type = ctrl_para.frame_flag;//00
	Stat_Conf_control_Frame.frame_len = frame_maxlen;
	Stat_Conf_control_Frame.src_node_id = my_node_para.my_node_id;
	Stat_Conf_control_Frame.dest_node_id = 0xff;
	Stat_Conf_control_Frame.cluster_head = my_node_para.par_id;
	Stat_Conf_control_Frame.slot_number = new_time.slot_number;
	
	max_entries = routing_table.route_num;
	for (i = 0; i < 10; i++) 
	{
		u8 current_index = destAddr*10 + i;
		
		if (current_index < max_entries) 
		{
			Stat_Conf_control_Frame.resource_allo[i].MN_id = routing_table.entries[current_index].dest_id;
			Stat_Conf_control_Frame.resource_allo[i].allocated_slot = current_index + 1;
			S_of_node[i].node_id = routing_table.entries[current_index].dest_id;
			S_of_node[i].slot = current_index + 1;
//			memcpy(&result[i], &ch_time->CENTER_RTT_T1[current_index], sizeof(Center_node_time_para));
		} 
		else 
		{
			Stat_Conf_control_Frame.resource_allo[i].MN_id = 0;
			Stat_Conf_control_Frame.resource_allo[i].allocated_slot = 0;
//			memcpy(&result[i], &ZERO_CENTER, sizeof(Center_node_time_para));
		}
	 }

	Stat_Conf_control_Frame.crc = 0x1111;
	
	memcpy(g_SendMsg.data,&Stat_Conf_control_Frame,sizeof(STAT_CONF));

//	u32 u32len = sizeof(STAT_CONF);
//	sendto(s32Socket,(u8 *)&Stat_Conf_control_Frame,u32len,0,(struct sockaddr *)&addr1,sizeof(struct sockaddr));
//	AOM_DebugInfo("Stat_Conf_control_Frame frame send to other node u32len = %d-\n",u32len);
	
	return frame_maxlen;

}

u32 STATE_CONFIRM_BACK_control()
{
	
	STATE_CONF_BACK StateConf_Back_control_frame = {0};
	u16 frame_maxlen = 0;
	u16 checksum;
	
	frame_maxlen = sizeof(StateConf_Back_control_frame);
	
	StateConf_Back_control_frame.frame_type = ctrl_para.frame_flag;//00
	StateConf_Back_control_frame.frame_len = frame_maxlen;
	StateConf_Back_control_frame.src_node_id = my_node_para.my_node_id;
	StateConf_Back_control_frame.dest_node_id = 0xff;
	StateConf_Back_control_frame.cluster_head = my_node_para.par_id;
	StateConf_Back_control_frame.slot_number = new_time.slot_number;
	StateConf_Back_control_frame.back_sure = 1;
	StateConf_Back_control_frame.timedelay_src = my_node_para.delayof_parid1;
    
	

	StateConf_Back_control_frame.crc = 0x1111;
	
	
	
	memcpy(g_SendMsg.data,&StateConf_Back_control_frame,sizeof(STATE_CONF_BACK));
	
	
	

//	u32 u32len = sizeof(STATE_CONF_BACK);
//	sendto(s32Socket,(u8 *)&StateConf_Back_control_frame,u32len,0,(struct sockaddr *)&addr1,sizeof(struct sockaddr));
//	AOM_DebugInfo("StateConf_Back_control_frame frame send to other node u32len = %d-\n",u32len);
	
	return frame_maxlen;

}

u32 FIXED_DATA_FRAME_control()
{
	FIXED_DATA_FRAME FIXED_DATA_control_frame = {0};
	u16 frame_maxlen = 0;
	u16 checksum;
	frame_maxlen = sizeof(FIXED_DATA_control_frame);
	
	FIXED_DATA_control_frame.frame_type = ctrl_para.frame_flag;//00
	FIXED_DATA_control_frame.frame_len = frame_maxlen;
	FIXED_DATA_control_frame.src_node_id = my_node_para.my_node_id;
	FIXED_DATA_control_frame.dest_node_id = 0xff;
	FIXED_DATA_control_frame.superframe_number = new_time.superframe_number;
	FIXED_DATA_control_frame.slot_number = new_time.slot_number;
	FIXED_DATA_control_frame.timedelay_src = my_node_para.delayof_parid1;
    
//	checksum = getCRC16(&FIXED_DATA_control_frame,37);

	FIXED_DATA_control_frame.crc = 0x11111111;
	
	memcpy(g_SendMsg.data,&FIXED_DATA_control_frame,sizeof(FIXED_DATA_FRAME));
	
//	u32 u32len = sizeof(FIXED_DATA_FRAME);
//	sendto(s32Socket,(u8 *)&FIXED_DATA_control_frame,u32len,0,(struct sockaddr *)&addr1,sizeof(struct sockaddr));
//	AOM_DebugInfo("FIXED_DATA_control_frame frame send to other node u32len = %d-\n",u32len);
	
	return frame_maxlen;

}

int BEACON_FRAME_control()
{
	BEACON_FRAME BEACON_FRAME_control = {0};
	u16 frame_maxlen = 0;
	u16 checksum;
	
	frame_maxlen = sizeof(BEACON_FRAME_control);
	
	BEACON_FRAME_control.frame_type = ctrl_para.frame_flag;//00
	BEACON_FRAME_control.T2_superframe_number = new_time.superframe_number;
	BEACON_FRAME_control.T2_slot_number = new_time.slot_number;
	

	BEACON_FRAME_control.T1_superframe_number = CH_RTT_T1.CENTER_RTT_T1[0].superframe_number;
	BEACON_FRAME_control.T1_slot_number = CH_RTT_T1.CENTER_RTT_T1[0].slot_number;
	BEACON_FRAME_control.T1_time_offset = CH_RTT_T1.CENTER_RTT_T1[0].time_offset;
    
//	checksum = getCRC16(&BEACON_FRAME_control,37);

	BEACON_FRAME_control.crc = 0x11111111;
	
	memcpy(g_SendMsg.data,&BEACON_FRAME_control,sizeof(BEACON_FRAME));

	return frame_maxlen;
}


u32 DATA_FRAME()
{
	DATA_FRAME_moni DATA_FRAME_frame = {0};
	u16 frame_maxlen = 0;
	u16 checksum;
	int i = 0;
	frame_maxlen = sizeof(DATA_FRAME_frame);

	DATA_FRAME_frame.frame_type = ctrl_para.frame_flag;//00
	DATA_FRAME_frame.frame_len = frame_maxlen;
	DATA_FRAME_frame.src_node_id = my_node_para.my_node_id;
	DATA_FRAME_frame.dest_node_id = my_node_para.par_id;

	DATA_FRAME_frame.slot_number = new_time.slot_number;
	DATA_FRAME_frame.superframe_number = new_time.superframe_number;
	DATA_FRAME_frame.timedelay_src = my_node_para.delayof_parid1;

	DATA_FRAME_frame.crc = 0x11111111;
	memcpy(g_SendMsg.data,&DATA_FRAME_frame,sizeof(DATA_FRAME_moni));

	return frame_maxlen;

}

int CHCTRL_FRAME_control()
{
	CHCTROL_FRAME CHCON_FRAME_control = {0};
	u16 frame_maxlen = 0;
    int i;
        
	frame_maxlen = sizeof(CHCON_FRAME_control);

	CHCON_FRAME_control.frame_type = ctrl_para.frame_flag;//00
	CHCON_FRAME_control.T2_superframe_number = new_time.superframe_number;
	CHCON_FRAME_control.T2_slot_number = new_time.slot_number;

	for (i = 0; i < 4; i++)
	{
		CHCON_FRAME_control.CHCT_T1node_time[i].T1_node_id = CH_RTT_data_T1.CENTER_RTT_T1[i].node_id;
		CHCON_FRAME_control.CHCT_T1node_time[i].T1_superframe_number =  CH_RTT_data_T1.CENTER_RTT_T1[i].superframe_number;
		CHCON_FRAME_control.CHCT_T1node_time[i].T1_slot_number = CH_RTT_data_T1.CENTER_RTT_T1[i].slot_number;
		CHCON_FRAME_control.CHCT_T1node_time[i].T1_time_offset = CH_RTT_data_T1.CENTER_RTT_T1[i].time_offset;
	}
        
	CHCON_FRAME_control.crc = 0x11111111;

	memcpy(g_SendMsg.data,&CHCON_FRAME_control,sizeof(CHCTROL_FRAME));

	return frame_maxlen;
}

int ceshi_DATA_FRAME_control()
{
	ceshi_DATA_FRAME ceshi_DATA_control_frame = {0};
	u16 frame_maxlen = 0;
	u16 checksum;

	frame_maxlen = sizeof(ceshi_DATA_control_frame);

	ceshi_DATA_control_frame.frame_type = ctrl_para.frame_flag;//00
	ceshi_DATA_control_frame.frame_len = frame_maxlen;
	ceshi_DATA_control_frame.src_node_id = my_node_para.my_node_id;
	ceshi_DATA_control_frame.dest_node_id = 0xff;
	ceshi_DATA_control_frame.superframe_number = new_time.superframe_number;
	ceshi_DATA_control_frame.slot_number = new_time.slot_number;
	ceshi_DATA_control_frame.crc = 0x11111111;

	memcpy(g_SendMsg.data,&ceshi_DATA_control_frame,sizeof(ceshi_DATA_FRAME));
	return frame_maxlen;
}

int Delayed_Entry_Frame()
{
	Delayed_Entry_FRAME Delayed_Entry_control_frame = {0};
	u16 frame_maxlen = 0;
	u16 checksum;

	frame_maxlen = sizeof(Delayed_Entry_control_frame);

	Delayed_Entry_control_frame.frame_type = ctrl_para.frame_flag;//21
	Delayed_Entry_control_frame.frame_len = frame_maxlen;
	Delayed_Entry_control_frame.src_node_id = my_node_para.my_node_id;
	Delayed_Entry_control_frame.dest_node_id = 0xff;
	Delayed_Entry_control_frame.superframe_number = new_time.superframe_number;
	Delayed_Entry_control_frame.slot_number = new_time.slot_number;
	
	
	Delayed_Entry_control_frame.T2_superframe_number = new_time.superframe_number;
	Delayed_Entry_control_frame.T2_slot_number = new_time.slot_number;
	Delayed_Entry_control_frame.T1_superframe_number = CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt -1].superframe_number;
	Delayed_Entry_control_frame.T1_slot_number = CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt -1].slot_number;
	Delayed_Entry_control_frame.T1_time_offset = CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt -1].time_offset;
	Delayed_Entry_control_frame.T1_frehop_num = CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt -1].frehop_num;
	Delayed_Entry_control_frame.allocated_slot = CH_RTT_T3.neighber_cnt;
	
	if(CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt -1].lifetime == 1)
	{
		Delayed_Entry_control_frame.rtt_node_id = CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt -1].node_id;

		CH_RTT_T3.CENTER_RTT_T1[CH_RTT_T3.neighber_cnt -1].lifetime = 0;
	}
	else
	{
		
		Delayed_Entry_control_frame.rtt_node_id = 0xFF;
	}
	Delayed_Entry_control_frame.crc = 0x11111111;

	memcpy(g_SendMsg.data,&Delayed_Entry_control_frame,sizeof(Delayed_Entry_FRAME));

	return frame_maxlen;

}

int DELAYED_JOIN_Frame()
{
	Delayed_join_FRAME Delayed_join_control_frame = {0};
	u16 frame_maxlen = 0;
	u16 checksum;

	frame_maxlen = sizeof(Delayed_join_control_frame);

	Delayed_join_control_frame.frame_type = ctrl_para.frame_flag;//21
	Delayed_join_control_frame.frame_len = frame_maxlen;
	Delayed_join_control_frame.src_node_id = my_node_para.my_node_id;
	Delayed_join_control_frame.dest_node_id = my_node_para.par_id;
	Delayed_join_control_frame.superframe_number = new_time.superframe_number;
	Delayed_join_control_frame.slot_number = new_time.slot_number;

	Delayed_join_control_frame.crc = 0x11111111;

	memcpy(g_SendMsg.data,&Delayed_join_control_frame,sizeof(Delayed_join_FRAME));

	return frame_maxlen;
}
/*XXX:temp_setChannalPara*/
int setChannalPara(chanCtrlPara_t *ctrlPara)
{
    ctrlPara->symbolspeed = 3;
    ctrlPara->speed = ctrl_para.speed_level;
    ctrlPara->cascadeSlot    = ctrl_para.cascade;
    ctrlPara->workMode  = g_uw_work_mode;
    ctrlPara->R_T_Status = ctrl_para.SR_flag;
    ctrlPara->framType = 0x01;
    ctrlPara->GPIOPin  = 0;
    return 0;
}

int SendToPhy()
{
	int frame_len = 0;
    int datalen[5] = {40,40,76,312,780};
    u8  u8speed = 0;
	unsigned int uw_freq_code_data_join_net_frame[30] = {1,2,3,0,1,2,3,0,1,2,3,0,1,2,3,0,1,2,3,0,1,2,3,4,5,6,7,8,9,0};
	unsigned int uw_freq_code_data_data_frame[10] = {1,2,3,4,5,6,7,8,9,0};
    setChannalPara(&g_SendMsg.chanpara);
    int i;

    if(ctrl_para.SR_flag == 1)
    {
    	g_SendMsg.sendFramLen = frame_len;
    	g_SendMsg.receivetd = 0;
    }
    else if (ctrl_para.SR_flag == 2 && my_node_para.my_node_role == MN_Node)
    {
    	g_SendMsg.sendFramLen = 0;
    	if(g_SyncMode == 1)
    	{
			if(ctrl_para.speed_level > 0)
			{
//	    		g_SendMsg.receivetd = my_node_para.delayof_parid - 60;
				g_SendMsg.receivetd = 0;
//				g_SendMsg.receivetd = my_node_para.delayof_parid;
			}
			else
			{
				g_SendMsg.receivetd = 0;
			}
    	}
    	else if(g_SyncMode == 2)
    	{
    		
			if(ctrl_para.speed_level > 0)
			{
	    		g_SendMsg.receivetd = my_node_para.delayof_parid1;
//	    		g_SendMsg.receivetd = 0;
			}
			else
			{
				g_SendMsg.receivetd = 0;
			}
    	}
    }
    else if (ctrl_para.SR_flag == 2 && my_node_para.my_node_role == CH_Node)
    {
    	g_SendMsg.sendFramLen = 0;
    	if(g_SyncMode == 1)
    	{
			if(ctrl_para.speed_level > 0)
			{
//	    		g_SendMsg.receivetd = ch_time_table.delayofnode - 60;
				g_SendMsg.receivetd = 0;
//				g_SendMsg.receivetd = ch_time_table.delayofnode;
			}
			else
			{
				g_SendMsg.receivetd = 0;
			}
    	}
    	else if(g_SyncMode == 2)
    	{
			if(ctrl_para.speed_level > 0)
			{
//				g_SendMsg.receivetd = ch_time_table1.delayofnode;
                          
				for (i = 0; i < 4; i++)
				{
					if(ch_time_table1.delayofnode[i].source_node_id == ctrl_para.node_of_delay)
					{
						g_SendMsg.receivetd = ch_time_table1.delayofnode[i].delayofnode;
					}
				}         
			}
			else
			{
				g_SendMsg.receivetd = 0;
			}
    	}
    }

	g_SendMsg.netstat = g_SlotMode;
	if(g_SendMsg.chanpara.workMode == 0)
	{
//	    memcpy((unsigned int *)(PS2PL_SENDMSG_CHN_A), &g_SendMsg, sizeof(g_SendMsg));//下发测试数据
	    if (ctrl_para.SR_flag == 1)
	    {
	        u8speed = g_SendMsg.chanpara.speed;
//	        memcpy((unsigned int *)(PS2PL_SENDMSG_CHN_A), &g_SendMsg, 40);
//	        memcpy((unsigned int *)(PS2PL_SENDMSG_CHN_A+1240), &g_SendMsg.data, datalen[u8speed]);
	        memcpy((unsigned int *)(PS2PL_SENDMSG_CHN_A), &g_SendMsg, datalen[u8speed]+1216);
	    }
	    else
	    {
	        memcpy((unsigned int *)(PS2PL_SENDMSG_CHN_A), &g_SendMsg, 16);
	    }
	}
	else if(g_SendMsg.chanpara.workMode == 1)
	{
		g_uw_speed_show     = g_SendMsg.chanpara.speed;
		g_uw_recv_send_show = ctrl_para.SR_flag;
		g_uw_frame_flag_show = ctrl_para.frame_flag;
		g_uw_member_show    = my_node_para.my_node_role; 
		g_uw_my_node_id_show = my_node_para.my_node_id;	
		g_uw_par_node_id_show = my_node_para.par_id;	
		/*XXX:temp_workMode_speed*/
//		memcpy(g_SendMsg.freqCode, g_uw_freq_code_data,1200);
//	    memcpy((unsigned int *)(PS2PL_SENDMSG_CHN_A), &g_SendMsg, sizeof(g_SendMsg));//下发测试数据
	    if(g_SendMsg.chanpara.speed == 0)
	    {
			memcpy(g_SendMsg.freqCode, uw_freq_code_data_join_net_frame, 30 * sizeof(unsigned int));
	    }
		else
		{
			memcpy(g_SendMsg.freqCode, uw_freq_code_data_data_frame, 10 * sizeof(unsigned int));
		}
	    if (ctrl_para.SR_flag == 1)
	    {
	        u8speed = g_SendMsg.chanpara.speed;
//	        memcpy((unsigned int *)(PS2PL_SENDMSG_CHN_A), &g_SendMsg, 40);
//	        memcpy((unsigned int *)(PS2PL_SENDMSG_CHN_A+1240), &g_SendMsg.data, datalen[u8speed]);
	        memcpy((unsigned int *)(PS2PL_SENDMSG_CHN_A), &g_SendMsg, datalen[u8speed]+1216);
	    }
	    else
	    {
	        memcpy((unsigned int *)(PS2PL_SENDMSG_CHN_A), &g_SendMsg, 1216);
	    }	
	}

    memcpy((unsigned int *)(PS2PL_SENDMSG_CHN_A+7616), &(g_SendMsg.netstat), 40);

    frame_len = sizeof(g_SendMsg);
    return frame_len;
}


void hm_voice_up()
{
	if(g_uc_write_ad_data_flag == 1)
	{
		XGpioPs_WritePin(&Gpio, VOICE_DA_DATA_SEND, 0x1);
		XGpioPs_WritePin(&Gpio, VOICE_DA_DATA_SEND, 0x0);
		g_uc_write_ad_data_flag = 0;
	}
}

#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "time.h"
#include "main.h"
#include "commen.h"
#include "stdint.h"
#include "CRC.h"
#include "base_com.h"
#include "ap_getcmd.h"
#include "wire_order_creat.h"
#include "hm_uplink.h"
#include "hm_downlink.h"

void SendToZzwBroadcastLocationInfo();
void SendToZzwSelectFreq();

u32    beam_number = 0;
extern Queue queue[8];
extern u8 my_node_id;
extern UDP_Packet* head;  // 链表头节点指针
extern node_time_para my_time_para;
extern u8 frame_flag;
extern ZZW_SYSTEM_CONFIG_TYPE system_para;
extern u8 tem_complete;
extern u8 temflag;
extern Wire_State_Infor_Local wire1_information;
extern Wire_Time_Infor_All wire1_time;
extern u8 ap_cmd_type;
Control_Frame_Header control_Header;
Data_Frame_Header data_Header;
u8 rec_beam_num = 1;
u32 slot_flag;
extern Wire_State_Infor wire_state;
extern recv_ap_str recvap_cmd;
extern u8 ap_cmd_type;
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
extern BestBeamPairManager manager;

u16 cnt_back=0;
u32 g_u32SendTrackFdbkNum=0;
u8 g_u8HeartJumpDelaySend = 0;
u8 g_u8SilentMode = 0;/*0是正常模式；1是静默模式（只收不发）*/
u8 g_u8TxWaveBeam = 11;
u8 g_u8RxWaveBeam = 10;
u8 g_u8ZzwMode = 1; /*1表示正常模式；2表示中继模式；*/
u8 g_u8ZzwRelayNodeID = 1; /*1~6*/
u8 g_u8ZzwWorkBand = 0; /*0:20M；1:10M；2:5M*/
u8 g_u8ZzwWorkFreqBand = 0; /*0:频段1；1: 频段2；2: 频段3*/
u8 g_u8ZzwTxPower = 0; /*0:大功率；1: 中功率；2: 小功率*/
u8 g_u8ZzwSelfNodeID = 1; /*1~6*/
u8 g_u8ZzwFreqMonitorSwitch = 0; /*0：关闭；1：打开*/
u8 g_u8ZzwNetStatus = 0;  /*0：未同步；1：已同步未入网；2：已入网*/
u8 g_u8DirectedTransID = 1;  /*1：使用奇时隙；2：使用偶时隙；3：使用全部时隙*/
u8 g_u8WorkBand = 1;/*1:300M*/
u8 g_u8WorkFreqBand = 1; /*1:26Ghz*/
s8 g_s8WireTemp = 0;   /*-128~127*/
s8 g_s8ChipTemp = 0;   /*-128~127*/
u8 g_u8AbnormalStatus = 0;
u16 g_u16ZzwSelectFreq = 0;
u32 frame_len;
Location_Info Location_Info_Frame;
FreqSpec_Monitor_Info FreqSpec_Monitor_Info_Frame;

typedef struct{
	unsigned int hello_frame;
	unsigned int hello_back_frame;
	unsigned int intra_sync_frame;
	unsigned int net_control_frame;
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




//发送
void hm_uplink()
{
	switch (ctrl_para.frame_flag)
	{
	case 0x00:


		break;
	case 0x01:
		frame_len = Hello_control();


		g_sSend_frame_count.hello_frame++;
		break;
	case 0x02:
		frame_len = Hello_Back_control();

		g_sSend_frame_count.hello_back_frame++;
		break;
	case 0x03:
		frame_len = INTRA_SYNC_control();
		g_sSend_frame_count.intra_sync_frame ++ ;
		break;
	case 0x05:
		frame_len = NETCTRL_control();
		g_sSend_frame_count.net_control_frame ++ ;
		break;
	case 0x06:
		frame_len = DATA_frame();
		g_sSend_frame_count.data_frame ++ ;
		break;
	case 0x0C:

		g_sSend_frame_count.intra_sync_frame ++ ;
		break;
	case 99:

//		printf("don't do nothing\n");


    default:
    break;
	}

}



u32 Hello_control()
{

	HelloFrame hello_frame = {0};
	u16 frame_maxlen = 0;



	frame_maxlen = sizeof(HelloFrame);
	
	hello_frame.u8frame_type = ctrl_para.frame_flag;//00
	hello_frame.u8my_nodeid = my_node_para.my_node_id;
	hello_frame.u8dest_node = 0xff;
	hello_frame.u8par_id = 1;
	hello_frame.u16tx_beam_index = ctrl_para.beam_num;
	hello_frame.u16rx_beam_index = 1000;
	hello_frame.u16peer_tx_beam = 1000;
	hello_frame.u16peer_rx_beam = 1000;
	hello_frame.crc = 0x11111111;


	memcpy((void*)0x400020CC,&hello_frame,56);
	return frame_maxlen;
	
}

u32 Hello_Back_control()
{

	HelloFrame hello_backframe = {0};
	u16 frame_maxlen = 0;

	frame_maxlen = sizeof(HelloFrame);

	hello_backframe.u8frame_type = ctrl_para.frame_flag;//00
	hello_backframe.u8my_nodeid = my_node_para.my_node_id;
	hello_backframe.u8dest_node = 0xff;
	hello_backframe.u8par_id = 1;
	hello_backframe.u16tx_beam_index = ctrl_para.beam_num;
	hello_backframe.u16rx_beam_index = manager.best_pair.local_rx_beam;
	hello_backframe.u16peer_tx_beam = manager.best_pair.peer_tx_beam;
	hello_backframe.u16peer_rx_beam = 1000;

	hello_backframe.crc = 0x11111111;


	memcpy((void*)0x400020CC,&hello_backframe,56);
	return frame_maxlen;
}

u32 INTRA_SYNC_control()
{

	HelloFrame IntraSync_control_Frame = {0};
	u16 frame_maxlen = 0;

	frame_maxlen = sizeof(HelloFrame);

	IntraSync_control_Frame.u8frame_type = ctrl_para.frame_flag;//00
	IntraSync_control_Frame.u8my_nodeid = my_node_para.my_node_id;
	IntraSync_control_Frame.u8dest_node = 0xff;
	IntraSync_control_Frame.u8par_id = 1;
	IntraSync_control_Frame.u16tx_beam_index = ctrl_para.beam_num;
	IntraSync_control_Frame.u16rx_beam_index = manager.best_pair.local_rx_beam;
	IntraSync_control_Frame.u16peer_tx_beam = manager.best_pair.peer_tx_beam;
	IntraSync_control_Frame.u16peer_rx_beam = 1000;


	IntraSync_control_Frame.crc = 0x11111111;

//	memcpy(cl_frame_buf,&IntraSync_control_Frame,sizeof(HelloFrame));
	memcpy((void*)0x400020CC,&IntraSync_control_Frame,56);
	return frame_maxlen;
}

u32 NETCTRL_control()
{
	HelloFrame IntraSync_control_Frame = {0};
	u16 frame_maxlen = 0;

	frame_maxlen = sizeof(HelloFrame);

	IntraSync_control_Frame.u8frame_type = ctrl_para.frame_flag;//00
	IntraSync_control_Frame.u8my_nodeid = my_node_para.my_node_id;
	IntraSync_control_Frame.u8dest_node = 0xff;
	IntraSync_control_Frame.u8par_id = 1;
	IntraSync_control_Frame.u16tx_beam_index = ctrl_para.beam_num;
	IntraSync_control_Frame.u16rx_beam_index = manager.best_pair.local_rx_beam;
	IntraSync_control_Frame.u16peer_tx_beam = manager.best_pair.peer_tx_beam;
	IntraSync_control_Frame.u16peer_rx_beam = 1000;


	IntraSync_control_Frame.crc = 0x11111111;

	memcpy((void*)0x400020CC,&IntraSync_control_Frame,56);
	return frame_maxlen;
}

u32 DATA_frame()
{
	HelloFrame IntraSync_control_Frame = {0};
	u16 frame_maxlen = 0;

	frame_maxlen = sizeof(HelloFrame);

	IntraSync_control_Frame.u8frame_type = ctrl_para.frame_flag;//00
	IntraSync_control_Frame.u8my_nodeid = my_node_para.my_node_id;
	IntraSync_control_Frame.u8dest_node = 0xff;
	IntraSync_control_Frame.u8par_id = 1;
	IntraSync_control_Frame.u16tx_beam_index = ctrl_para.beam_num;
	IntraSync_control_Frame.u16rx_beam_index = manager.best_pair.local_rx_beam;
	IntraSync_control_Frame.u16peer_tx_beam = manager.best_pair.peer_tx_beam;
	IntraSync_control_Frame.u16peer_rx_beam = 1000;


	IntraSync_control_Frame.crc = 0x11111111;

	memcpy((void*)0x400020CC,&IntraSync_control_Frame,56);
	return frame_maxlen;
}

void send_control_para()
{
	int net_or_not;
	Para_control control_para = {0};
	//1.模式参数
	control_para.model_para = 0xA5A5A5A5;
	//2.频点控制参数
	control_para.dbf_para =  26;
	//3.天线参数
	control_para.beam_number = ctrl_para.beam_num;
	//4。时隙补偿
	control_para.slot_tod = 2;
	//5.远程升级
	control_para.remote_upgrade = 0;
	//6.开关机
	control_para.on_off = 1;
	//7.收发标志位
	control_para.SR_flag = ctrl_para.SR_flag;
	//8.级联位数
	control_para.cascade = ctrl_para.cascade;
	//9.速率档
	control_para.speed_level = ctrl_para.speed_level;
	//10.编码块
	control_para.code_blocks = ctrl_para.code_blocks;
	//11.帧标志
	control_para.frame_flag = ctrl_para.frame_flag;

	memcpy((void*)control_para_buf,&control_para,sizeof(control_para));

	CCreate(system_para.wire_dire_flag,system_para.node_role,ctrl_para.beam_num,slot_flag);//产生波束编号beam_num\收发标志位。

	frame_type = ((u32)my_node_para.my_node_id<<24)|frame_type;
	net_or_not = my_node_para.my_node_state;

}

void send_to_ap()
{
//	u16 checksum;
//	unsigned char command[12] = {0};
//
//	u32 u32CmdLen = 0;
//	u32 u32DataFlagAndLen = 0;
//	int j = 0;
//	int i = 0;
//	u8 *pu8HeartJump = NULL;
//	u8 *pu8LocationInfo = NULL;
//	u8 *pu8FreqSpecMonitorInfo = NULL;
//
////	if (temflag == 1)
////	{
//////		temflag = 0;
////		repotr_cnt = repotr_cnt + 1;
////		if(repotr_cnt >= 3)
////		{
////			temflag = 0;
////			repotr_cnt = 0;
////			i = 0;
////		}
////
////		ap_cmd_type = 0x30;
//////		memcpy(frame_type_buf + 0x06,&ap_cmd_type,sizeof(ap_cmd_type));
////	}
//	if ((479 == my_time_para.complex_number)&&(7 == my_time_para.slot_number))
//	{
//	    if (0 == ap_cmd_type)
//	    {
//		    ap_cmd_type = 0x40;
//	    }
//		else
//        {
//            g_u8HeartJumpDelaySend = 1;
//		}
//	}
//	if ((479 == my_time_para.complex_number)&&(7 == my_time_para.slot_number))
//	{
//        if(1 == g_u8HeartJumpDelaySend)
//        {
//            g_u8HeartJumpDelaySend = 0;
//			ap_cmd_type = 0x40;
//		}
//	}
//
//	switch(ap_cmd_type)
//	{
//		case 0x10:
//			to_ap_frame.cmd_flag = 1;
//			to_ap_frame.cmd_length = 6;
//			to_ap_frame.data = send_ap;
//
//			command[0] = 0x10;
//			command[1] = 0x00;
//			command[2] = 0x01;
//			command[3] = system_para.msystemMode;
//			checksum = crc_ccitt(&command[0],4);
//			command[4] = (checksum >> 8) & 0xFF;
//			command[5] = checksum & 0xFF;
//			command[6] = 0x00;
//			command[7] = 0x00;
//			memcpy(ap_frame_buf,&command,8);
//
//			u32CmdLen = to_ap_frame.cmd_length;
////			send_ap.cmd_type = 0x10;
////			send_ap.data_length = 1;
////			send_ap.cmd_data = system_para.msystemMode;
////
////			checksum = crc_ccitt(&send_ap,4);
////			send_ap.crc = checksum;
//			break;
//
//		case 0x11:
//			to_ap_frame.cmd_flag = 1;
//			to_ap_frame.cmd_length = 6;
//
//			command[0] = 0x11;
//			command[1] = 0x00;
//			command[2] = 0x01;
//			command[3] = system_para.p2p_Role;
//			checksum = crc_ccitt(&command[0],4);
//			command[4] = (checksum >> 8) & 0xFF;
//			command[5] = checksum & 0xFF;
//			command[6] = 0x00;
//			command[7] = 0x00;
//			memcpy(ap_frame_buf,&command,8);
//			u32CmdLen = to_ap_frame.cmd_length;
//
////			send_ap.cmd_type = 0x11;
////			send_ap.data_length = 1;
////			send_ap.cmd_data = system_para.p2p_Role;
////
////			checksum = crc_ccitt(&send_ap,4);
////			send_ap.crc = checksum;
//
//			to_ap_frame.data = send_ap;
////			memcpy(ap_frame_buf,&to_ap_frame,sizeof(AP_frame));
//
//			break;
//		case 0x12:
//
//			if (node_net_state == 2)
//			{
//				to_ap_frame.cmd_flag = 1;
//				to_ap_frame.cmd_length = 6;
//				command[0] = 0x12;
//				command[1] = 0x00;
//				command[2] = 0x01;
//				command[3] = 0x01;
//				checksum = crc_ccitt(&command[0],4);
//				command[4] = (checksum >> 8) & 0xFF;
//				command[5] = checksum & 0xFF;
//				command[6] = 0x00;
//				command[7] = 0x00;
//				memcpy(ap_frame_buf,&command,8);
//
////				send_ap.cmd_type = 0x12;
////				send_ap.data_length = 1;
////				send_ap.cmd_data = 0x01;
////
////				checksum = crc_ccitt(&send_ap,4);
////				send_ap.crc = checksum;
//
//				to_ap_frame.data = send_ap;
////				memcpy(ap_frame_buf,&to_ap_frame,sizeof(AP_frame));
//			}
//			else
//			{
////				to_ap_frame.cmd_flag = 0;
////				to_ap_frame.cmd_length = 6;
//
//				command[0] = 0x12;
//				command[1] = 0x00;
//				command[2] = 0x01;
//				command[3] = 0x00;
//				checksum = crc_ccitt(&command[0],4);
//				command[4] = (checksum >> 8) & 0xFF;
//				command[5] = checksum & 0xFF;
//				command[6] = 0x00;
//				command[7] = 0x00;
//				memcpy(ap_frame_buf,&command,8);
//
//
////				send_ap.cmd_type = 0x12;
////				send_ap.data_length = 1;
////				send_ap.cmd_data = 0x00;
////
////				checksum = crc_ccitt(&send_ap,4);
////				send_ap.crc = checksum;
////
////				to_ap_frame.data = send_ap;
////				memcpy(ap_frame_buf,&to_ap_frame,sizeof(AP_frame));
//
//			}
//			u32CmdLen = 6;
//			break;
//		case 0x13:
//
//			command[0] = 0x13;
//			command[1] = 0x00;
//			command[2] = 0x01;
//			command[3] = system_para.mUserRate-1;
//			checksum = crc_ccitt(&command[0],4);
//			command[4] = (checksum >> 8) & 0xFF;
//			command[5] = checksum & 0xFF;
//			command[6] = 0x00;
//			command[7] = 0x00;
//			memcpy(ap_frame_buf,&command,8);
//			u32CmdLen = 6;
////			to_ap_frame.cmd_flag = 1;
////			to_ap_frame.cmd_length = 6;
////
////			send_ap.cmd_type = 0x13;
////			send_ap.data_length = 1;
////			send_ap.cmd_data = system_para.mUserRate;
////
////			checksum = crc_ccitt(&send_ap,4);
////			send_ap.crc = checksum;
////
////			to_ap_frame.data = send_ap;
////			memcpy(ap_frame_buf,&to_ap_frame,sizeof(AP_frame));
//
//
//			break;
//		case 0x14:
//			command[0] = 0x14;
//			command[1] = 0x00;
//			command[2] = 0x01;
//			command[3] = system_para.mMac;
//			checksum = crc_ccitt(&command[0],4);
//			command[4] = (checksum >> 8) & 0xFF;
//			command[5] = checksum & 0xFF;
//			command[6] = 0x00;
//			command[7] = 0x00;
//			memcpy(ap_frame_buf,&command,8);
//			u32CmdLen = 6;
////			to_ap_frame.cmd_flag = 1;
////			to_ap_frame.cmd_length = 6;
////
////			send_ap.cmd_type = 0x14;
////			send_ap.data_length = 1;
////			send_ap.cmd_data = system_para.mMac;
////
////			checksum = crc_ccitt(&send_ap,4);
////			send_ap.crc = checksum;
////
////			to_ap_frame.data = send_ap;
////			memcpy(ap_frame_buf,&to_ap_frame,sizeof(AP_frame));
//
//
//
//			break;
//		case 0x15:
//			command[0] = 0x15;
//			command[1] = 0x00;
//			command[2] = 0x01;
//			command[3] = system_para.node_role;
//			checksum = crc_ccitt(&command[0],4);
//			command[4] = (checksum >> 8) & 0xFF;
//			command[5] = checksum & 0xFF;
//			command[6] = 0x00;
//			command[7] = 0x00;
//			memcpy(ap_frame_buf,&command,8);
//			u32CmdLen = 6;
//
//
//			break;
//		case 0x16:
//
//			break;
//		case 0x17:
//			command[0] = 0x17;
//			command[1] = 0x00;
//			command[2] = 0x01;
//			command[3] = (u8)g_u16DestId;
//			checksum = crc_ccitt(&command[0],4);
//			command[4] = (checksum >> 8) & 0xFF;
//			command[5] = checksum & 0xFF;
//			command[6] = 0x00;
//			command[7] = 0x00;
//			memcpy(ap_frame_buf,&command,8);
//			u32CmdLen = 6;
//
//			break;
//		case 0x18:
//			command[0] = 0x18;
//			command[1] = 0x00;
//			command[2] = 0x01;
//			command[3] = (u8)g_u8SilentMode;
//			checksum = crc_ccitt(&command[0],4);
//			command[4] = (checksum >> 8) & 0xFF;
//			command[5] = checksum & 0xFF;
//			command[6] = 0x00;
//			command[7] = 0x00;
//			memcpy(ap_frame_buf,&command,8);
//			u32CmdLen = 6;
//
//			break;
//		case 0x19:
//			command[0] = 0x19;
//			command[1] = 0x00;
//			command[2] = 0x03;
//			command[3] = (u8)log_f;
//			command[4] = g_u8TxWaveBeam;
//			command[5] = g_u8RxWaveBeam;
//			checksum = crc_ccitt(&command[0],6);
//			command[6] = (checksum >> 8) & 0xFF;
//			command[7] = checksum & 0xFF;
//			memcpy(ap_frame_buf,&command,8);
//			u32CmdLen = 8;
//
//			break;
//
//		case 0x21:
//			command[0] = 0x21;
//			command[1] = 0x00;
//			command[2] = 0x01;
//			command[3] = g_u8DirectedTransID;
//			checksum = crc_ccitt(&command[0],4);
//			command[4] = (checksum >> 8) & 0xFF;
//			command[5] = checksum & 0xFF;
//			command[6] = 0x00;
//			command[7] = 0x00;
//			memcpy(ap_frame_buf,&command,8);
//			u32CmdLen = 6;
//
//			break;
//		case 0x22:
//			command[0] = 0x22;
//			command[1] = 0x00;
//			command[2] = 0x01;
//			command[3] = system_para.mUserRate-1;
//			checksum = crc_ccitt(&command[0],4);
//			command[4] = (checksum >> 8) & 0xFF;
//			command[5] = checksum & 0xFF;
//			command[6] = 0x00;
//			command[7] = 0x00;
//			memcpy(ap_frame_buf,&command,8);
//			u32CmdLen = 6;
//
//			break;
//		case 0x23:
//			command[0] = 0x23;
//			command[1] = 0x00;
//			command[2] = 0x01;
//			command[3] = g_u8WorkFreqBand;
//			checksum = crc_ccitt(&command[0],4);
//			command[4] = (checksum >> 8) & 0xFF;
//			command[5] = checksum & 0xFF;
//			command[6] = 0x00;
//			command[7] = 0x00;
//			memcpy(ap_frame_buf,&command,8);
//			u32CmdLen = 6;
//
//			break;
//
//		case 0x30:  //360
//			g_s8WireTemp = 41;
//			command[0] = 0x30;
//			command[1] = 0x00;
//			command[2] = 0x01;
//			command[3] = g_s8WireTemp;
//			checksum = crc_ccitt(&command[0],4);
//			command[4] = (checksum >> 8) & 0xFF;
//			command[5] = checksum & 0xFF;
//			command[6] = 0x00;
//			command[7] = 0x00;
//			memcpy(ap_frame_buf,&command,8);
//			u32CmdLen = 6;
//
//			break;
//		case 0x31:
//			command[0] = 0x31;
//			command[1] = 0x00;
//			command[2] = 0x04;
//			command[3] = 0x01;
//			command[4] = 0x34;
//			command[5] = 0xD9;
//			command[6] = 0xBA;
//			checksum = crc_ccitt(&command[0],7);
//			command[7] = (checksum >> 8) & 0xFF;
//			command[8] = checksum & 0xFF;
//
//			memcpy(ap_frame_buf,&command,9);
//			u32CmdLen = 9;
//
//			break;
//		case 0x32:
//			g_s8ChipTemp = 42;
//			command[0] = 0x32;
//			command[1] = 0x00;
//			command[2] = 0x01;
//			command[3] = g_s8ChipTemp;
//			checksum = crc_ccitt(&command[0],4);
//			command[4] = (checksum >> 8) & 0xFF;
//			command[5] = checksum & 0xFF;
//			command[6] = 0x00;
//			command[7] = 0x00;
//			memcpy(ap_frame_buf,&command,8);
//			u32CmdLen = 6;
//
//			break;
//		case 0x33:
//			command[0] = 0x33;
//			command[1] = 0x00;
//			command[2] = 0x01;
//			if(system_para.msystemMode == 1)
//			{
//				command[3] = 1;
//			}
//			else if(system_para.msystemMode == 2)
//			{
//				command[3] = 2;
//			}
//			else
//			{
//				command[3] = 255;
//			}
//			checksum = crc_ccitt(&command[0],4);
//			command[4] = (checksum >> 8) & 0xFF;
//			command[5] = checksum & 0xFF;
//			command[6] = 0x00;
//			command[7] = 0x00;
//			memcpy(ap_frame_buf,&command,8);
//			u32CmdLen = 6;
//
//			break;
//		case 0x34:
//			command[0] = 0x34;
//			command[1] = 0x00;
//			command[2] = 0x01;
//			command[3] = system_para.p2p_Role;
//
//			checksum = crc_ccitt(&command[0],4);
//			command[4] = (checksum >> 8) & 0xFF;
//			command[5] = checksum & 0xFF;
//			command[6] = 0x00;
//			command[7] = 0x00;
//			memcpy(ap_frame_buf,&command,8);
//			u32CmdLen = 6;
//
//			break;
//		case 0x38:
//			g_u8AbnormalStatus = 3;
//			command[0] = 0x38;
//			command[1] = 0x00;
//			command[2] = 0x01;
//			command[3] = g_u8AbnormalStatus;
//
//			checksum = crc_ccitt(&command[0],4);
//			command[4] = (checksum >> 8) & 0xFF;
//			command[5] = checksum & 0xFF;
//			command[6] = 0x00;
//			command[7] = 0x00;
//			memcpy(ap_frame_buf,&command,8);
//			u32CmdLen = 6;
//
//			break;
//		case 0x40:
//
//			#if 0
//			Heart_jump_Frame.cmd_type = 0x40;
//			Heart_jump_Frame.data_length = SP_Htons(244);
////			Heart_jump_Frame.reserve = 0;
//
//			Heart_jump_Frame.node_net_state = SP_Htonl(0x12345678);
//
//			Heart_jump_Frame.node_1_net_connect = SP_Htons(0x1234);
//			Heart_jump_Frame.node_2_net_connect = SP_Htons(0x5678);
//			Heart_jump_Frame.node_3_net_connect = SP_Htons(0x0000);
//			Heart_jump_Frame.node_4_net_connect = SP_Htons(0x0004);
//			Heart_jump_Frame.node_5_net_connect = SP_Htons(0x0000);
//			Heart_jump_Frame.node_6_net_connect = SP_Htons(0x0006);
//			Heart_jump_Frame.node_7_net_connect = SP_Htons(0x0000);
//			Heart_jump_Frame.node_8_net_connect = SP_Htons(0x0008);
//
//			for( j =0;j<8;j++)
//			{
//				Heart_jump_Frame.node_1_place_info[j].node_id = my_node_id;
//				Heart_jump_Frame.node_1_place_info[j].LON_NorS = 0x00;
//				Heart_jump_Frame.node_1_place_info[j].LON_F = SP_Htons(0x1234);
//				Heart_jump_Frame.node_1_place_info[j].LON_D = SP_Htonl(0);
//				Heart_jump_Frame.node_1_place_info[j].LON_S = SP_Htonl(0);
//
//				Heart_jump_Frame.node_1_place_info[j].LAT_NorS = SP_Htonl(0);
//				Heart_jump_Frame.node_1_place_info[j].LAT_D = SP_Htonl(0);
//				Heart_jump_Frame.node_1_place_info[j].LAT_S = SP_Htonl(0);
//
//				Heart_jump_Frame.node_1_place_info[j].HIGH = SP_Htonl(0);
//
//			}
//            #endif
////			memset(&Heart_jump_Frame,0,sizeof(Heart_jump_Frame));
////			pu8HeartJump = &Heart_jump_Frame;
////			pu8HeartJump[0]=0x40;
////			pu8HeartJump[1]=0x00;
////			pu8HeartJump[2]=0x4B;
////			//节点入网状态
////			pu8HeartJump[3]=((g_au8NodeOnline[1]&3)<<6)|((g_au8NodeOnline[2]&3)<<4)|((g_au8NodeOnline[3]&3)<<2)|((g_au8NodeOnline[4]&3));
////			pu8HeartJump[4]=((g_au8NodeOnline[5]&3)<<6)|((g_au8NodeOnline[6]&3)<<4)|((g_au8NodeOnline[7]&3)<<2)|((g_au8NodeOnline[8]&3));
////			//节点1上报的邻节点连接关系
////			pu8HeartJump[5]=((g_struMacWaveBeamNeighberTable[1].au8NeigerConnectStatus[1]&3)<<6)|((g_struMacWaveBeamNeighberTable[1].au8NeigerConnectStatus[2]&3)<<4)
////			               |((g_struMacWaveBeamNeighberTable[1].au8NeigerConnectStatus[3]&3)<<2)|((g_struMacWaveBeamNeighberTable[1].au8NeigerConnectStatus[4]&3));
////			pu8HeartJump[6]=((g_struMacWaveBeamNeighberTable[1].au8NeigerConnectStatus[5]&3)<<6)|((g_struMacWaveBeamNeighberTable[1].au8NeigerConnectStatus[6]&3)<<4)
////				           |((g_struMacWaveBeamNeighberTable[1].au8NeigerConnectStatus[7]&3)<<2)|((g_struMacWaveBeamNeighberTable[1].au8NeigerConnectStatus[8]&3));
////			//节点2上报的邻节点连接关系
////		    pu8HeartJump[7]=((g_struMacWaveBeamNeighberTable[2].au8NeigerConnectStatus[1]&3)<<6)|((g_struMacWaveBeamNeighberTable[2].au8NeigerConnectStatus[2]&3)<<4)
////						  |((g_struMacWaveBeamNeighberTable[2].au8NeigerConnectStatus[3]&3)<<2)|((g_struMacWaveBeamNeighberTable[2].au8NeigerConnectStatus[4]&3));
////		    pu8HeartJump[8]=((g_struMacWaveBeamNeighberTable[2].au8NeigerConnectStatus[5]&3)<<6)|((g_struMacWaveBeamNeighberTable[2].au8NeigerConnectStatus[6]&3)<<4)
////						  |((g_struMacWaveBeamNeighberTable[2].au8NeigerConnectStatus[7]&3)<<2)|((g_struMacWaveBeamNeighberTable[2].au8NeigerConnectStatus[8]&3));
////
////			//节点3上报的邻节点连接关系
////			pu8HeartJump[9]=((g_struMacWaveBeamNeighberTable[3].au8NeigerConnectStatus[1]&3)<<6)|((g_struMacWaveBeamNeighberTable[3].au8NeigerConnectStatus[2]&3)<<4)
////						|((g_struMacWaveBeamNeighberTable[3].au8NeigerConnectStatus[3]&3)<<2)|((g_struMacWaveBeamNeighberTable[3].au8NeigerConnectStatus[4]&3));
////			pu8HeartJump[10]=((g_struMacWaveBeamNeighberTable[3].au8NeigerConnectStatus[5]&3)<<6)|((g_struMacWaveBeamNeighberTable[3].au8NeigerConnectStatus[6]&3)<<4)
////						|((g_struMacWaveBeamNeighberTable[3].au8NeigerConnectStatus[7]&3)<<2)|((g_struMacWaveBeamNeighberTable[3].au8NeigerConnectStatus[8]&3));
////
////			//节点4上报的邻节点连接关系
////			pu8HeartJump[11]=((g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[1]&3)<<6)|((g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[2]&3)<<4)
////						|((g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[3]&3)<<2)|((g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[4]&3));
////			pu8HeartJump[12]=((g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[5]&3)<<6)|((g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[6]&3)<<4)
////						|((g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[7]&3)<<2)|((g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[8]&3));
////
////			//节点5上报的邻节点连接关系
////			pu8HeartJump[13]=((g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[1]&3)<<6)|((g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[2]&3)<<4)
////						|((g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[3]&3)<<2)|((g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[4]&3));
////			pu8HeartJump[14]=((g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[5]&3)<<6)|((g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[6]&3)<<4)
////						|((g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[7]&3)<<2)|((g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[8]&3));
////
////			//节点6上报的邻节点连接关系
////			pu8HeartJump[15]=((g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[1]&3)<<6)|((g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[2]&3)<<4)
////						|((g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[3]&3)<<2)|((g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[4]&3));
////			pu8HeartJump[16]=((g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[5]&3)<<6)|((g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[6]&3)<<4)
////						|((g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[7]&3)<<2)|((g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[8]&3));
//            #if 0
//			//节点7上报的邻节点连接关系
//			pu8HeartJump[17]=((g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[1]&3)<<6)|((g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[2]&3)<<4)
//						|((g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[3]&3)<<2)|((g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[4]&3));
//			pu8HeartJump[18]=((g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[5]&3)<<6)|((g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[6]&3)<<4)
//						|((g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[7]&3)<<2)|((g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[8]&3));
//
//			//节点8上报的邻节点连接关系
//			pu8HeartJump[19]=((g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[1]&3)<<6)|((g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[2]&3)<<4)
//						|((g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[3]&3)<<2)|((g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[4]&3));
//			pu8HeartJump[20]=((g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[5]&3)<<6)|((g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[6]&3)<<4)
//						|((g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[7]&3)<<2)|((g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[8]&3));
//            #endif
//			//节点1的位置信息
////			pu8HeartJump[17] = 120;
////			pu8HeartJump[18] = 30;
////			pu8HeartJump[19] = 2020>>8;
////			pu8HeartJump[20] = 2020&0xFF;
////			float Long_pos1=120.50000;
////			float Lati_pos1=31.5;
//			u16   High_pos1=1234;
//
//			float Long_pos2=121.45678;
//			float Lati_pos2=32.4567;
//			u16   High_pos2=1235;
//
//			float Long_pos3=122.45678;
//			float Lati_pos3=33.4567;
//			u16   High_pos3=1236;
//
//			float Long_pos4=123.45678;
//			float Lati_pos4=34.4567;
//			u16   High_pos4=1237;
//
//			float Long_pos5=124.45678;
//			float Lati_pos5=35.4567;
//			u16   High_pos5=1238;
//
//			float Long_pos6=125.45678;
//			float Lati_pos6=36.4567;
//			u16   High_pos6=1239;
////			memcpy(&pu8HeartJump[17],(u8 *)&Long_pos1,4);
////			memcpy(&pu8HeartJump[21],(u8 *)&Lati_pos1,4);
//			memcpy(&pu8HeartJump[25],(u8 *)&High_pos1,2);
//
//			memcpy(&pu8HeartJump[27],(u8 *)&Long_pos2,4);
//			memcpy(&pu8HeartJump[31],(u8 *)&Lati_pos2,4);
//			memcpy(&pu8HeartJump[35],(u8 *)&High_pos2,2);
//
//			memcpy(&pu8HeartJump[37],(u8 *)&Long_pos3,4);
//			memcpy(&pu8HeartJump[41],(u8 *)&Lati_pos3,4);
//			memcpy(&pu8HeartJump[45],(u8 *)&High_pos3,2);
//
//			memcpy(&pu8HeartJump[47],(u8 *)&Long_pos4,4);
//			memcpy(&pu8HeartJump[51],(u8 *)&Lati_pos4,4);
//			memcpy(&pu8HeartJump[55],(u8 *)&High_pos4,2);
//
//			memcpy(&pu8HeartJump[57],(u8 *)&Long_pos5,4);
//			memcpy(&pu8HeartJump[61],(u8 *)&Lati_pos5,4);
//			memcpy(&pu8HeartJump[65],(u8 *)&High_pos5,2);
//
//			memcpy(&pu8HeartJump[67],(u8 *)&Long_pos6,4);
//			memcpy(&pu8HeartJump[71],(u8 *)&Lati_pos6,4);
//			memcpy(&pu8HeartJump[75],(u8 *)&High_pos6,2);
////			pu8HeartJump[21] = 31;
////			pu8HeartJump[22] = 40;
////			pu8HeartJump[23] = 1525>>8;
////			pu8HeartJump[24] = 1525&0xFF;
////			pu8HeartJump[25] = 1234>>8;
////			pu8HeartJump[26] = 1234&0xFF;
////			//节点2的位置信息
////			pu8HeartJump[27] = 121;
////			pu8HeartJump[28] = 31;
////			pu8HeartJump[29] = 2021>>8;
////			pu8HeartJump[30] = 2021&0xFF;
////			pu8HeartJump[31] = 32;
////			pu8HeartJump[32] = 41;
////			pu8HeartJump[33] = 1526>>8;
////			pu8HeartJump[34] = 1526&0xFF;
////			pu8HeartJump[35] = 1235>>8;
////			pu8HeartJump[36] = 1235&0xFF;
////			//节点3的位置信息
////			pu8HeartJump[37] = 122;
////			pu8HeartJump[38] = 32;
////			pu8HeartJump[39] = 2022>>8;
////			pu8HeartJump[40] = 2022&0xFF;
////			pu8HeartJump[41] = 33;
////			pu8HeartJump[42] = 42;
////			pu8HeartJump[43] = 1527>>8;
////			pu8HeartJump[44] = 1527&0xFF;
////			pu8HeartJump[45] = 1236>>8;
////			pu8HeartJump[46] = 1236&0xFF;
////			//节点4的位置信息
////			pu8HeartJump[47] = 123;
////			pu8HeartJump[48] = 33;
////			pu8HeartJump[49] = 2023>>8;
////			pu8HeartJump[50] = 2023&0xFF;
////			pu8HeartJump[51] = 34;
////			pu8HeartJump[52] = 43;
////			pu8HeartJump[53] = 1528>>8;
////			pu8HeartJump[54] = 1528&0xFF;
////			pu8HeartJump[55] = 1237>>8;
////			pu8HeartJump[56] = 1237&0xFF;
////			//节点5的位置信息
////			pu8HeartJump[57] = 124;
////			pu8HeartJump[58] = 34;
////			pu8HeartJump[59] = 2024>>8;
////			pu8HeartJump[60] = 2024&0xFF;
////			pu8HeartJump[61] = 35;
////			pu8HeartJump[62] = 44;
////			pu8HeartJump[63] = 1529>>8;
////			pu8HeartJump[64] = 1529&0xFF;
////			pu8HeartJump[65] = 1238>>8;
////			pu8HeartJump[66] = 1238&0xFF;
////			//节点6的位置信息
////			pu8HeartJump[67] = 125;
////			pu8HeartJump[68] = 35;
////			pu8HeartJump[69] = 2025>>8;
////			pu8HeartJump[70] = 2025&0xFF;
////			pu8HeartJump[71] = 36;
////			pu8HeartJump[72] = 45;
////			pu8HeartJump[73] = 1530>>8;
////			pu8HeartJump[74] = 1530&0xFF;
////			pu8HeartJump[75] = 1239>>8;
////			pu8HeartJump[76] = 1239&0xFF;
//
//			pu8HeartJump[77]=g_u8MyNodeId;
//			checksum = crc_ccitt(pu8HeartJump,78);
//			//Heart_jump_Frame.crc = SP_Htons(checksum);
//
//			pu8HeartJump[78] = (checksum >> 8) & 0xFF;
//			pu8HeartJump[79] = checksum & 0xFF;
//
//
//			memcpy(ap_frame_buf,pu8HeartJump,80);
//			u32CmdLen = 80;
//
//
//
//			break;
//
//		    /*自组网消息类型*/
//			/*北斗位置信息定时上报*/
//			case 0x60:
//				pu8LocationInfo = &Location_Info_Frame;
//				pu8LocationInfo[0] = 0x60;
//				pu8LocationInfo[1] = 0x00;
//				pu8LocationInfo[2] = 0x3c;
//				//节点1的位置信息
//				pu8LocationInfo[3] = 120;
//				pu8LocationInfo[4] = 30;
//				pu8LocationInfo[5] = 2020>>8;
//				pu8LocationInfo[6] = 2020&0xFF;
//				pu8LocationInfo[7] = 31;
//				pu8LocationInfo[8] = 40;
//				pu8LocationInfo[9] = 1525>>8;
//				pu8LocationInfo[10] = 1525&0xFF;
//				pu8LocationInfo[11] = 1234>>8;
//				pu8LocationInfo[12] = 1234&0xFF;
//				//节点2的位置信息
//				pu8LocationInfo[13] = 121;
//				pu8LocationInfo[14] = 31;
//				pu8LocationInfo[15] = 2021>>8;
//				pu8LocationInfo[16] = 2021&0xFF;
//				pu8LocationInfo[17] = 32;
//				pu8LocationInfo[18] = 41;
//				pu8LocationInfo[19] = 1526>>8;
//				pu8LocationInfo[20] = 1526&0xFF;
//				pu8LocationInfo[21] = 1235>>8;
//				pu8LocationInfo[22] = 1235&0xFF;
//				//节点3的位置信息
//				pu8LocationInfo[23] = 122;
//				pu8LocationInfo[24] = 32;
//				pu8LocationInfo[25] = 2022>>8;
//				pu8LocationInfo[26] = 2022&0xFF;
//				pu8LocationInfo[27] = 33;
//				pu8LocationInfo[28] = 42;
//				pu8LocationInfo[29] = 1527>>8;
//				pu8LocationInfo[30] = 1527&0xFF;
//				pu8LocationInfo[31] = 1236>>8;
//				pu8LocationInfo[32] = 1236&0xFF;
//				//节点4的位置信息
//				pu8LocationInfo[33] = 123;
//				pu8LocationInfo[34] = 33;
//				pu8LocationInfo[35] = 2023>>8;
//				pu8LocationInfo[36] = 2023&0xFF;
//				pu8LocationInfo[37] = 34;
//				pu8LocationInfo[38] = 43;
//				pu8LocationInfo[39] = 1528>>8;
//				pu8LocationInfo[40] = 1528&0xFF;
//				pu8LocationInfo[41] = 1237>>8;
//				pu8LocationInfo[42] = 1237&0xFF;
//				//节点5的位置信息
//				pu8LocationInfo[43] = 124;
//				pu8LocationInfo[44] = 34;
//				pu8LocationInfo[45] = 2024>>8;
//				pu8LocationInfo[46] = 2024&0xFF;
//				pu8LocationInfo[47] = 35;
//				pu8LocationInfo[48] = 44;
//				pu8LocationInfo[49] = 1529>>8;
//				pu8LocationInfo[50] = 1529&0xFF;
//				pu8LocationInfo[51] = 1238>>8;
//				pu8LocationInfo[52] = 1238&0xFF;
//				//节点6的位置信息
//				pu8LocationInfo[53] = 125;
//				pu8LocationInfo[54] = 35;
//				pu8LocationInfo[55] = 2025>>8;
//				pu8LocationInfo[56] = 2025&0xFF;
//				pu8LocationInfo[57] = 36;
//				pu8LocationInfo[58] = 45;
//				pu8LocationInfo[59] = 1530>>8;
//				pu8LocationInfo[60] = 1530&0xFF;
//				pu8LocationInfo[61] = 1239>>8;
//				pu8LocationInfo[62] = 1239&0xFF;
//
//				checksum = crc_ccitt(pu8LocationInfo,63);
//				pu8LocationInfo[63] = (checksum >> 8) & 0xFF;
//				pu8LocationInfo[64] = checksum & 0xFF;
//				memcpy(ap_frame_buf,pu8LocationInfo,65);
//				u32CmdLen = 65;
//
//				break;
//			/*发送本节点定位信息广播应答帧*/
//			case 0x61:
//				command[0] = 0x61;
//				command[1] = 0x00;
//				command[2] = 0x01;
//				command[3] = 1;
//
//				checksum = crc_ccitt(&command[0],4);
//				command[4] = (checksum >> 8) & 0xFF;
//				command[5] = checksum & 0xFF;
//				command[6] = 0x00;
//				command[7] = 0x00;
//				memcpy(ap_frame_buf,&command,8);
//				u32CmdLen = 6;
//
//				break;
//			/*网络拓扑方式配置应答帧*/
//			case 0x62:
//				command[0] = 0x62;
//				command[1] = 0x00;
//				command[2] = 0x02;
//				command[3] = g_u8ZzwMode;
//				command[4] = g_u8ZzwRelayNodeID;
//
//				checksum = crc_ccitt(&command[0],5);
//				command[5] = (checksum >> 8) & 0xFF;
//				command[6] = checksum & 0xFF;
//				command[7] = 0x00;
//				memcpy(ap_frame_buf,&command,8);
//				u32CmdLen = 7;
//
//				break;
//			/*工作带宽配置应答帧*/
//			case 0x63:
//				command[0] = 0x63;
//				command[1] = 0x00;
//				command[2] = 0x01;
//				command[3] = g_u8ZzwWorkBand;
//
//				checksum = crc_ccitt(&command[0],4);
//				command[4] = (checksum >> 8) & 0xFF;
//				command[5] = checksum & 0xFF;
//				command[6] = 0x00;
//				command[7] = 0x00;
//				memcpy(ap_frame_buf,&command,8);
//				u32CmdLen = 6;
//				break;
//			/*工作频段配置应答帧*/
//			case 0x64:
//				command[0] = 0x64;
//				command[1] = 0x00;
//				command[2] = 0x01;
//				command[3] = g_u8ZzwWorkFreqBand;
//
//				checksum = crc_ccitt(&command[0],4);
//				command[4] = (checksum >> 8) & 0xFF;
//				command[5] = checksum & 0xFF;
//				command[6] = 0x00;
//				command[7] = 0x00;
//				memcpy(ap_frame_buf,&command,8);
//				u32CmdLen = 6;
//				break;
//			/*发送功率配置应答帧*/
//			case 0x65:
//				command[0] = 0x65;
//				command[1] = 0x00;
//				command[2] = 0x01;
//				command[3] = g_u8ZzwTxPower;
//
//				checksum = crc_ccitt(&command[0],4);
//				command[4] = (checksum >> 8) & 0xFF;
//				command[5] = checksum & 0xFF;
//				command[6] = 0x00;
//				command[7] = 0x00;
//				memcpy(ap_frame_buf,&command,8);
//				u32CmdLen = 6;
//				break;
//			/*节点ID配置应答帧*/
//			case 0x66:
//				command[0] = 0x66;
//				command[1] = 0x00;
//				command[2] = 0x01;
//				command[3] = g_u8ZzwSelfNodeID;
//
//				checksum = crc_ccitt(&command[0],4);
//				command[4] = (checksum >> 8) & 0xFF;
//				command[5] = checksum & 0xFF;
//				command[6] = 0x00;
//				command[7] = 0x00;
//				memcpy(ap_frame_buf,&command,8);
//				u32CmdLen = 6;
//				break;
//			/*工作带宽查询应答帧*/
//			case 0x67:
//				command[0] = 0x67;
//				command[1] = 0x00;
//				command[2] = 0x01;
//				command[3] = g_u8ZzwWorkBand;
//
//				checksum = crc_ccitt(&command[0],4);
//				command[4] = (checksum >> 8) & 0xFF;
//				command[5] = checksum & 0xFF;
//				command[6] = 0x00;
//				command[7] = 0x00;
//				memcpy(ap_frame_buf,&command,8);
//				u32CmdLen = 6;
//				break;
//			/*工作频段查询应答帧*/
//			case 0x68:
//				command[0] = 0x68;
//				command[1] = 0x00;
//				command[2] = 0x01;
//				command[3] = g_u8ZzwWorkFreqBand;
//
//				checksum = crc_ccitt(&command[0],4);
//				command[4] = (checksum >> 8) & 0xFF;
//				command[5] = checksum & 0xFF;
//				command[6] = 0x00;
//				command[7] = 0x00;
//				memcpy(ap_frame_buf,&command,8);
//				u32CmdLen = 6;
//				break;
//			/*网络状态上报帧*/
//			case 0x69:
//				command[0] = 0x69;
//				command[1] = 0x00;
//				command[2] = 0x01;
//				command[3] = g_u8ZzwNetStatus;
//
//				checksum = crc_ccitt(&command[0],4);
//				command[4] = (checksum >> 8) & 0xFF;
//				command[5] = checksum & 0xFF;
//				command[6] = 0x00;
//				command[7] = 0x00;
//				memcpy(ap_frame_buf,&command,8);
//				u32CmdLen = 6;
//				break;
//			/*频谱监测帧*/
//			case 0x70:
//				pu8FreqSpecMonitorInfo = (u8 *)&FreqSpec_Monitor_Info_Frame;
//				pu8FreqSpecMonitorInfo[0] = 0x70;
//				pu8FreqSpecMonitorInfo[1] = 0x00;
//				pu8FreqSpecMonitorInfo[2] = 0x28;
//				pu8FreqSpecMonitorInfo[3] = 500 >>8;
//				pu8FreqSpecMonitorInfo[4] = 500 &0xFF;
//				pu8FreqSpecMonitorInfo[5] = ((u16)(-60)) >>8;
//				pu8FreqSpecMonitorInfo[6] = ((u16)(-60)) &0xFF;
//
//				pu8FreqSpecMonitorInfo[7] = 600 >>8;
//				pu8FreqSpecMonitorInfo[8] = 600 &0xFF;
//				pu8FreqSpecMonitorInfo[9] = ((u16)(-70)) >>8;
//				pu8FreqSpecMonitorInfo[10] = ((u16)(-70)) &0xFF;
//
//				pu8FreqSpecMonitorInfo[11] = 700 >>8;
//				pu8FreqSpecMonitorInfo[12] = 700 &0xFF;
//				pu8FreqSpecMonitorInfo[13] = ((u16)(-80)) >>8;
//				pu8FreqSpecMonitorInfo[14] = ((u16)(-80)) &0xFF;
//
//				pu8FreqSpecMonitorInfo[15] = 750 >>8;
//				pu8FreqSpecMonitorInfo[16] = 750 &0xFF;
//				pu8FreqSpecMonitorInfo[17] = ((u16)(-85)) >>8;
//				pu8FreqSpecMonitorInfo[18] = ((u16)(-85)) &0xFF;
//
//				pu8FreqSpecMonitorInfo[19] = 800 >>8;
//				pu8FreqSpecMonitorInfo[20] = 800 &0xFF;
//				pu8FreqSpecMonitorInfo[21] = ((u16)(-90)) >>8;
//				pu8FreqSpecMonitorInfo[22] = ((u16)(-90)) &0xFF;
//
//				pu8FreqSpecMonitorInfo[23] = 850 >>8;
//				pu8FreqSpecMonitorInfo[24] = 850 &0xFF;
//				pu8FreqSpecMonitorInfo[25] = ((u16)(-50)) >>8;
//				pu8FreqSpecMonitorInfo[26] = ((u16)(-50)) &0xFF;
//
//				pu8FreqSpecMonitorInfo[27] = 900 >>8;
//				pu8FreqSpecMonitorInfo[28] = 900 &0xFF;
//				pu8FreqSpecMonitorInfo[29] = ((u16)(-65)) >>8;
//				pu8FreqSpecMonitorInfo[30] = ((u16)(-65)) &0xFF;
//
//				pu8FreqSpecMonitorInfo[31] = 930 >>8;
//				pu8FreqSpecMonitorInfo[32] = 930 &0xFF;
//				pu8FreqSpecMonitorInfo[33] = ((u16)(-55)) >>8;
//				pu8FreqSpecMonitorInfo[34] = ((u16)(-55)) &0xFF;
//
//				pu8FreqSpecMonitorInfo[35] = 1000 >>8;
//				pu8FreqSpecMonitorInfo[36] = 1000 &0xFF;
//				pu8FreqSpecMonitorInfo[37] = ((u16)(-77)) >>8;
//				pu8FreqSpecMonitorInfo[38] = ((u16)(-77)) &0xFF;
//
//				pu8FreqSpecMonitorInfo[39] = 1050 >>8;
//				pu8FreqSpecMonitorInfo[40] = 1050 &0xFF;
//				pu8FreqSpecMonitorInfo[41] = ((u16)(-81)) >>8;
//				pu8FreqSpecMonitorInfo[42] = ((u16)(-81)) &0xFF;
//
//				checksum = crc_ccitt(pu8FreqSpecMonitorInfo,43);
//				pu8FreqSpecMonitorInfo[43] = (checksum >> 8) & 0xFF;
//				pu8FreqSpecMonitorInfo[44] = checksum & 0xFF;
//
//				memcpy(ap_frame_buf,pu8FreqSpecMonitorInfo,45);
//				u32CmdLen = 45;
//				break;
//			/*1.1.12.	自适应选频配置帧*/
//			case 0x71:
//				command[0] = 0x71;
//				command[1] = 0x00;
//				command[2] = 0x02;
//				command[3] = g_u16ZzwSelectFreq>>8;
//				command[4] = g_u16ZzwSelectFreq&0xFF;
//
//				checksum = crc_ccitt(&command[0],5);
//				command[5] = (checksum >> 8) & 0xFF;
//				command[6] = checksum & 0xFF;
//				command[7] = 0x00;
//				memcpy(ap_frame_buf,&command,8);
//				u32CmdLen = 7;
//				break;
//
//	}
//	ap_cmd_type = 0x00;
//
//	if (0 == u32CmdLen)
//	{
//		//sysOutLong(XPAR_AXI_BRAM_CTRL_0_S_AXI_BASEADDR+8, 0);
//	}
//	else
//	{
//	    //u32CmdLen = ((u32CmdLen&0x3)==0)?(u32CmdLen>>2):((u32CmdLen>>2)+1);
//		//u32DataFlagAndLen = (u32)1|(((u32CmdLen-1)<<2)<<16);
//		//sysOutLong(XPAR_AXI_BRAM_CTRL_0_S_AXI_BASEADDR+8, u32DataFlagAndLen);
//	    u32CmdLen = ((u32CmdLen&0x3)==0)?(u32CmdLen>>2):((u32CmdLen>>2)+1);
//		u32CmdLen = u32CmdLen<<2;
//		u32DataFlagAndLen = (u32)1|(((u32CmdLen-1)<<2)<<16);
//		s32ret = sendto(s32UdpSocket,(u8 *)ap_frame_buf,u32CmdLen,0,(struct sockaddr *)&addr_ap,sizeof(struct sockaddr));
//        if (s32ret < 0)
//        {
//            //AOM_DebugInfo("send to s32UdpSocket err\n");
//		}
//        //AOM_DebugInfo("send to ap:cmdtype=0x%x\n",ap_cmd_type);
//	}


//	//发送天线状态信息给ap
//	memcpy(ap_frame_buf,&wire_state,sizeof(Wire_State_Infor));

}

void SendToZzwBroadcastLocationInfo()
{
    return;
}

void SendToZzwSelectFreq()
{
	return;
}


#include "stdio.h"
#include "string.h"
#include "stdlib.h"
//#include "sysLib.h"
#include "time.h"
//#include "taskLib.h"
//#include "semLib.h"
//#include "msgQLib.h"
//#include "vxWorks.h"
#include "main.h"
//#include "intLib.h"
//#include "wdLib.h"
#include "commen.h"
//#include "tickLib.h"
#include "stdint.h"
#include "wnc_route.h"
#include "mac_com.h"
#include "CRC.h"
#include "base_com.h"
#include "ap_getcmd.h"
//#include "wire_order_creat.h"
#include "hm_uplink.h"
#include "hm_downlink.h"
#include <stdio.h>


extern Queue queue[8];

extern UDP_Packet* head;  // 链表头节点指针

extern node_time_para new_time;


extern u8 frame_flag;
extern u32 cascade;

extern u32 speed_level;
extern u32 SR_flag;
extern u32 code_blocks;
extern u8 frame_flag;



extern node_state_para my_state_para;
extern ZZW_SYSTEM_CONFIG_TYPE system_para;
extern u8 tem_complete;
extern u8 temflag;
extern Wire_State_Infor_Local wire1_information;
extern Wire_Time_Infor_All wire1_time;
extern u8 ap_cmd_type;

Data_Frame_Header data_Header;
u8 rec_beam_num = 1;
u32 slot_flag;
extern Wire_State_Infor wire_state;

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

Location_Info Location_Info_Frame;
FreqSpec_Monitor_Info FreqSpec_Monitor_Info_Frame;

void hm_uplink()
{
	u8 frame_len = 0;
	switch (frame_flag)
	{

	case 3:

//		数据帧接收时隙，

		break;

	case 5:
//		数据帧组帧
		frame_len = data_frame();

		break;
	case 6:
//      扫描帧组帧
		frame_len = sf_control();

		break;
	case 7:

//		扫描帧接收时隙，计算接收波束


		break;
	case 99:

//		printf("don't do nothing\n");


    default:
    break;
	}

}

u32 sf_control()
{
	//入网扫描帧
	Control_Frame_Header control_Header = {0};
	u32 checksum;
	u16 frame_maxlen = 0;
	u16 next_hop_node = 0;
	u32 destAddr=0;
	u8 *pu8data = NULL;
	static u16 cnt = 0;
	pu8data = (u8 *)&control_Header;


	frame_maxlen = sizeof(control_Header);
	control_Header.proto_type = my_state_para.system_type;//01
	control_Header.frame_type = 0b1001;//09
	control_Header.frame_len = SP_Htons(frame_maxlen);//mac帧长度,0086
	pu8data[4] = ((my_node_id&0x0F)<<4)|((u8)next_hop_node&0x0F);//40
	pu8data[5] = (((u8)destAddr&0x0F)<<4)|(my_node_id&0x0F);//04
	control_Header.frame_seq_num = SP_Htons(cnt);//0001
	control_Header.tx_beam_index = tx_beam_module();
			//Mac_ReturnWaveBeamNo(my_node_id,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);
	        //rec_beam_num = control_Header.tx_beam_index;
	control_Header.rx_beam_index = rx_beam_module();
	control_Header.u8NodeNetState = 0x22;
	control_Header.reserver = 0x11;

			//control_Header.micro_slot = SP_Htonl(my_time_para.microslot_number);
	control_Header.time_slot = SP_Htonl(new_time.slot_number);
	control_Header.compl_slot = SP_Htonl(new_time.complex_number);
	control_Header.super_slot = SP_Htonl(new_time.superframe_number);


	checksum = PY_CRC_32_M(&control_Header,56);

	control_Header.crc = checksum;
	memcpy(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR + 0x10B0,&control_Header,60);
	cnt = cnt + 1;

	return frame_maxlen;

}

u32 data_frame()
{
	//数据帧
	u8 frame_maxlen = 0;
	int packet_num = 0;
	static u16 cnt = 0;
	u8 *pdata = NULL;
	u8 *pu8PduBuff = NULL;
	u16 u16NextId = 0;
	u16 u16SourceId = 0;
	u16 u16DestId = 0;
	u16 u16Datalen = 0;
	u8  u8NewSduOrLeftSduFlag = 0;
	u32 u32BufLen = 0;
	u8 *pu8print = NULL;
	u8 *pu8TempData = NULL;
	u8 hop_num = 0;
	u8 u8RelayFlag = 0;
	Data_Frame_Header Data_Frame_Header = {0};
	u8 *pu8data = NULL;
	pu8data = (u8 *)&Data_Frame_Header;

	frame_maxlen = sizeof(Data_Frame_Header);
	Data_Frame_Header.proto_type = my_state_para.system_type;
	Data_Frame_Header.frame_type = 0b1101;
	Data_Frame_Header.frame_header_len = SP_Htons(frame_maxlen);//mac帧长度

	pu8data[4] = ((my_node_id&0x0F)<<4)|((u8)u16NextId&0x0F);
	pu8data[5] = (((u8)u16DestId&0x0F)<<4)|(my_node_id&0x0F);
	//Data_Frame_Header.tx_beam_index = Mac_ReturnWaveBeamNo(u16NextId,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);
	//rec_beam_num = Mac_ReturnWaveBeamNo(u16NextId,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);

	Data_Frame_Header.frame_seq_num = SP_Htons(cnt);
	Data_Frame_Header.u8FrameBlockNum = cascade;
	Data_Frame_Header.u8Speedlevel = speed_level;
	Data_Frame_Header.u16HeadPara = SP_Htons(u16Datalen);
//	Data_Frame_Header.time_slot = SP_Htonl(new_time.slot_number);
//	Data_Frame_Header.compl_slot = SP_Htonl(new_time.complex_number);
//	Data_Frame_Header.super_slot = SP_Htonl(new_time.superframe_number);

	memcpy(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR + 0x10B0,&Data_Frame_Header,sizeof(Data_Frame_Header));

	cnt = cnt + 1;

	return frame_maxlen;
}

void hm_send_control_para()
{
	Para_control control_para = {0};
//	u8 frame_flag = flag;
//	if(recv_frame_flag == 1)
//	{
//		recv_frame_flag = 0;
//	}
//	else
//	{
//		SR =3;
//	}
	//
	//1.模式参数
	control_para.model_para = 0x12345678;
			//my_state_para.system_type;
	//2.跳频控制参数
	control_para.dbf_para = dbf_ctrl_module();
	//3.天线参数
	if (control_para.beam_number == 50)
	{
		control_para.beam_number = 0;
	}
	else
	{
		control_para.beam_number += 1;
	}
	//4。时隙补偿
	control_para.slot_tod = 2;
	//5.远程升级
	control_para.remote_upgrade = 3;
	//6.开关机
	control_para.on_off = 1;
	//7.收发标志位
	control_para.SR_flag = SR_flag;
	//8.级联位数
	control_para.cascade = cascade;
	//9.速率档
	control_para.speed_level = speed_level;
	if(control_para.speed_level == 4)
	{
		int node;
		node = 4;
	}
	//10.编码块
	control_para.code_blocks = code_blocks;
	//11.帧标志
	control_para.frame_flag = frame_flag;

	memcpy(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR + 0x1084,&control_para,sizeof(control_para));

}

u32 tx_beam_module()
{
	return 1;
}

u32 rx_beam_module()
{
	return 1;
}

u32 dbf_ctrl_module()
{
	return 1;
}



/*
//发送
u32 hm_uplink(u8 speed_LEVEL, u8 frame_flag)
{
//	printf("hm_uplink:send MAC FRAME\n");
	u8 speed_level = speed_LEVEL;
	u8 frame_FLAG = frame_flag;

	u16 frame_maxlength;
	u16 control_frame_maxlength = 892;
	u32 frame_len = 0;
	u32 u32senddatalen = 0;
	u32 u32DataFlagAndLen = 0;
//	u8 au8PrintData[200] = {'\0'};
//	u16 u16offsetlen = 0;
//
//	u8 *pdata = NULL;
//	u8 *pu8PduBuff = NULL;
//	u16 u16NextId = 0;
//	u16 u16SourceId = 0;
//	u16 u16DestId = 0;
//	u16 u16Datalen = 0;
//	u8  u8NewSduOrLeftSduFlag = 0;


	//设定速率档
	speed_level = system_para.mUserRate ;
	//设定速率档
	if(speed_level == 1)
	{
		frame_maxlength = FRAME_SIZE_1;
	}
	else if (speed_level == 2)
	{
		frame_maxlength = FRAME_SIZE_2;
	}
	else if (speed_level == 3)
	{
		frame_maxlength = FRAME_SIZE_3;
	}
	else if (speed_level == 0)
	{
		frame_maxlength = FRAME_SIZE_1;
	}
	else
	{
		frame_maxlength = 255;
	}

    if(2 == log_f)
    {
        if(1 == p2p_role)
        {
            frame_FLAG = 5;
        }
		else
		{
            frame_FLAG = 3;
		}
	}
	if(my_state_para.system_type == 1)
	{
		//定向组网模式
		switch (frame_FLAG)
		{
		case 0:
//			printf("rec 0\n");
			slot_flag = 3;
			frame_type = control_frame;

			if(log_f == 1)
			{
				rec_beam_num = Mac_ReturnWaveBeamNo(my_time_para.corres_node,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);
			}
			else
			{
				rec_beam_num = 11;
			}

			break;
		case 1:
			//跟踪反馈帧组帧
//			printf("send 1\n");
			frame_len = tracking_back_frame(frame_maxlength);
			slot_flag = 5;
			frame_type = control_frame;
			u32senddatalen = 223;
			if(log_f == 2)
			{
				rec_beam_num = 11;
			}

			break;
		case 2:
//			printf("rec 2\n");
//			跟踪帧接收时隙
			slot_flag = 3;
			frame_type = control_frame;
			rec_beam_num = Mac_ReturnWaveBeamNo(my_time_para.corres_node,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);
			if(log_f == 2)
			{
				rec_beam_num = 11;
			}

			break;
		case 3:
//			printf("rec3\n");
//			数据帧接收时隙，
			slot_flag = 3;
			frame_type = speed_level;

			rec_beam_num = Mac_ReturnWaveBeamNo(g_u8p2pDstId,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);
			if(log_f == 2)
			{
				rec_beam_num = g_u8RxWaveBeam;
			}

			break;
		case 4:
			//跟踪帧组帧
//			printf("send4\n");
			frame_len = tracking_frame(frame_maxlength);
			slot_flag = 5;
			frame_type = control_frame;
			u32senddatalen = 223;
			if(log_f == 2)
			{
				rec_beam_num = 11;
			}

			break;
		case 5:
			//数据帧组帧
//			printf("send5\n");
			frame_len = data_frame(frame_maxlength);
			slot_flag = 5;
			frame_type = speed_level;
			u32senddatalen = 3;
			if(log_f == 2)
			{
				rec_beam_num = g_u8TxWaveBeam;
			}

			break;
		case 6:
			//扫描帧
			frame_len = sf_control(frame_flag,frame_maxlength);
			slot_flag = 5;
			frame_type = control_frame;
			u32senddatalen = 223;
			if(log_f == 2)
			{
				rec_beam_num = 11;
			}

			break;
		case 7:
//			printf("rec 7\n");
//			扫描帧接收时隙，计算接收波束
			slot_flag = 3;
			frame_type = control_frame;
			rec_beam_num = Mac_ReturnWaveBeamNo(my_node_id,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);
			if(log_f == 2)
			{
				rec_beam_num = 11;
			}

			break;
		case 8:
			//扫描反馈帧组帧
//			printf("send8\n");
			frame_len = sf_back_control(frame_maxlength);
			slot_flag = 5;
			frame_type = control_frame;
			u32senddatalen = 223;
			if(log_f == 2)
			{
				rec_beam_num = 11;
			}

			break;
		case 9:
//			printf("rec 9\n");
//			扫描反馈帧接收时隙，计算接受波束
			slot_flag = 3;
			frame_type = control_frame;
			rec_beam_num = Mac_ReturnWaveBeamNo(my_node_id,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);
			if(log_f == 2)
			{
				rec_beam_num = 11;
			}

			break;
		case 99:
//			frame_type = control_frame;
//			slot_flag = 3;
//			printf("don't do nothing\n");
			frame_type = speed_level;
			slot_flag = 99;
			rec_beam_num = 99;
        default:
        break;
		}	
		
	}
	else
	{
		
	}
//	else
//	{
//		//点对点
//		switch (frame_FLAG)
//			{
//			case 6:
//				//扫描帧
//				frame_len = sf_control(frame_flag,control_frame_maxlength);
//				if(log_f == 2)
//				{
//					rec_beam_num = 11;
//				}
//
////				rec_beam_num = 11;
//
//				slot_flag = 5;
//				frame_type = control_frame;
//				u32senddatalen = 223;
//				break;
//			case 9:
//
//	//			扫描反馈帧接收时隙，计算接受波束
//				slot_flag = 3;
//				frame_type = control_frame;
//				rec_beam_num = Mac_ReturnWaveBeamNo(my_node_id,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);
//				if(log_f == 2)
//				{
//					rec_beam_num = 11;
//				}
////				rec_beam_num = 61;
//				break;
//			case 7:
//
//	//			扫描帧接收时隙，计算接收波束
//				slot_flag = 3;
//				frame_type = control_frame;
//				rec_beam_num = Mac_ReturnWaveBeamNo(my_node_id,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);
//				if(log_f == 2)
//				{
//					rec_beam_num = 11;
//				}
////				rec_beam_num = 61;
//				break;
//			case 8:
//				//扫描反馈帧组帧
//
//				frame_len = sf_back_control(control_frame_maxlength);
//				if(log_f == 2)
//				{
//					rec_beam_num = 11;
//				}
////				rec_beam_num = 11;
//				slot_flag = 5;
//				frame_type = control_frame;
//				u32senddatalen = 223;
//				break;
//
//
//			case 3:
////				printf("rec data frame\n");
//				slot_flag = 3;
//				frame_type = speed_level;
//
//				rec_beam_num = Mac_ReturnWaveBeamNo(g_u8p2pDstId,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);
//				if(log_f == 2)
//				{
//					rec_beam_num = g_u8RxWaveBeam;
//				}
////				rec_beam_num = 10;
//				break;
//			case 5:
//				//数据帧组帧
////				printf("send data frame\n");
//				frame_len = data_frame(frame_maxlength);
//				slot_flag = 5;
//				frame_type = speed_level;
//				rec_beam_num = Mac_ReturnWaveBeamNo(g_u8p2pDstId,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);
//				u32senddatalen = 3;
//				if(log_f == 2)
//				{
//					rec_beam_num = g_u8TxWaveBeam;
//				}
////				rec_beam_num = 11;
//				break;
//			case 10:
//				//未入网的数传超帧
//				slot_flag = 99;
//				rec_beam_num = 99;
//				frame_type = speedlv;
//				break;
//			case 99:
//				//数传时刻的8个微时隙的7个微时隙
//				frame_type = speed_level;
//				slot_flag = 99;
//				rec_beam_num = 99;
//	        default:
//	        break;
//			}
//
//	}
	if (1 == g_u8SilentMode)
	{
        u32senddatalen = 0;
		slot_flag = 3;
	}
	if (0 == u32senddatalen)
	{
	    u32DataFlagAndLen = (u32)0;
	    Xil_Out32(XPAR_AXI_BRAM_CTRL_0_S_AXI_BASEADDR+4, u32DataFlagAndLen);
	}
	else
	{
	    u32DataFlagAndLen = (u32)1|(((u32senddatalen-1)<<2)<<16);
		//u32DataFlagAndLen = (u32)0|(((u32senddatalen-1)<<2)<<16);
	    Xil_Out32(XPAR_AXI_BRAM_CTRL_0_S_AXI_BASEADDR+4, u32DataFlagAndLen);

	}
	
//	if(slot_flag == 5)
//	{
//		beam_number = control_Header.tx_beam_index;
//	}
//	else
//	{
//		beam_number = control_Header.rx_beam_index;
//	}

//	if (beam_number == 50)
//	{
//		beam_number = 0;
//	}
//	else
//	{
//		beam_number += 1;
//	}
//	CCreate(system_para.wire_dire_flag,system_para.node_role,beam_number,slot_flag);//产生波束编号beam_num和收发标志位。

//	if(frame_len > 0)
//	{
//		AOM_DebugInfo("frame_len: %d\n",frame_len);
//		for (u8 i = 0; i < 30; i++)
//		{
//		    if (frame_FLAG == 5)
//		    {
//		        // 将data_frame_buf数组中的数据以"%02x "格式化的形式存储到au8PrintData数组中
//		        sprintf(au8PrintData + u16offsetlen, "%02x ", data_frame_buf[i]);
//		    }
//		    else
//		    {
//		        // 将cl_frame_buf数组中的数据以"%02x "格式化的形式存储到au8PrintData数组中
//		        sprintf(au8PrintData + u16offsetlen, "%02x ", cl_frame_buf[i]);
//		    }
//		    // 更新存储位置偏移量
//		    u16offsetlen += 3;
//		}
//		// 通过AOM_DebugInfo函数打印au8PrintData数组，格式为"%s\n"
//		AOM_DebugInfo("%s\n", au8PrintData);
//
//		if(frame_FLAG == 5)
//		{
//			/*填写发给对端节点的数据和相关参数*/
//			SP_GetSfnTsn(&g_struMacPlData.struMsgHeader.u16SuperFrameNum, &g_struMacPlData.struMsgHeader.u16FrameNum,&g_struMacPlData.struMsgHeader.u16TimeSlotNum, &g_struMacPlData.struMsgHeader.u16MicroSlotNum);
//			g_struMacPlData.u32TbsLength = frame_len;
//			g_struMacPlData.u8SlotState = my_state_para.node_state;
//			g_struMacPlData.u8FrameFlag = frame_flag;
//			g_struMacPlData.struMsgHeader.u16MsgType = O_MACCC_DATA_IND;
//			g_struMacPlData.struMsgHeader.u16MsgLength = sizeof(g_struMacPlData)-sizeof(STRU_MSG_HEADER)-C_PLMAC_MAX_FRAME_LEN+g_struMacPlData.u32TbsLength;
//	        g_struMacPlData.u16SuperSfn = g_struMacPlData.struMsgHeader.u16SuperFrameNum;
//			g_struMacPlData.u16Sfn = g_struMacPlData.struMsgHeader.u16FrameNum;
//			g_struMacPlData.u16Tsn = g_struMacPlData.struMsgHeader.u16TimeSlotNum;
//			g_struMacPlData.u16MicroTsn = g_struMacPlData.struMsgHeader.u16MicroSlotNum;
//			memcpy(g_struMacPlData.au8Data,data_frame_buf,frame_len);
//			/*用socket发给对端节点*/
//			u32 u32len = g_struMacPlData.struMsgHeader.u16MsgLength+sizeof(STRU_MSG_HEADER);
//			sendto(s32Socket,(u8 *)&g_struMacPlData,u32len,0,(struct sockaddr *)&addr1,sizeof(struct sockaddr));
//			AOM_DebugInfo("data frame send to other node\n");
//		}
//		else if((frame_FLAG == 1)||(frame_FLAG == 4)||(frame_FLAG == 6)||(frame_FLAG == 8))
//		{
//			/*填写发给对端节点的数据和相关参数*/
//			SP_GetSfnTsn(&g_struMacPlData.struMsgHeader.u16SuperFrameNum, &g_struMacPlData.struMsgHeader.u16FrameNum,&g_struMacPlData.struMsgHeader.u16TimeSlotNum, &g_struMacPlData.struMsgHeader.u16MicroSlotNum);
//			g_struMacPlData.u32TbsLength = frame_len;
//			g_struMacPlData.u8SlotState = my_state_para.node_state;
//			g_struMacPlData.u8FrameFlag = frame_flag;
//			g_struMacPlData.struMsgHeader.u16MsgType = O_MACCC_DATA_IND;
//			g_struMacPlData.struMsgHeader.u16MsgLength = sizeof(g_struMacPlData)-sizeof(STRU_MSG_HEADER)-C_PLMAC_MAX_FRAME_LEN+g_struMacPlData.u32TbsLength;
//	        g_struMacPlData.u16SuperSfn = g_struMacPlData.struMsgHeader.u16SuperFrameNum;
//			g_struMacPlData.u16Sfn = g_struMacPlData.struMsgHeader.u16FrameNum;
//			g_struMacPlData.u16Tsn = g_struMacPlData.struMsgHeader.u16TimeSlotNum;
//			g_struMacPlData.u16MicroTsn = g_struMacPlData.struMsgHeader.u16MicroSlotNum;
//			memcpy(g_struMacPlData.au8Data,cl_frame_buf,frame_len);
//			/*用socket发给对端节点*/
//			u32 u32len = g_struMacPlData.struMsgHeader.u16MsgLength+sizeof(STRU_MSG_HEADER);
//			sendto(s32Socket,(u8 *)&g_struMacPlData,u32len,0,(struct sockaddr *)&addr1,sizeof(struct sockaddr));
//			AOM_DebugInfo("control frame send to other node\n");
//		}
//		else
//		{
//			AOM_DebugInfo(" frame err\n");
//		}
//
//	}

	/*
//	free(data_frame_buf);//py执行
//	free(cl_frame_buf);//py执行
    return slot_flag;
}

u32 sf_control(u8 frame_flag,u32 frame_maxlength)
{
	//入网扫描帧
	u32 checksum;
	u16 frame_maxlen = frame_maxlength;
	u8 hop_num;
	u16 next_hop_node;
	u8 ret;
	u32 destAddr=0;
	u8 *pu8data = NULL;
	static u16 cnt = 0;
	u8 u8i=0;
	u32 u32Neigher_info = 0;
	/* 提取MAC帧的目的地址和长度信息，并填写帧头信息 */
	/*
	pu8data = (u8 *)&control_Header;
	//int frameLen = MAX_PACKET_SIZE;
	if(my_state_para.system_type == systype_net)
	{
		ret = WNC_GetNextSkipIdAndSkipNum(destAddr,&next_hop_node,&hop_num);
	}
	else if(my_state_para.system_type == systype_direc)
	{
		destAddr=g_u8p2pDstId;
		next_hop_node = g_u8p2pDstId;
	}

	
	control_Header.proto_type = my_state_para.system_type;//01
	control_Header.frame_type = 0b1001;//09
	control_Header.frame_len = 892;//mac帧长度,0086
	pu8data[4] = ((my_node_id&0x0F)<<4)|((u8)next_hop_node&0x0F);//40
	pu8data[5] = (((u8)destAddr&0x0F)<<4)|(my_node_id&0x0F);//04
	control_Header.frame_seq_num = SP_Htons(cnt);//0001
	control_Header.tx_beam_index = Mac_ReturnWaveBeamNo(my_node_id,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);
	rec_beam_num = control_Header.tx_beam_index;
	control_Header.rx_beam_index = 0;
	control_Header.reserver = 0x11;

	control_Header.micro_slot = SP_Htonl(my_time_para.microslot_number);
	control_Header.time_slot = SP_Htonl(my_time_para.slot_number);
	control_Header.compl_slot = SP_Htonl(my_time_para.complex_number);
	control_Header.super_slot = SP_Htonl(my_time_para.superframe_number);

    for(u8i=0;u8i<8;u8i++)
    {
        u32Neigher_info = 0;
		u32Neigher_info = (((u32)g_struMacWaveBeamNeighberTable[u8i+1].u16Sn)<<16)|u32Neigher_info;
		u32Neigher_info = (((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[1])&0x3)<<14)|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[2])&0x3)<<12)
											|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[3])&0x3)<<10)|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[4])&0x3)<<8)
											|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[5])&0x3)<<6)|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[6])&0x3)<<4)
											|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[7])&0x3)<<2)|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[8])&0x3)))
											|(u32Neigher_info);
		control_Header.au32Neigher_Info[u8i] = SP_Htonl(u32Neigher_info);

	}
	
	//checksum = crc_ccitt(&control_Header,888);
	//checksum = crc_ccitt(&control_Header,60);
	checksum = PY_CRC_32_M(&control_Header,60);
	
	control_Header.crc = checksum;
	memcpy(cl_frame_buf,&control_Header,892);
	cnt = cnt + 1;
	return FRAME_BUFFER_SIZE;
	
}

u32 sf_back_control(u32 frame_maxlength)
{
	//入网扫描反馈帧
	u32 checksum;
	u16 frame_maxlen = frame_maxlength;
	//路由变量
	u16 next_hop_node;
	u8  hop_num;
	u8  ret;
	u8 *pu8data = NULL;
	u8 u8i=0;
	u32 u32Neigher_info = 0;	
	/* 提取MAC帧的目的地址和长度信息，并填写帧头信息 */
/*
	pu8data = (u8 *)&control_Header;

	/* 提取MAC帧的目的地址和长度信息，并填写帧头信息 */
/*
u32 destAddr = my_time_para.corres_node;
	ret = WNC_GetNextSkipIdAndSkipNum(destAddr,&next_hop_node,&hop_num);
	
	control_Header.proto_type = my_state_para.system_type;
	control_Header.frame_type = 0b1010;//10
	control_Header.frame_len = 892;//mac帧长度
//	control_Header.last_hop_node = my_node_id;
//	control_Header.next_hop_node = next_hop_node;
//	control_Header.dest_node = destAddr;
//	control_Header.source_node = my_node_id;
	pu8data[4] = ((my_node_id&0x0F)<<4)|((u8)next_hop_node&0x0F);
	pu8data[5] = (((u8)destAddr&0x0F)<<4)|(my_node_id&0x0F);
	control_Header.tx_beam_index = Mac_ReturnWaveBeamNo(my_time_para.corres_node,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);
	rec_beam_num = control_Header.tx_beam_index;
	control_Header.rx_beam_index = g_struMacWaveBeamNeighberTable[destAddr].struMacRxWaveBeamInfo.u8OptimalSrcTxNo;
	control_Header.frame_seq_num = 0;
	control_Header.reserver = 0x12;

	control_Header.micro_slot = SP_Htonl(my_time_para.microslot_number);
	control_Header.time_slot = SP_Htonl(my_time_para.slot_number);
	control_Header.compl_slot = SP_Htonl(my_time_para.complex_number);
	control_Header.super_slot = SP_Htonl(my_time_para.superframe_number);
	
    for(u8i=0;u8i<8;u8i++)
    {
        u32Neigher_info = 0;
		u32Neigher_info = (((u32)g_struMacWaveBeamNeighberTable[u8i+1].u16Sn)<<16)|u32Neigher_info;
		u32Neigher_info = (((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[1])&0x3)<<14)|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[2])&0x3)<<12)
											|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[3])&0x3)<<10)|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[4])&0x3)<<8)
											|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[5])&0x3)<<6)|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[6])&0x3)<<4)
											|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[7])&0x3)<<2)|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[8])&0x3)))
											|(u32Neigher_info);
		control_Header.au32Neigher_Info[u8i] = SP_Htonl(u32Neigher_info);

	}	

	//checksum = crc_ccitt(&control_Header,888);
	//checksum = crc_ccitt(&control_Header,60);
	checksum = PY_CRC_32_M(&control_Header,60);
	control_Header.crc = checksum;
	memcpy(cl_frame_buf,&control_Header,sizeof(Control_Frame_Header));

	cnt_back++;
	return FRAME_BUFFER_SIZE;
}
#if 0
u32 data_frame(u8* buf_ptr,u32 frame_maxlength)
{
	//数据帧
	u8* frame_buf = buf_ptr;
	u32 frame_maxlen = frame_maxlength;
	//路由变量
	u16 next_hop_node;
	u8  hop_num;
	u8  ret;
	
	if(SHM_SIZE < sizeof(Control_Frame_Header))
	{
		return 0;
	}
	else
	{
		printf("data_frame\n");
	}
	for(int i=0;i<8;i++)
	{
		insert_packet();
	}
	
	UDP_Packet* current1 = head;
	while(current1 != NULL)
	{
		printf("Data: %s\n",current1->data);
		current1 = current1->next;
	}
	
	remove_packet();
	
	//虚拟数据包
	char packet[876];
	memset(packet, 0, sizeof(packet));  // 将数据包初始化为全0

	/* 在数据包中设置一些测试数据 */
/*
	packet[0] = '1';  // 目的节点编号

	strcpy(packet + 1, "This is a test packet.");  // 数据包内容
	//strcpy(packet, "1 This is a test packet.");  // 数据包内容
	/* 可以在这里添加任何其他需要的测试数据 */
/*
	u32 packetSize = sizeof(packet);  // 计算数据包大小
	printf("packetSize = %d\n",packetSize);
	enqueue(1, packet, packetSize);
	
	//循环八次
	 /* 检查队列中是否有足够的数据来组成一个MAC帧 */
/*
	u32 numBytesInQueue1 = queue[1].tail - queue[1].head;
	u32 numBytesInQueue2 = queue[2].tail - queue[2].head;
	printf("numBytesInQueue1 = %d\n",numBytesInQueue1);
	if (numBytesInQueue1 >= MAX_PACKET_SIZE)
	{
		u32 packet_num_max = numBytesInQueue1 / MAX_PACKET_SIZE;
		if(packet_num_max > 134)
		{
			packet_num_max = 134;
			printf("packet_num_max = %d\n",packet_num_max);
		}
		printf("packet_num_max = %d\n",packet_num_max);
		for(u32 packet_num = 0;packet_num < packet_num_max;packet_num++)
		{
			char frame[MAX_PACKET_SIZE];
			u32 count = 0;
			count +=1;

			printf("count = %d\n",count);
			dequeue(1, frame, MAX_PACKET_SIZE);


			memcpy(frame_buf + (DEST_ADDR_OFFSET * (packet_num + 1))  + (packet_num * MAX_PACKET_SIZE), frame, MAX_PACKET_SIZE);


			u32 destAddr = 2;
			//int frameLen = MAX_PACKET_SIZE;
			ret = WNC_GetNextSkipIdAndSkipNum(destAddr,&next_hop_node,&hop_num);
			//next_hop_node是否在一个有效邻节点中?
			
			data_Header.proto_type = my_state_para.system_type;
			data_Header.frame_type = 0b1001;
			data_Header.frame_len = frame_maxlen;//mac帧长度
			data_Header.last_hop_node = my_node_id;
			data_Header.next_hop_node = next_hop_node;
			data_Header.dest_node = destAddr;
			data_Header.source_node = my_node_id;
			data_Header.allpack_num = 10;
			data_Header.pack_index = 2;
			data_Header.header_para.u8packType = 1;
			data_Header.header_para.u8packLength = 7008;
			printf("tx_beam_index = %d\n",control_Header.tx_beam_index);
			
			memcpy(frame_buf + (packet_num*FRAME_BUFFER_SIZE),&data_Header,sizeof(DATA_Frame_Header));	
		}

	}
	else if (numBytesInQueue2 >= MAX_PACKET_SIZE) 
	{
		u32 packet_num_max = numBytesInQueue2 / MAX_PACKET_SIZE;
		if(packet_num_max > 134)
		{
			packet_num_max = 134;
			printf("packet_num_max = %d\n",packet_num_max);
		}
		printf("packet_num_max = %d\n",packet_num_max);
		for(u32 packet_num = 0;packet_num <= packet_num_max;packet_num++)
		{
			char frame[MAX_PACKET_SIZE];
			dequeue(2, frame, MAX_PACKET_SIZE);



			memcpy(frame_buf + (DEST_ADDR_OFFSET * (packet_num + 1))  + (packet_num * MAX_PACKET_SIZE), frame, MAX_PACKET_SIZE);


			u32 destAddr = 2;
			//int frameLen = MAX_PACKET_SIZE;
			ret = WNC_GetNextSkipIdAndSkipNum(destAddr,&next_hop_node,&hop_num);
			
			data_Header.proto_type = my_state_para.system_type;
			data_Header.frame_type = 0b1001;
			data_Header.frame_len = frame_maxlen;//mac帧长度
			data_Header.last_hop_node = my_node_id;
			data_Header.next_hop_node = next_hop_node;
			data_Header.dest_node = destAddr;
			data_Header.source_node = my_node_id;
			data_Header.allpack_num = 10;
			data_Header.pack_index = 2;
			data_Header.header_para.u8packType = 1;
			data_Header.header_para.u8packLength = 7008;
			printf("tx_beam_index = %d\n",control_Header.tx_beam_index);

			memcpy(frame_buf + (packet_num*FRAME_BUFFER_SIZE),&data_Header,sizeof(DATA_Frame_Header));	
		}

	}
	else
	{
		printf("packet not enough\n");
	}
	
	printf("frame_buf:\n");
	//char *str = (char *)frame_buf;  // 将 uint32_t* 类型转换为 char* 类型
	for (u32 i = 0; i < sizeof(DATA_Frame_Header); i++) {
	    printf("%u", frame_buf[i]);
	}
	printf("\n");
	
	for (u32 i = sizeof(DATA_Frame_Header); i < 1024; i++) {
	    printf("%c", frame_buf[i]);
	}
	printf("\n");

	return sizeof(frame_buf);
}
#endif

u32 data_frame(u32 frame_maxlength)
{
	//数据帧
//	u8* frame_buf = buf_ptr;
	u8 frame_maxlen = frame_maxlength;
	int packet_num = 0;

	u8 *pdata = NULL;
	u8 *pu8PduBuff = NULL;
	u16 u16NextId = 0;
	u16 u16SourceId = 0;
	u16 u16DestId = 0;
	u16 u16Datalen = 0;
	u8  u8NewSduOrLeftSduFlag = 0;
	u32 u32BufLen = 0;
	u8 *pu8print = NULL;
	u8 *pu8TempData = NULL;
	u8 hop_num = 0;
	u8 u8RelayFlag = 0;
	Data_Frame_Header Data_Frame_Header = {0};
	u8 *pu8data = NULL;

	pu8data = (u8 *)&Data_Frame_Header;	

//	printf("data_frame\n");


	
	int packet_num_max = 1;//根据pl传来的数据确定

	if(packet_num_max > 6)
	{
		packet_num_max = 6;
	}

	g_astruMacRelayDestIdInfo[0].u8RelayDestId = (u8)g_u16DestId;
	g_astruMacRelayDestIdInfo[0].u8Ttl = C_RELAY_TTL;
	g_u8RelayCnt = (g_u8RelayCnt+1)%g_u8MacRelayDestIdNum;
	if (g_u8MacRelayDestIdNum > 1)
	{
		if ((0 == g_u8RelayCnt)&&(0 == g_u16DestId))
		{
			g_u8RelayCnt = (g_u8RelayCnt+1)%g_u8MacRelayDestIdNum;
		}
	}
//		u16DestId = g_astruMacRelayDestIdInfo[g_u8RelayCnt].u8RelayDestId;
	if(my_state_para.system_type == systype_direc)
	{
		//u8RelayFlag = (0 == g_u8RelayCnt)?(0):(1);
		u8RelayFlag = 0;
	}
	else
	{
		u8RelayFlag = 0;
	}

	if(system_para.msystemMode == 3)
	{
		WNC_GetNextSkipIdAndSkipNum(u16DestId,&u16NextId,&hop_num);
	}
	else if(system_para.msystemMode == 2)
	{
		u16DestId = g_u8p2pDstId;
		u16NextId = u16DestId;
	}
	else if(system_para.msystemMode == systype_direc)
	{
		//定向组网模式
		u16DestId = g_u8p2pDstId;
		u16NextId = u16DestId;
	}

	Data_Frame_Header.proto_type = (my_state_para.system_type&0x0F)|((u8RelayFlag&0x0F)<<4);
	Data_Frame_Header.frame_type = 0b1101;

	Data_Frame_Header.frame_len = 892;//mac帧长度
	//Data_Frame_Header.last_hop_node = g_u8MyNodeId;
	//Data_Frame_Header.next_hop_node = u16NextId;
	//Data_Frame_Header.dest_node = g_u16DestId;
	//Data_Frame_Header.source_node = u16SourceId;
	pu8data[4] = ((g_u8MyNodeId&0x0F)<<4)|((u8)u16NextId&0x0F);
	pu8data[5] = (((u8)u16DestId&0x0F)<<4)|(g_u8MyNodeId&0x0F);
	//Data_Frame_Header.tx_beam_index = Mac_ReturnWaveBeamNo(u16NextId,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);
	rec_beam_num = Mac_ReturnWaveBeamNo(u16NextId,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);

	Data_Frame_Header.frame_seq_num = (u16)my_time_para.slot_number;
	Data_Frame_Header.u8FramePacketNum = (u8)my_time_para.microslot_number;
	Data_Frame_Header.u8PacketSn = 0;
	Data_Frame_Header.u16HeadPara = SP_Htons(u16Datalen);
	memcpy(data_frame_buf,&Data_Frame_Header,sizeof(Data_Frame_Header));

	return u32BufLen;
}

u32 tracking_frame(u32 frame_maxlength)
{
	//跟踪帧
	u32 checksum;
	u32 frame_maxlen = frame_maxlength;


	u32 destAddr = 0;
	u8 *pu8data = NULL;
	u8 u8i=0;
	u32 u32Neigher_info = 0;	

	pu8data = (u8 *)&control_Header;

	//int frameLen = MAX_PACKET_SIZE;
	//ret = WNC_GetNextSkipIdAndSkipNum(destAddr,&next_hop_node,&hop_num);
	destAddr = g_u8p2pDstId;
	
	control_Header.proto_type = my_state_para.system_type;
	control_Header.frame_type = 0b1011;
//	control_Header.frame_len = SP_Htonl(frame_maxlen);//mac帧长度
	control_Header.frame_len = 892;//mac帧长度
//	control_Header.last_hop_node = my_node_id;
//	control_Header.next_hop_node = destAddr;
//	control_Header.dest_node = destAddr;
//	control_Header.source_node = my_node_id;
	pu8data[4] = ((my_node_id&0x0F)<<4)|((u8)destAddr&0x0F);
	pu8data[5] = (((u8)destAddr&0x0F)<<4)|(my_node_id&0x0F);
	control_Header.tx_beam_index = Mac_ReturnWaveBeamNo(g_u8p2pDstId,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);
	rec_beam_num = control_Header.tx_beam_index;
//	rec_beam_num = 12;
	control_Header.rx_beam_index = 0;
	control_Header.frame_seq_num = 0;
	control_Header.u8NodeNetState = my_state_para.node_net_state;
	control_Header.reserver = 0x13;

	control_Header.micro_slot = SP_Htonl(my_time_para.microslot_number);
	control_Header.time_slot = SP_Htonl(my_time_para.slot_number);
	control_Header.compl_slot = SP_Htonl(my_time_para.complex_number);
	control_Header.super_slot = SP_Htonl(my_time_para.superframe_number);

    for(u8i=0;u8i<8;u8i++)
    {
        u32Neigher_info = 0;
		u32Neigher_info = (((u32)g_struMacWaveBeamNeighberTable[u8i+1].u16Sn)<<16)|u32Neigher_info;
		u32Neigher_info = (((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[1])&0x3)<<14)|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[2])&0x3)<<12)
											|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[3])&0x3)<<10)|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[4])&0x3)<<8)
											|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[5])&0x3)<<6)|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[6])&0x3)<<4)
											|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[7])&0x3)<<2)|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[8])&0x3)))
											|(u32Neigher_info);
		control_Header.au32Neigher_Info[u8i] = SP_Htonl(u32Neigher_info);

	}		

	//checksum = crc_ccitt(&control_Header,888);
	//checksum = crc_ccitt(&control_Header,60);
	checksum = PY_CRC_32_M(&control_Header,60);
	control_Header.crc = checksum;
	memcpy(cl_frame_buf,&control_Header,sizeof(Control_Frame_Header));
	
	return FRAME_BUFFER_SIZE;
}

u32 tracking_back_frame(u32 frame_maxlength)
{
	//跟踪反馈帧
	u32 checksum;
	u32 frame_maxlen = frame_maxlength;
	//路由变量
	u16 next_hop_node;
	u8  hop_num;
	u8  ret;
	u8 *pu8data = NULL;
	u8 u8i=0;
	u32 u32Neigher_info = 0;	

	pu8data = (u8 *)&control_Header;



	u32 destAddr = g_u8p2pDstId;
	//int frameLen = MAX_PACKET_SIZE;
//	ret = WNC_GetNextSkipIdAndSkipNum(destAddr,&next_hop_node,&hop_num);
	
	control_Header.proto_type = my_state_para.system_type;
	control_Header.frame_type = 0b1100;
//	control_Header.frame_len = SP_Htonl(frame_maxlen);//mac帧长度
	control_Header.frame_len = 892;//mac帧长度
//	control_Header.last_hop_node = my_node_id;
//	control_Header.next_hop_node = next_hop_node;
//	control_Header.dest_node = destAddr;
//	control_Header.source_node = my_node_id;
	pu8data[4] = ((my_node_id&0x0F)<<4)|((u8)destAddr&0x0F);
	pu8data[5] = (((u8)destAddr&0x0F)<<4)|(my_node_id&0x0F);
	control_Header.tx_beam_index = Mac_ReturnWaveBeamNo(my_time_para.corres_node,my_state_para.node_state,frame_flag,my_time_para.superframe_number,my_time_para.complex_number,my_time_para.slot_number,my_time_para.microslot_number);
	rec_beam_num = control_Header.tx_beam_index;
//	rec_beam_num = 12;
	control_Header.rx_beam_index = g_struMacWaveBeamNeighberTable[destAddr].struMacRxWaveBeamInfo.u8OptimalSrcTxNo;
	control_Header.frame_seq_num = 0;
	control_Header.reserver = 0x14;

	control_Header.micro_slot = SP_Htonl(my_time_para.microslot_number);
	control_Header.time_slot = SP_Htonl(my_time_para.slot_number);
	control_Header.compl_slot = SP_Htonl(my_time_para.complex_number);
	control_Header.super_slot = SP_Htonl(my_time_para.superframe_number);

    for(u8i=0;u8i<8;u8i++)
    {
        u32Neigher_info = 0;
		u32Neigher_info = (((u32)g_struMacWaveBeamNeighberTable[u8i+1].u16Sn)<<16)|u32Neigher_info;
		u32Neigher_info = (((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[1])&0x3)<<14)|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[2])&0x3)<<12)
											|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[3])&0x3)<<10)|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[4])&0x3)<<8)
											|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[5])&0x3)<<6)|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[6])&0x3)<<4)
											|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[7])&0x3)<<2)|((((u16)g_struMacWaveBeamNeighberTable[u8i+1].au8NeigerConnectStatus[8])&0x3)))
											|(u32Neigher_info);
		control_Header.au32Neigher_Info[u8i] = SP_Htonl(u32Neigher_info);

	}		

	//checksum = crc_ccitt(&control_Header,888);
	//checksum = crc_ccitt(&control_Header,60);
	checksum = PY_CRC_32_M(&control_Header,60);
	control_Header.crc = checksum;
	memcpy(cl_frame_buf,&control_Header,sizeof(Control_Frame_Header));

	g_u32SendTrackFdbkNum++;

	return FRAME_BUFFER_SIZE;
}

void hm_send_control_para(u8 flag,u32 SR_flag)
{
	u32 SR = 3;
	u32 testy = 1;
	u32 net_or_not;
	u32 beam_number;
//	u8 frame_flag = flag;
//	if(recv_frame_flag == 1)
//	{
//		recv_frame_flag = 0;
//	}
//	else
//	{
//		SR =3;
//	}


	if (beam_number == 50)
	{
		beam_number = 0;
	}
	else
	{
		beam_number += 1;
	}
	//	memcpy(cl_frame_buf,&control_Header,sizeof(Control_Frame_Header));
	CCreate(system_para.wire_dire_flag,system_para.node_role,rec_beam_num,slot_flag);//产生波束编号beam_num\收发标志位。
	frame_type = ((u32)g_u8MyNodeId<<24)|frame_type;
	memcpy(frame_type_buf,&frame_type,sizeof(frame_type));

	beam_number = rec_beam_num;
	memcpy(frame_recv_buf,&beam_number,sizeof(beam_number));


	net_or_not = my_state_para.node_net_state;
	memcpy(node_state_buf,&net_or_not,sizeof(net_or_not));	//test

}

void send_to_ap()
{
	u16 checksum;
	unsigned char command[12] = {0};
	
	u32 u32CmdLen = 0;
	u32 u32DataFlagAndLen = 0;
	int j = 0;
	int i = 0;
	u8 *pu8HeartJump = NULL;
	u8 *pu8LocationInfo = NULL;
	u8 *pu8FreqSpecMonitorInfo = NULL;

//	if (temflag == 1)
//	{
////		temflag = 0;
//		repotr_cnt = repotr_cnt + 1;
//		if(repotr_cnt >= 3)
//		{
//			temflag = 0;
//			repotr_cnt = 0;
//			i = 0;
//		}
//
//		ap_cmd_type = 0x30;
////		memcpy(frame_type_buf + 0x06,&ap_cmd_type,sizeof(ap_cmd_type));
//	}
	if ((479 == my_time_para.complex_number)&&(7 == my_time_para.slot_number)&&(4 == my_time_para.microslot_number))
	{
	    if (0 == ap_cmd_type)
	    {
		    ap_cmd_type = 0x40;
	    }
		else
        {
            g_u8HeartJumpDelaySend = 1;
		}
	}
	if ((479 == my_time_para.complex_number)&&(7 == my_time_para.slot_number)&&(6 == my_time_para.microslot_number))
	{
        if(1 == g_u8HeartJumpDelaySend)
        {
            g_u8HeartJumpDelaySend = 0;
			ap_cmd_type = 0x40;
		}
	}

	switch(ap_cmd_type)
	{
		case 0x10:
			to_ap_frame.cmd_flag = 1;
			to_ap_frame.cmd_length = 6;
			to_ap_frame.data = send_ap;

			command[0] = 0x10;
			command[1] = 0x00;
			command[2] = 0x01;
			command[3] = system_para.msystemMode;
			checksum = crc_ccitt(&command[0],4);
			command[4] = (checksum >> 8) & 0xFF;
			command[5] = checksum & 0xFF;
			command[6] = 0x00;
			command[7] = 0x00;
			memcpy(ap_frame_buf,&command,8);

			u32CmdLen = to_ap_frame.cmd_length;
//			send_ap.cmd_type = 0x10;
//			send_ap.data_length = 1;
//			send_ap.cmd_data = system_para.msystemMode;
//
//			checksum = crc_ccitt(&send_ap,4);
//			send_ap.crc = checksum;
			break;

		case 0x11:
			to_ap_frame.cmd_flag = 1;
			to_ap_frame.cmd_length = 6;

			command[0] = 0x11;
			command[1] = 0x00;
			command[2] = 0x01;
			command[3] = system_para.p2p_Role;
			checksum = crc_ccitt(&command[0],4);
			command[4] = (checksum >> 8) & 0xFF;
			command[5] = checksum & 0xFF;
			command[6] = 0x00;
			command[7] = 0x00;
			memcpy(ap_frame_buf,&command,8);
			u32CmdLen = to_ap_frame.cmd_length;

//			send_ap.cmd_type = 0x11;
//			send_ap.data_length = 1;
//			send_ap.cmd_data = system_para.p2p_Role;
//
//			checksum = crc_ccitt(&send_ap,4);
//			send_ap.crc = checksum;

			to_ap_frame.data = send_ap;
//			memcpy(ap_frame_buf,&to_ap_frame,sizeof(AP_frame));

			break;
		case 0x12:

			if (node_net_state == 2)
			{
				to_ap_frame.cmd_flag = 1;
				to_ap_frame.cmd_length = 6;
				command[0] = 0x12;
				command[1] = 0x00;
				command[2] = 0x01;
				command[3] = 0x01;
				checksum = crc_ccitt(&command[0],4);
				command[4] = (checksum >> 8) & 0xFF;
				command[5] = checksum & 0xFF;
				command[6] = 0x00;
				command[7] = 0x00;
				memcpy(ap_frame_buf,&command,8);

//				send_ap.cmd_type = 0x12;
//				send_ap.data_length = 1;
//				send_ap.cmd_data = 0x01;
//
//				checksum = crc_ccitt(&send_ap,4);
//				send_ap.crc = checksum;

				to_ap_frame.data = send_ap;
//				memcpy(ap_frame_buf,&to_ap_frame,sizeof(AP_frame));
			}
			else
			{
//				to_ap_frame.cmd_flag = 0;
//				to_ap_frame.cmd_length = 6;

				command[0] = 0x12;
				command[1] = 0x00;
				command[2] = 0x01;
				command[3] = 0x00;
				checksum = crc_ccitt(&command[0],4);
				command[4] = (checksum >> 8) & 0xFF;
				command[5] = checksum & 0xFF;
				command[6] = 0x00;
				command[7] = 0x00;
				memcpy(ap_frame_buf,&command,8);


//				send_ap.cmd_type = 0x12;
//				send_ap.data_length = 1;
//				send_ap.cmd_data = 0x00;
//
//				checksum = crc_ccitt(&send_ap,4);
//				send_ap.crc = checksum;
//
//				to_ap_frame.data = send_ap;
//				memcpy(ap_frame_buf,&to_ap_frame,sizeof(AP_frame));

			}
			u32CmdLen = 6;
			break;
		case 0x13:

			command[0] = 0x13;
			command[1] = 0x00;
			command[2] = 0x01;
			command[3] = system_para.mUserRate-1;
			checksum = crc_ccitt(&command[0],4);
			command[4] = (checksum >> 8) & 0xFF;
			command[5] = checksum & 0xFF;
			command[6] = 0x00;
			command[7] = 0x00;
			memcpy(ap_frame_buf,&command,8);
			u32CmdLen = 6;
//			to_ap_frame.cmd_flag = 1;
//			to_ap_frame.cmd_length = 6;
//
//			send_ap.cmd_type = 0x13;
//			send_ap.data_length = 1;
//			send_ap.cmd_data = system_para.mUserRate;
//
//			checksum = crc_ccitt(&send_ap,4);
//			send_ap.crc = checksum;
//
//			to_ap_frame.data = send_ap;
//			memcpy(ap_frame_buf,&to_ap_frame,sizeof(AP_frame));


			break;
		case 0x14:
			command[0] = 0x14;
			command[1] = 0x00;
			command[2] = 0x01;
			command[3] = system_para.mMac;
			checksum = crc_ccitt(&command[0],4);
			command[4] = (checksum >> 8) & 0xFF;
			command[5] = checksum & 0xFF;
			command[6] = 0x00;
			command[7] = 0x00;
			memcpy(ap_frame_buf,&command,8);
			u32CmdLen = 6;
//			to_ap_frame.cmd_flag = 1;
//			to_ap_frame.cmd_length = 6;
//
//			send_ap.cmd_type = 0x14;
//			send_ap.data_length = 1;
//			send_ap.cmd_data = system_para.mMac;
//
//			checksum = crc_ccitt(&send_ap,4);
//			send_ap.crc = checksum;
//
//			to_ap_frame.data = send_ap;
//			memcpy(ap_frame_buf,&to_ap_frame,sizeof(AP_frame));



			break;
		case 0x15:
			command[0] = 0x15;
			command[1] = 0x00;
			command[2] = 0x01;
			command[3] = system_para.node_role;
			checksum = crc_ccitt(&command[0],4);
			command[4] = (checksum >> 8) & 0xFF;
			command[5] = checksum & 0xFF;
			command[6] = 0x00;
			command[7] = 0x00;
			memcpy(ap_frame_buf,&command,8);
			u32CmdLen = 6;


			break;
		case 0x16:

			break;
		case 0x17:
			command[0] = 0x17;
			command[1] = 0x00;
			command[2] = 0x01;
			command[3] = (u8)g_u16DestId;
			checksum = crc_ccitt(&command[0],4);
			command[4] = (checksum >> 8) & 0xFF;
			command[5] = checksum & 0xFF;
			command[6] = 0x00;
			command[7] = 0x00;
			memcpy(ap_frame_buf,&command,8);
			u32CmdLen = 6;

			break;	
		case 0x18:
			command[0] = 0x18;
			command[1] = 0x00;
			command[2] = 0x01;
			command[3] = (u8)g_u8SilentMode;
			checksum = crc_ccitt(&command[0],4);
			command[4] = (checksum >> 8) & 0xFF;
			command[5] = checksum & 0xFF;
			command[6] = 0x00;
			command[7] = 0x00;
			memcpy(ap_frame_buf,&command,8);
			u32CmdLen = 6;

			break;	
		case 0x19:
			command[0] = 0x19;
			command[1] = 0x00;
			command[2] = 0x03;
			command[3] = (u8)log_f;
			command[4] = g_u8TxWaveBeam;
			command[5] = g_u8RxWaveBeam;
			checksum = crc_ccitt(&command[0],6);
			command[6] = (checksum >> 8) & 0xFF;
			command[7] = checksum & 0xFF;
			memcpy(ap_frame_buf,&command,8);
			u32CmdLen = 8;

			break;
			
		case 0x21:
			command[0] = 0x21;
			command[1] = 0x00;
			command[2] = 0x01;
			command[3] = g_u8DirectedTransID;
			checksum = crc_ccitt(&command[0],4);
			command[4] = (checksum >> 8) & 0xFF;
			command[5] = checksum & 0xFF;
			command[6] = 0x00;
			command[7] = 0x00;
			memcpy(ap_frame_buf,&command,8);
			u32CmdLen = 6;

			break;	
		case 0x22:
			command[0] = 0x22;
			command[1] = 0x00;
			command[2] = 0x01;
			command[3] = system_para.mUserRate-1;
			checksum = crc_ccitt(&command[0],4);
			command[4] = (checksum >> 8) & 0xFF;
			command[5] = checksum & 0xFF;
			command[6] = 0x00;
			command[7] = 0x00;
			memcpy(ap_frame_buf,&command,8);
			u32CmdLen = 6;

			break;	
		case 0x23:
			command[0] = 0x23;
			command[1] = 0x00;
			command[2] = 0x01;
			command[3] = g_u8WorkFreqBand;
			checksum = crc_ccitt(&command[0],4);
			command[4] = (checksum >> 8) & 0xFF;
			command[5] = checksum & 0xFF;
			command[6] = 0x00;
			command[7] = 0x00;
			memcpy(ap_frame_buf,&command,8);
			u32CmdLen = 6;

			break;	
			
		case 0x30:  //360
			g_s8WireTemp = 41;
			command[0] = 0x30;
			command[1] = 0x00;
			command[2] = 0x01;
			command[3] = g_s8WireTemp;
			checksum = crc_ccitt(&command[0],4);
			command[4] = (checksum >> 8) & 0xFF;
			command[5] = checksum & 0xFF;
			command[6] = 0x00;
			command[7] = 0x00;
			memcpy(ap_frame_buf,&command,8);
			u32CmdLen = 6;

			break;
		case 0x31:
			command[0] = 0x31;
			command[1] = 0x00;
			command[2] = 0x04;
			command[3] = 0x01;
			command[4] = 0x34;
			command[5] = 0xD9;
			command[6] = 0xBA;
			checksum = crc_ccitt(&command[0],7);
			command[7] = (checksum >> 8) & 0xFF;
			command[8] = checksum & 0xFF;

			memcpy(ap_frame_buf,&command,9);
			u32CmdLen = 9;

			break;
		case 0x32:
			g_s8ChipTemp = 42;
			command[0] = 0x32;
			command[1] = 0x00;
			command[2] = 0x01;
			command[3] = g_s8ChipTemp;
			checksum = crc_ccitt(&command[0],4);
			command[4] = (checksum >> 8) & 0xFF;
			command[5] = checksum & 0xFF;
			command[6] = 0x00;
			command[7] = 0x00;
			memcpy(ap_frame_buf,&command,8);
			u32CmdLen = 6;

			break;
		case 0x33:
			command[0] = 0x33;
			command[1] = 0x00;
			command[2] = 0x01;
			if(system_para.msystemMode == 1)
			{
				command[3] = 1;
			}
			else if(system_para.msystemMode == 2)
			{
				command[3] = 2;
			}
			else
			{
				command[3] = 255;
			}
			checksum = crc_ccitt(&command[0],4);
			command[4] = (checksum >> 8) & 0xFF;
			command[5] = checksum & 0xFF;
			command[6] = 0x00;
			command[7] = 0x00;
			memcpy(ap_frame_buf,&command,8);
			u32CmdLen = 6;

			break;
		case 0x34:
			command[0] = 0x34;
			command[1] = 0x00;
			command[2] = 0x01;
			command[3] = system_para.p2p_Role;

			checksum = crc_ccitt(&command[0],4);
			command[4] = (checksum >> 8) & 0xFF;
			command[5] = checksum & 0xFF;
			command[6] = 0x00;
			command[7] = 0x00;
			memcpy(ap_frame_buf,&command,8);
			u32CmdLen = 6;

			break;
		case 0x38:
			g_u8AbnormalStatus = 3;
			command[0] = 0x38;
			command[1] = 0x00;
			command[2] = 0x01;
			command[3] = g_u8AbnormalStatus;

			checksum = crc_ccitt(&command[0],4);
			command[4] = (checksum >> 8) & 0xFF;
			command[5] = checksum & 0xFF;
			command[6] = 0x00;
			command[7] = 0x00;
			memcpy(ap_frame_buf,&command,8);
			u32CmdLen = 6;

			break;			
		case 0x40:
            
			#if 0
			Heart_jump_Frame.cmd_type = 0x40;
			Heart_jump_Frame.data_length = SP_Htons(244);
//			Heart_jump_Frame.reserve = 0;

			Heart_jump_Frame.node_net_state = SP_Htonl(0x12345678);

			Heart_jump_Frame.node_1_net_connect = SP_Htons(0x1234);
			Heart_jump_Frame.node_2_net_connect = SP_Htons(0x5678);
			Heart_jump_Frame.node_3_net_connect = SP_Htons(0x0000);
			Heart_jump_Frame.node_4_net_connect = SP_Htons(0x0004);
			Heart_jump_Frame.node_5_net_connect = SP_Htons(0x0000);
			Heart_jump_Frame.node_6_net_connect = SP_Htons(0x0006);
			Heart_jump_Frame.node_7_net_connect = SP_Htons(0x0000);
			Heart_jump_Frame.node_8_net_connect = SP_Htons(0x0008);

			for( j =0;j<8;j++)
			{
				Heart_jump_Frame.node_1_place_info[j].node_id = my_node_id;
				Heart_jump_Frame.node_1_place_info[j].LON_NorS = 0x00;
				Heart_jump_Frame.node_1_place_info[j].LON_F = SP_Htons(0x1234);
				Heart_jump_Frame.node_1_place_info[j].LON_D = SP_Htonl(0);
				Heart_jump_Frame.node_1_place_info[j].LON_S = SP_Htonl(0);

				Heart_jump_Frame.node_1_place_info[j].LAT_NorS = SP_Htonl(0);
				Heart_jump_Frame.node_1_place_info[j].LAT_D = SP_Htonl(0);
				Heart_jump_Frame.node_1_place_info[j].LAT_S = SP_Htonl(0);

				Heart_jump_Frame.node_1_place_info[j].HIGH = SP_Htonl(0);

			}
            #endif
			memset(&Heart_jump_Frame,0,sizeof(Heart_jump_Frame));
			pu8HeartJump = &Heart_jump_Frame;
			pu8HeartJump[0]=0x40;
			pu8HeartJump[1]=0x00;
			pu8HeartJump[2]=0x4B;
			//节点入网状态
			pu8HeartJump[3]=((g_au8NodeOnline[1]&3)<<6)|((g_au8NodeOnline[2]&3)<<4)|((g_au8NodeOnline[3]&3)<<2)|((g_au8NodeOnline[4]&3));
			pu8HeartJump[4]=((g_au8NodeOnline[5]&3)<<6)|((g_au8NodeOnline[6]&3)<<4)|((g_au8NodeOnline[7]&3)<<2)|((g_au8NodeOnline[8]&3));			
			//节点1上报的邻节点连接关系
			pu8HeartJump[5]=((g_struMacWaveBeamNeighberTable[1].au8NeigerConnectStatus[1]&3)<<6)|((g_struMacWaveBeamNeighberTable[1].au8NeigerConnectStatus[2]&3)<<4)
			               |((g_struMacWaveBeamNeighberTable[1].au8NeigerConnectStatus[3]&3)<<2)|((g_struMacWaveBeamNeighberTable[1].au8NeigerConnectStatus[4]&3));
			pu8HeartJump[6]=((g_struMacWaveBeamNeighberTable[1].au8NeigerConnectStatus[5]&3)<<6)|((g_struMacWaveBeamNeighberTable[1].au8NeigerConnectStatus[6]&3)<<4)
				           |((g_struMacWaveBeamNeighberTable[1].au8NeigerConnectStatus[7]&3)<<2)|((g_struMacWaveBeamNeighberTable[1].au8NeigerConnectStatus[8]&3));
			//节点2上报的邻节点连接关系
		    pu8HeartJump[7]=((g_struMacWaveBeamNeighberTable[2].au8NeigerConnectStatus[1]&3)<<6)|((g_struMacWaveBeamNeighberTable[2].au8NeigerConnectStatus[2]&3)<<4)
						  |((g_struMacWaveBeamNeighberTable[2].au8NeigerConnectStatus[3]&3)<<2)|((g_struMacWaveBeamNeighberTable[2].au8NeigerConnectStatus[4]&3));
		    pu8HeartJump[8]=((g_struMacWaveBeamNeighberTable[2].au8NeigerConnectStatus[5]&3)<<6)|((g_struMacWaveBeamNeighberTable[2].au8NeigerConnectStatus[6]&3)<<4)
						  |((g_struMacWaveBeamNeighberTable[2].au8NeigerConnectStatus[7]&3)<<2)|((g_struMacWaveBeamNeighberTable[2].au8NeigerConnectStatus[8]&3));

			//节点3上报的邻节点连接关系
			pu8HeartJump[9]=((g_struMacWaveBeamNeighberTable[3].au8NeigerConnectStatus[1]&3)<<6)|((g_struMacWaveBeamNeighberTable[3].au8NeigerConnectStatus[2]&3)<<4)
						|((g_struMacWaveBeamNeighberTable[3].au8NeigerConnectStatus[3]&3)<<2)|((g_struMacWaveBeamNeighberTable[3].au8NeigerConnectStatus[4]&3));
			pu8HeartJump[10]=((g_struMacWaveBeamNeighberTable[3].au8NeigerConnectStatus[5]&3)<<6)|((g_struMacWaveBeamNeighberTable[3].au8NeigerConnectStatus[6]&3)<<4)
						|((g_struMacWaveBeamNeighberTable[3].au8NeigerConnectStatus[7]&3)<<2)|((g_struMacWaveBeamNeighberTable[3].au8NeigerConnectStatus[8]&3));

			//节点4上报的邻节点连接关系
			pu8HeartJump[11]=((g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[1]&3)<<6)|((g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[2]&3)<<4)
						|((g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[3]&3)<<2)|((g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[4]&3));
			pu8HeartJump[12]=((g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[5]&3)<<6)|((g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[6]&3)<<4)
						|((g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[7]&3)<<2)|((g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[8]&3));

			//节点5上报的邻节点连接关系
			pu8HeartJump[13]=((g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[1]&3)<<6)|((g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[2]&3)<<4)
						|((g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[3]&3)<<2)|((g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[4]&3));
			pu8HeartJump[14]=((g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[5]&3)<<6)|((g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[6]&3)<<4)
						|((g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[7]&3)<<2)|((g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[8]&3));

			//节点6上报的邻节点连接关系
			pu8HeartJump[15]=((g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[1]&3)<<6)|((g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[2]&3)<<4)
						|((g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[3]&3)<<2)|((g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[4]&3));
			pu8HeartJump[16]=((g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[5]&3)<<6)|((g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[6]&3)<<4)
						|((g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[7]&3)<<2)|((g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[8]&3));
            #if 0
			//节点7上报的邻节点连接关系
			pu8HeartJump[17]=((g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[1]&3)<<6)|((g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[2]&3)<<4)
						|((g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[3]&3)<<2)|((g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[4]&3));
			pu8HeartJump[18]=((g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[5]&3)<<6)|((g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[6]&3)<<4)
						|((g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[7]&3)<<2)|((g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[8]&3));

			//节点8上报的邻节点连接关系
			pu8HeartJump[19]=((g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[1]&3)<<6)|((g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[2]&3)<<4)
						|((g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[3]&3)<<2)|((g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[4]&3));
			pu8HeartJump[20]=((g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[5]&3)<<6)|((g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[6]&3)<<4)
						|((g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[7]&3)<<2)|((g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[8]&3));
            #endif
			//节点1的位置信息
//			pu8HeartJump[17] = 120;
//			pu8HeartJump[18] = 30;
//			pu8HeartJump[19] = 2020>>8;
//			pu8HeartJump[20] = 2020&0xFF;
			float Long_pos1=120.50000;
			float Lati_pos1=31.5;
			u16   High_pos1=1234;

			float Long_pos2=121.45678;
			float Lati_pos2=32.4567;
			u16   High_pos2=1235;

			float Long_pos3=122.45678;
			float Lati_pos3=33.4567;
			u16   High_pos3=1236;

			float Long_pos4=123.45678;
			float Lati_pos4=34.4567;
			u16   High_pos4=1237;

			float Long_pos5=124.45678;
			float Lati_pos5=35.4567;
			u16   High_pos5=1238;

			float Long_pos6=125.45678;
			float Lati_pos6=36.4567;
			u16   High_pos6=1239;
			memcpy(&pu8HeartJump[17],(u8 *)&Long_pos1,4);
			memcpy(&pu8HeartJump[21],(u8 *)&Lati_pos1,4);
			memcpy(&pu8HeartJump[25],(u8 *)&High_pos1,2);

			memcpy(&pu8HeartJump[27],(u8 *)&Long_pos2,4);
			memcpy(&pu8HeartJump[31],(u8 *)&Lati_pos2,4);
			memcpy(&pu8HeartJump[35],(u8 *)&High_pos2,2);

			memcpy(&pu8HeartJump[37],(u8 *)&Long_pos3,4);
			memcpy(&pu8HeartJump[41],(u8 *)&Lati_pos3,4);
			memcpy(&pu8HeartJump[45],(u8 *)&High_pos3,2);

			memcpy(&pu8HeartJump[47],(u8 *)&Long_pos4,4);
			memcpy(&pu8HeartJump[51],(u8 *)&Lati_pos4,4);
			memcpy(&pu8HeartJump[55],(u8 *)&High_pos4,2);

			memcpy(&pu8HeartJump[57],(u8 *)&Long_pos5,4);
			memcpy(&pu8HeartJump[61],(u8 *)&Lati_pos5,4);
			memcpy(&pu8HeartJump[65],(u8 *)&High_pos5,2);

			memcpy(&pu8HeartJump[67],(u8 *)&Long_pos6,4);
			memcpy(&pu8HeartJump[71],(u8 *)&Lati_pos6,4);
			memcpy(&pu8HeartJump[75],(u8 *)&High_pos6,2);
//			pu8HeartJump[21] = 31;
//			pu8HeartJump[22] = 40;
//			pu8HeartJump[23] = 1525>>8;
//			pu8HeartJump[24] = 1525&0xFF;
//			pu8HeartJump[25] = 1234>>8;
//			pu8HeartJump[26] = 1234&0xFF;
//			//节点2的位置信息
//			pu8HeartJump[27] = 121;
//			pu8HeartJump[28] = 31;
//			pu8HeartJump[29] = 2021>>8;
//			pu8HeartJump[30] = 2021&0xFF;
//			pu8HeartJump[31] = 32;
//			pu8HeartJump[32] = 41;
//			pu8HeartJump[33] = 1526>>8;
//			pu8HeartJump[34] = 1526&0xFF;
//			pu8HeartJump[35] = 1235>>8;
//			pu8HeartJump[36] = 1235&0xFF;
//			//节点3的位置信息
//			pu8HeartJump[37] = 122;
//			pu8HeartJump[38] = 32;
//			pu8HeartJump[39] = 2022>>8;
//			pu8HeartJump[40] = 2022&0xFF;
//			pu8HeartJump[41] = 33;
//			pu8HeartJump[42] = 42;
//			pu8HeartJump[43] = 1527>>8;
//			pu8HeartJump[44] = 1527&0xFF;
//			pu8HeartJump[45] = 1236>>8;
//			pu8HeartJump[46] = 1236&0xFF;
//			//节点4的位置信息
//			pu8HeartJump[47] = 123;
//			pu8HeartJump[48] = 33;
//			pu8HeartJump[49] = 2023>>8;
//			pu8HeartJump[50] = 2023&0xFF;
//			pu8HeartJump[51] = 34;
//			pu8HeartJump[52] = 43;
//			pu8HeartJump[53] = 1528>>8;
//			pu8HeartJump[54] = 1528&0xFF;
//			pu8HeartJump[55] = 1237>>8;
//			pu8HeartJump[56] = 1237&0xFF;
//			//节点5的位置信息
//			pu8HeartJump[57] = 124;
//			pu8HeartJump[58] = 34;
//			pu8HeartJump[59] = 2024>>8;
//			pu8HeartJump[60] = 2024&0xFF;
//			pu8HeartJump[61] = 35;
//			pu8HeartJump[62] = 44;
//			pu8HeartJump[63] = 1529>>8;
//			pu8HeartJump[64] = 1529&0xFF;
//			pu8HeartJump[65] = 1238>>8;
//			pu8HeartJump[66] = 1238&0xFF;
//			//节点6的位置信息
//			pu8HeartJump[67] = 125;
//			pu8HeartJump[68] = 35;
//			pu8HeartJump[69] = 2025>>8;
//			pu8HeartJump[70] = 2025&0xFF;
//			pu8HeartJump[71] = 36;
//			pu8HeartJump[72] = 45;
//			pu8HeartJump[73] = 1530>>8;
//			pu8HeartJump[74] = 1530&0xFF;
//			pu8HeartJump[75] = 1239>>8;
//			pu8HeartJump[76] = 1239&0xFF;

			pu8HeartJump[77]=g_u8MyNodeId;
			checksum = crc_ccitt(pu8HeartJump,78);
			//Heart_jump_Frame.crc = SP_Htons(checksum);

			pu8HeartJump[78] = (checksum >> 8) & 0xFF;
			pu8HeartJump[79] = checksum & 0xFF;


			memcpy(ap_frame_buf,pu8HeartJump,80);
			u32CmdLen = 80;



			break;


			case 0x60:
				pu8LocationInfo = &Location_Info_Frame;
				pu8LocationInfo[0] = 0x60;
				pu8LocationInfo[1] = 0x00;
				pu8LocationInfo[2] = 0x3c;
				//节点1的位置信息
				pu8LocationInfo[3] = 120;
				pu8LocationInfo[4] = 30;				
				pu8LocationInfo[5] = 2020>>8;
				pu8LocationInfo[6] = 2020&0xFF;
				pu8LocationInfo[7] = 31;
				pu8LocationInfo[8] = 40;				
				pu8LocationInfo[9] = 1525>>8;
				pu8LocationInfo[10] = 1525&0xFF;
				pu8LocationInfo[11] = 1234>>8;
				pu8LocationInfo[12] = 1234&0xFF;
				//节点2的位置信息
				pu8LocationInfo[13] = 121;
				pu8LocationInfo[14] = 31;				
				pu8LocationInfo[15] = 2021>>8;
				pu8LocationInfo[16] = 2021&0xFF;
				pu8LocationInfo[17] = 32;
				pu8LocationInfo[18] = 41;				
				pu8LocationInfo[19] = 1526>>8;
				pu8LocationInfo[20] = 1526&0xFF;
				pu8LocationInfo[21] = 1235>>8;
				pu8LocationInfo[22] = 1235&0xFF;
				//节点3的位置信息
				pu8LocationInfo[23] = 122;
				pu8LocationInfo[24] = 32;				
				pu8LocationInfo[25] = 2022>>8;
				pu8LocationInfo[26] = 2022&0xFF;
				pu8LocationInfo[27] = 33;
				pu8LocationInfo[28] = 42;				
				pu8LocationInfo[29] = 1527>>8;
				pu8LocationInfo[30] = 1527&0xFF;
				pu8LocationInfo[31] = 1236>>8;
				pu8LocationInfo[32] = 1236&0xFF;
				//节点4的位置信息
				pu8LocationInfo[33] = 123;
				pu8LocationInfo[34] = 33;				
				pu8LocationInfo[35] = 2023>>8;
				pu8LocationInfo[36] = 2023&0xFF;
				pu8LocationInfo[37] = 34;
				pu8LocationInfo[38] = 43;				
				pu8LocationInfo[39] = 1528>>8;
				pu8LocationInfo[40] = 1528&0xFF;
				pu8LocationInfo[41] = 1237>>8;
				pu8LocationInfo[42] = 1237&0xFF;
				//节点5的位置信息
				pu8LocationInfo[43] = 124;
				pu8LocationInfo[44] = 34;				
				pu8LocationInfo[45] = 2024>>8;
				pu8LocationInfo[46] = 2024&0xFF;
				pu8LocationInfo[47] = 35;
				pu8LocationInfo[48] = 44;				
				pu8LocationInfo[49] = 1529>>8;
				pu8LocationInfo[50] = 1529&0xFF;
				pu8LocationInfo[51] = 1238>>8;
				pu8LocationInfo[52] = 1238&0xFF;
				//节点6的位置信息
				pu8LocationInfo[53] = 125;
				pu8LocationInfo[54] = 35;				
				pu8LocationInfo[55] = 2025>>8;
				pu8LocationInfo[56] = 2025&0xFF;
				pu8LocationInfo[57] = 36;
				pu8LocationInfo[58] = 45;				
				pu8LocationInfo[59] = 1530>>8;
				pu8LocationInfo[60] = 1530&0xFF;
				pu8LocationInfo[61] = 1239>>8;
				pu8LocationInfo[62] = 1239&0xFF;				
				
				checksum = crc_ccitt(pu8LocationInfo,63);
				pu8LocationInfo[63] = (checksum >> 8) & 0xFF;
				pu8LocationInfo[64] = checksum & 0xFF;
				memcpy(ap_frame_buf,pu8LocationInfo,65);
				u32CmdLen = 65;

				break;			
			/*发送本节点定位信息广播应答帧
			case 0x61:
				command[0] = 0x61;
				command[1] = 0x00;
				command[2] = 0x01;
				command[3] = 1;
			
				checksum = crc_ccitt(&command[0],4);
				command[4] = (checksum >> 8) & 0xFF;
				command[5] = checksum & 0xFF;
				command[6] = 0x00;
				command[7] = 0x00;
				memcpy(ap_frame_buf,&command,8);
				u32CmdLen = 6;

				break;
			//网络拓扑方式配置应答帧
			case 0x62:
				command[0] = 0x62;
				command[1] = 0x00;
				command[2] = 0x02;
				command[3] = g_u8ZzwMode;
				command[4] = g_u8ZzwRelayNodeID;
			
				checksum = crc_ccitt(&command[0],5);
				command[5] = (checksum >> 8) & 0xFF;
				command[6] = checksum & 0xFF;
				command[7] = 0x00;
				memcpy(ap_frame_buf,&command,8);
				u32CmdLen = 7;

				break;
			/*工作带宽配置应答帧*/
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
//		Xil_Out32(XPAR_AXI_BRAM_CTRL_0_S_AXI_BASEADDR+8, 0);
//	}
//	else
//	{
//	    u32CmdLen = ((u32CmdLen&0x3)==0)?(u32CmdLen>>2):((u32CmdLen>>2)+1);
//		u32DataFlagAndLen = (u32)1|(((u32CmdLen-1)<<2)<<16);
//		Xil_Out32(XPAR_AXI_BRAM_CTRL_0_S_AXI_BASEADDR+8, u32DataFlagAndLen);
//	}
//
//
////	//发送天线状态信息给ap
////	memcpy(ap_frame_buf,&wire_state,sizeof(Wire_State_Infor));
//
//}
//
//void SendToZzwBroadcastLocationInfo()
//{
//    return;
//}
//
//void SendToZzwSelectFreq()
//{
//	return;
//}


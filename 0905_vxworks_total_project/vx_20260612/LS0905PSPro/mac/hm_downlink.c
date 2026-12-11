/*
 * Author: zhaorunsen
 * Created: 2025-09-05
 * 
 * Copyright (c) 2025 zhaorunsen. All rights reserved.
 */
#include "hm_downlink.h"
#include "xparameters.h"
#include "string.h"
#include "stdlib.h"
#include "hm_uplink.h"
#include "main.h"
#include "commen.h"
#include "math.h"
#include <stdio.h>
#include "mac_task_init.h"
#include <stdint.h>
#include "hm_IAR_route.h"
#include "hm_rtt.h"
#include "commonvx.h"
//#include "py_timer.h"
#include "math.h"
#include <stdint.h>
#include <hm_ICR_route.h>
#include <hm_IAR_route.h>
#include "mac.h"
#include "pldriver.h"
#include "wnc_rrm.h"

u32    	test_Delayedjoin  = 0;
u32     test_Delayedentry = 0;
u32    	test_Delayedjoin1  = 0;
u32    	test_Delayedjoin2  = 0;
u32    	test_sender_id = 0;
u32     typeofzhen = 0;
u32     test_dest_id = 0;
u8 MAC_INTRAINFORSYNC_RxCCData_first_flag[10] = {0};
u8 MAC_STATECONFIRM_first_flag[5] = {0};
int32_t RTT_T1_time_offset = 0;
int32_t RTT_T3_time_offset = 0;
int zzw_time_sys_complete_flag = 0;
ControlFrame_and_para output;
node_time_para RTT_T1;
node_time_para RTT_T2;
node_time_para RTT_T3;
RTT_node_time_para NET_RTT_T1;
RTT_node_time_para NET_RTT_T2;
RTT_node_time_para NET_RTT_T3;
RTT_node_time_para RTT_time;
RTT_node_time_para jiluRTT_time;
extern node_time_para RTT_T0;
extern ControlFrame_and_para PARA_frame_address;
extern uint32_t flag_value;
extern char au8buffer1[MAX_BUFFER];
extern RoutingTable routing_table;
extern RTT_node_time_para NET_RTT_T0;
extern RTT_node_time_para chNET_RTT_T0;
extern u8 frame_flag;
extern node_time_para my_time_para;
extern node_time_para new_time;
extern CH_node_time_para CH_RTT_T1;
extern CH_node_time_para CH_RTT_T3;
//unsigned char readPLBuf[MAX_READ_PL_BUF_LEN] = {0};
RecvMsg_t readPLBuf = {0};
u8 data_frame_flag;
u8 hello_flag = 0;
u32 hello_flag_cny[5] = {0};
u32 hello_flag_cnt[5] = {0};
u8 hello_back_flag = 0;
u8 SYNC_flag = 0;
u8 INFORSYNC_flag = 0;
u8 STATECONFIRM = 0;
u8 STATECONFBACK = 0;
u32 BACON_RX_cnt = 0;
u32 FIXED_DATA_RX_CNT = 0;
u32 DATA_RX_cnt;
u32 CHCTRL_RX_cnt;
u32 CHCON = 0;
Time_delay ch_time_table;
Time_delay ch_time_table1;
double pingjuntime = 0;
u8 ceshi1 = 0;
int muqian = 0;

RTT_node_time_para chNET_RTT_T1;
RTT_node_time_para chNET_RTT_T2;
RTT_node_time_para chNET_RTT_T3;
int32_t chRTT_T1_time_offset = 0;
int32_t chRTT_T3_time_offset = 0;
RTT_node_time_para chRTT_time;

int first_timedelay = 0;
u32 err_frame_cnt = 0;
u32 err_ruwangframe_cnt1 = 0;
u32 err_ruwangframe_cnt2 = 0;
u32 err_ruwangframe_cnt3 = 0;
u32 err_ruwangframe_cnt4 = 0;
u32 err_ruwangframe_cnt5 = 0;
int retimerepay[100] = {0};
int retimerepay_cnt = 0;
u32 timedelayrepay[100] = {0};
u32 slot[100] = {0};
u32 superslot[100] = {0};
int timedelayrepay_cnt = 0;
u32 crc_cnt = 0;
u32 ceshi_DATA_rx_cnt = 0;
u8 g_au8Rrmdata[1024] = {0};
u32 g_u32RxPLdataNum = 0;
u32 g_u32readad = 0;
u16 g_u16CurrentSlot = 0;
u32 g_u32RrmRxProc = 0;
u32 g_u32RrmRxProc1 = 0;
u32 test_rtt_nodeid;

u32 test_ch_time_table1_num = 0;
u32 g_u32duibi1 = 0;
u32 g_u32duibi2 = 0;
/*XXX:temp_freqhopnum*/
unsigned int g_uw_frehop_num = 19;
unsigned int g_uw_hm_downlink_count = 0;
unsigned int g_uw_crc_error_count = 0;
unsigned char puc_hm_downlink_buf[1024] = {0};
unsigned int  g_uw_hm_downlink_buf_count = 0;
unsigned int g_uw_dec_valid_flag  = 0;
unsigned int g_uw_hm_recv_data_length  = 0;
unsigned int g_uw_hm_recv_frame_type  = 0;
unsigned int g_uw_hm_recv_frame_frehop_num  = 0;
int shengji_flag = 0;


/*XXX:2026-3-13 21:05:01*/
typedef struct{
	   node_time_para RTT0;
	   node_time_para RTT1;
	   node_time_para RTT2;
	   node_time_para RTT3_rx;
	   node_time_para RTTtime;
}sToa_calculate_t;
sToa_calculate_t g_psToa_calculate[50];
unsigned int g_uw_toa_calculate_cnt = 0;

void hm_downlink()
{
	u32 recv_len = 0;
	u32 u32i = 0,u32tempvalue = 0;
	u16 u16loop = 0;
	s32 s32Ret = 0;
    u8 u8crcright = 0;
    //u8 u8speed = 0;
    //int datalen[5] = {40,40,76,312,780};
    f32 f32ber = 0;
	u8 RxDataFlag = 0;

    
	//memcpy(&readPLBuf, (unsigned int*)PL2PS_RECVMSG_CHN_A, sizeof(RecvMsg_t));
    memcpy(&readPLBuf, (unsigned int*)PL2PS_RECVMSG_CHN_A, 28);
    memcpy(&readPLBuf.recvData[0], (unsigned int*)(PL2PS_RECVMSG_CHN_A+28), readPLBuf.recvMsgFeat.receiveDataLen);

    
	output.data_length           = readPLBuf.recvMsgFeat.receiveDataLen;
	output.rx_snr         		= readPLBuf.recvMsgFeat.SNR;
	output.rx_rate        		= readPLBuf.recvMsgFeat.speed;
	output.rx_super_number       = readPLBuf.antTOARecvTimeGap.chaozhen;
	output.rx_slot_number        = readPLBuf.antTOARecvTimeGap.shixi;
	output.rx_slot_offset        = readPLBuf.antTOARecvTimeGap.clockcycle;
	output.timestamp.superframe_number = readPLBuf.recvMsgFeat.chaozhen;
	output.timestamp.slot_number = readPLBuf.recvMsgFeat.shixi;
	output.rx_retime_offset = readPLBuf.recvMsgFeat.ret;
	output.frehop_num = readPLBuf.recvMsgFeat.tiaohao;
	g_uw_frehop_num   =  output.frehop_num;
//	output.guding_offset = output.frehop_num*12800 + 10055;
	output.guding_offset = output.frehop_num*12800 + 9900;
	output.crcflag = readPLBuf.crcflag;
	g_uw_hm_downlink_count++;

	if(output.crcflag > 0)
	{
		crc_cnt ++;
		g_uw_crc_error_count++;
	}
	g_uw_dec_valid_flag = g_uw_hm_downlink_count - g_uw_crc_error_count;
	RxDataFlag = 0;
	/*用于区分是数据时隙还是控制时隙，默认是控制时隙20260313*/
    if((my_node_para.my_node_state == DT_state)&&(my_node_para.my_node_role <= 4))	
    {
        if ((output.rx_slot_number >= 0 && output.rx_slot_number <= 199))
        {
            RxDataFlag = g_au8SlotDataType[output.rx_slot_number];
		}

	}
	if((output.data_length == 40)&&(output.crcflag == 0))
	{
		g_u32duibi1 ++ ;
	}
	if((output.data_length == 40)&&(output.crcflag == 0)&&(0 == RxDataFlag))
	{
		//控制帧
		g_u32duibi2 ++ ;
		
		memcpy(&output.frame_control, &readPLBuf.recvData[0], sizeof(Control_Frame_Header));
		if(g_uw_dec_valid_flag == 1)
		{
			g_uw_hm_recv_data_length = output.data_length;
			g_uw_hm_recv_frame_type  = output.frame_control.frame_type;
		}
		g_uw_hm_downlink_buf_count++;
		puc_hm_downlink_buf[g_uw_hm_downlink_buf_count % 1024] = output.frame_control.frame_type;
		typeofzhen = output.frame_control.frame_type;
		if(output.frame_control.frame_type == 0x01)
		{
			memcpy(&output.hello_frame, &readPLBuf.recvData[0], sizeof(HelloFrame));//hello帧解析
			MAC_Hello_RxCCData();
		}
		else if (output.frame_control.frame_type == 0x02)
		{
			memcpy(&output.hello_backframe, &readPLBuf.recvData[0], sizeof(HelloBackFrame));//hello反馈帧解析
			MAC_Helloback_RxCCData();
		}
		else if (output.frame_control.frame_type == 0x03)
		{
			memcpy(&output.Intra_SyncFrame, &readPLBuf.recvData[0], sizeof(IntraSyncFrame));//
			MAC_INTRASYNC_RxCCData();
		}
//				INTRAINFOR_SYNC_control
		else if (output.frame_control.frame_type == 0x04)
		{
			memcpy(&output.Intrainfor_Sync_frame, &readPLBuf.recvData[0], sizeof(INTRAINFOR_SYNC));//
			MAC_INTRAINFORSYNC_RxCCData();
		}
		else if (output.frame_control.frame_type == 0x05)
		{
			memcpy(&output.STAT_CONF_frame, &readPLBuf.recvData[0], sizeof(STAT_CONF));//状态确认帧解析
			MAC_STATECONFIRM_RxCCData();
		}
		else if (output.frame_control.frame_type == 0x06)
		{
			memcpy(&output.State_Conf_Back_frame, &readPLBuf.recvData[0], sizeof(STATE_CONF_BACK));//状态确认帧解析
			MAC_STATECONFBACK_RxCCData();
		}
		else if (output.frame_control.frame_type == 28)
		{
			memcpy(&output.FIXEDDATA_frame, &readPLBuf.recvData[0], sizeof(FIXED_DATA_FRAME));//状态确认帧解析
			MAC_FIXEDDATAFRAME_RxCCData();
		}
		else if (output.frame_control.frame_type == 20)
		{
			memcpy(&output.BEACON_frame, &readPLBuf.recvData[0], sizeof(BEACON_FRAME));//状态确认帧解析
			MAC_BEACONFRAME_RxCCData();
		}
		else if (output.frame_control.frame_type == 21)
		{
			test_Delayedentry ++;
			memcpy(&output.Delayedentry_frame, &readPLBuf.recvData[0], sizeof(Delayed_Entry_FRAME));
			MAC_Delayedentry_RxCCData();
		}
		else if (output.frame_control.frame_type == 24)
		{
			test_Delayedjoin ++;
			memcpy(&output.Delayedjoin_frame, &readPLBuf.recvData[0], sizeof(Delayed_join_FRAME));
			MAC_Delayedjoin_RxCCData();
		}


		else if ((output.frame_control.frame_type == 23)&&(my_node_para.my_node_state == DT_state)&&(my_node_para.my_node_role == MN_Node))
		{
			CHCTRL_RX_cnt = CHCTRL_RX_cnt + 1;
			memcpy(&output.CH_con_frame, &readPLBuf.recvData[0], sizeof(CHCTROL_FRAME));//状态确认帧解析
			MAC_CHCONFRAME_RxCCData();
		}
		else if (output.frame_control.frame_type == 27)
		{
			DATA_RX_cnt = DATA_RX_cnt + 1;
			memcpy(&output.DATA_moni_frame, &readPLBuf.recvData[0], sizeof(DATA_FRAME_moni));//状态确认帧解析
			MAC_DATACTRLFRAME_RxCCData();
		}
		else if ((output.frame_control.frame_type == 29)&&(my_node_para.my_node_state == DT_state))
		{
			ceshi_DATA_rx_cnt = ceshi_DATA_rx_cnt + 1;
		}

		else if ((output.frame_control.frame_type == 50) && (readPLBuf.crcflag == 0))
		{
		    g_u32RrmRxProc++;
			recv_len = output.data_length >>2;
			for (u32i=0;u32i <recv_len;u32i++)
			{
				//u32tempvalue = SP_Htonl(readPLBuf.recvData[u32i]);
				u32tempvalue = readPLBuf.recvData[u32i];
				memcpy(&g_au8Rrmdata[u16loop],&u32tempvalue,4);
				u16loop +=4;
			}
			RRM_MsgProcMain(O_MACRRM_RES_SIGNAL_IND,0,&g_au8Rrmdata[1]);
		}

	}
    #if 1
	else if ((output.rx_rate == RATE_250K)||(output.rx_rate == RATE_500K)||(output.rx_rate == RATE_2M)||(output.rx_rate == RATE_5M))
	{
        if (readPLBuf.crcflag == 0)
        {
            //f32ber = rand()%1000;
            //if(f32ber<500)
            {
                //readPLBuf.crcflag = 1;
            }
        }
		memcpy(&output.frame_control, &readPLBuf.recvData[0], sizeof(Control_Frame_Header));
		if ((output.frame_control.frame_type == 50) &&(0 == RxDataFlag)&& (readPLBuf.crcflag == 0))
		{
		    g_u32RrmRxProc1++;
			recv_len = output.data_length >>2;
			for (u32i=0;u32i <recv_len;u32i++)
			{
				//u32tempvalue = SP_Htonl(readPLBuf.recvData[u32i]);
				u32tempvalue = readPLBuf.recvData[u32i];
				memcpy(&g_au8Rrmdata[u16loop],&u32tempvalue,4);
				u16loop +=4;
			}
			RRM_MsgProcMain(O_MACRRM_RES_SIGNAL_IND,0,&g_au8Rrmdata[1]);
			return;
		}			
		//数据帧
		data_frame_flag = 1;
		if (readPLBuf.crcflag == 0)
		{
            g_u32RxPLdataNum++;
			recv_len = output.data_length >>2;
			for (u32i=0;u32i <recv_len;u32i++)
			{
				//u32tempvalue = SP_Htonl(readPLBuf.recvData[u32i]);
				u32tempvalue = readPLBuf.recvData[u32i];
				memcpy(&g_au8Rrmdata[u16loop],&u32tempvalue,4);
				u16loop +=4;
			}
		    s32Ret = MAC_RxParseServiceDataPDU(ENUM_PCH_TYPE_DPCH,g_au8Rrmdata, output.rx_slot_number,output.rx_rate);

		}
        else
        {
            //s32Ret = MAC_RxProcCrcErrorServiceDataPDU(ENUM_PCH_TYPE_DPCH,g_au8Rrmdata, output.rx_slot_number,output.rx_rate);
        }

	}
    #endif
	//else
	//{
	//	data_frame_flag = 2;
	//}

}


int MAC_Hello_RxCCData()
{
    int chazhi0 = 0;
    int chazhi1 = 0;
    int chazhislot = 0;
    int j;
    u8 sender_id = output.hello_frame.src_node_id;
    u8 cluster_head = output.hello_frame.cluster_head;
    u16 sender_lifetime = output.hello_frame.lifetime;
    u8 SNR = output.rx_snr;
    hello_flag_cny[hello_flag] = sender_lifetime;
    hello_flag_cnt[hello_flag] = output.timestamp.slot_number;

    if (my_node_para.my_node_state == SCAN_state)
    {
    	hello_flag = hello_flag + 1;
        //AOM_DebugInfo("[HELLO] SCAN state: Adopting sender %02X as cluster head\n", sender_id);


        my_node_para.my_node_state = Election_state;
        my_node_para.my_node_role = MN_Node;
        my_node_para.spd_lvl = RATE_250K;
        my_node_para.cas = 1;
        my_node_para.tx_pwr = 1;
        my_node_para.ch = 1;
        my_node_para.par_id = sender_id;
        //AOM_DebugInfo("[HELLO] sender_lifetime %d\n", sender_lifetime);

		chazhi0 = (output.timestamp.slot_number - output.rx_slot_number) * 128000;
        chazhi1 = 64000 - output.rx_slot_offset + chazhi0 + output.guding_offset ;
        if(chazhi1 >= 0)
        {
        	chazhislot = chazhi1 / 128000;
        	sender_lifetime = sender_lifetime + chazhislot + 1;
        }
        else if(chazhi1 < 0)
        {
        	chazhi0 = chazhi0 - 1;
        	chazhi1 = 128000 - chazhi1;
        }


        my_node_para.par_id_lifetime = sender_lifetime;
        my_node_para.sync_time = 1350 - sender_lifetime;
        //AOM_DebugInfo("[HELLO] my_node_para.sync_time %d\n",my_node_para.sync_time);
        my_node_para.sync_valid = 1;       
        for (j = 0; j < 4; j++) 
        {
            my_node_para.tx2_slot[j] = output.hello_frame.tx2_slot[j];
        }        
   
        add_neighbor(sender_id, B_ASYM, SNR);
        add_or_update_cluster_head(sender_id, cluster_head, SNR, sender_lifetime, my_node_para.sync_time);
    }
    else if (my_node_para.my_node_state == Election_state) 
    {

        if (my_node_para.my_node_role == CH_Node) 
        {
        	hello_flag = hello_flag + 1;
            u8 new_cluster_head = elect_cluster_head(sender_id, my_node_para.my_node_id, 
                                                   sender_lifetime, my_time_para.slot_number);
            //AOM_DebugInfo("[HELLO] ELECTION state: new_cluster_head =  %02X\n", new_cluster_head);
            
            if (new_cluster_head != my_node_para.par_id) 
            {
                //AOM_DebugInfo("[HELLO] Changing cluster head from %02X to %02X\n",my_node_para.par_id, new_cluster_head);
        		chazhi0 = (output.timestamp.slot_number - output.rx_slot_number) * 128000;
                chazhi1 = 64000 - output.rx_slot_offset + chazhi0 + output.guding_offset ;
                if(chazhi1 >= 0)
                {
                	chazhislot = chazhi1 / 128000;
                	sender_lifetime = sender_lifetime + chazhislot + 1;
                }
                else if(chazhi1 < 0)
                {
                	chazhi0 = chazhi0 - 1;
                	chazhi1 = 128000 - chazhi1;
                }
                
                my_node_para.par_id = new_cluster_head;
                my_node_para.sync_time = 1350 - sender_lifetime;
                //AOM_DebugInfo("[HELLO] my_node_para.sync_time %d\n",my_node_para.sync_time);
                my_node_para.sync_valid = 1;
                my_node_para.my_node_role = MN_Node;  
            } 
            else 
            {
                
                //AOM_DebugInfo("[HELLO] CH_Node Cluster head unchanged: %02X", my_node_para.par_id);
            }
        }
        else if (my_node_para.my_node_role == MN_Node) 
        {
        	hello_flag = hello_flag + 1;
            u8 new_cluster_head = elect_cluster_head(sender_id, my_node_para.par_id, 
                                                   sender_lifetime, my_node_para.par_id_lifetime);
            
            if (new_cluster_head != my_node_para.par_id) 
            {
            	hello_flag = 99;
                //AOM_DebugInfo("[HELLO] Changing cluster head from %02X to %02X",my_node_para.par_id, new_cluster_head);
        		chazhi0 = (output.timestamp.slot_number - output.rx_slot_number) * 128000;
                chazhi1 = 64000 - output.rx_slot_offset + chazhi0 + output.guding_offset ;
                if(chazhi1 >= 0)
                {
                	chazhislot = chazhi1 / 128000;
                	sender_lifetime = sender_lifetime + chazhislot + 1;
                }
                else if(chazhi1 < 0)
                {
                	chazhi0 = chazhi0 - 1;
                	chazhi1 = 128000 - chazhi1;
                }
                
                my_node_para.par_id = new_cluster_head;
                my_node_para.sync_time = 1350 - sender_lifetime;
                //AOM_DebugInfo("[HELLO] my_node_para.sync_time %d\n",my_node_para.sync_time);
                my_node_para.sync_valid = 1;
            }
            else
            {
                
                //AOM_DebugInfo("[HELLO] MN_Node Cluster head unchanged: %02X", my_node_para.par_id);
            }
        }


        add_neighbor(sender_id, B_ASYM, SNR);
        add_or_update_cluster_head(sender_id, cluster_head, SNR, sender_lifetime, my_node_para.sync_time);
    }
    else if(my_node_para.my_node_role == IS_Node)
    {
    
    	my_node_para.my_node_state = Election_state;
    	my_node_para.my_node_role = MN_Node;
    	my_node_para.par_id = sender_id;

		chazhi0 = (output.timestamp.slot_number - output.rx_slot_number) * 128000;
        chazhi1 = 64000 - output.rx_slot_offset + chazhi0 + output.guding_offset ;
        if(chazhi1 >= 0)
        {
        	chazhislot = chazhi1 / 128000;
        	sender_lifetime = sender_lifetime + chazhislot + 1;
        }
        else if(chazhi1 < 0)
        {
        	chazhi0 = chazhi0 - 1;
        	chazhi1 = 128000 - chazhi1;
        }


        my_node_para.par_id_lifetime = sender_lifetime;
        my_node_para.sync_time = 1350 - sender_lifetime;
        //AOM_DebugInfo("[HELLO] my_node_para.sync_time %d\n",my_node_para.sync_time);
        my_node_para.sync_valid = 1;
        for (j = 0; j < 4; j++) {
            my_node_para.tx2_slot[j] = output.hello_frame.tx2_slot[j];
        }

        add_neighbor(sender_id, B_ASYM, SNR);
        add_or_update_cluster_head(sender_id, cluster_head, SNR, sender_lifetime, my_node_para.sync_time);
		RTT_time.superframe_number = 0;
		RTT_time.slot_number = 603;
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
    else
    {
    	
    }
    return KOS_SUCCESS; 
}

int MAC_Helloback_RxCCData() 
{
	int j;
    u8 sender_id = output.hello_backframe.src_node_id;
    u8 cluster_head = output.hello_backframe.cluster_head;
    u8 SNR = output.rx_snr;
    //AOM_DebugInfo("[Helloback] Cluster : %02X\n", output.hello_backframe.cluster_head);
    
    if (output.hello_backframe.cluster_head == my_node_para.my_node_id && 
        my_node_para.my_node_role == CH_Node) 
    {
    	hello_back_flag = hello_back_flag + 1;
        T1(&output,output.rx_slot_offset,sender_id);
        
        
        add_neighbor(sender_id, SYM, SNR);
        for (j = 0; j < (MAX_ADJACENT_CLUSTERS - 1); j++)
        {
            GatherNeighborClusters(sender_id, 
                                  output.hello_backframe.N_CH[j].head_id,
                                  output.hello_backframe.N_CH[j].hop_count);
        }
    }
    else if (output.hello_backframe.cluster_head == my_node_para.par_id && 
             my_node_para.my_node_role == MN_Node) 
    {
        
    	hello_back_flag = hello_back_flag + 1;
        add_neighbor(sender_id, B_ASYM, SNR);
    }
    else if (output.hello_backframe.cluster_head != my_node_para.par_id && 
             my_node_para.my_node_role == MN_Node)
    {
    	hello_back_flag = hello_back_flag + 1;
        add_neighbor(sender_id, B_ASYM, SNR);
        add_or_update_cluster_head(sender_id, cluster_head, SNR, 0, 0);
    }
    else if (output.hello_backframe.cluster_head != my_node_para.par_id && 
             my_node_para.my_node_role == IS_Node)
    {
    	hello_back_flag = hello_back_flag + 1;
        my_node_para.my_node_state = IS_state;
        my_node_para.my_node_role = MN_Node;
        my_node_para.spd_lvl = RATE_250K;
        my_node_para.cas = 1;
        my_node_para.tx_pwr = 1;
        my_node_para.ch = 1;
        my_node_para.par_id = cluster_head;
        
        RTT_time.superframe_number = output.hello_backframe.superframe_number;
        RTT_time.slot_number = output.hello_backframe.slot_number + 2;
        
        if (RTT_time.slot_number > 100)
        {
            RTT_time.slot_number %= 100;
            RTT_time.superframe_number++;
            
            if (RTT_time.superframe_number > 3)
            {
                my_node_para.my_node_state = IS2_state;
            }
        }
    }
    else if (my_node_para.my_node_role == UK_Node && 
             my_node_para.my_node_state == SCAN_state)
    {
        
    	hello_back_flag = hello_back_flag + 1;
    }
    else
    {
        // 其他未处理情况的日志记录
        //AOM_DebugInfo("[HELLO_BACK] Unhandled case: src=%02X, my_role=%d",sender_id, my_node_para.my_node_role);
    }

    return KOS_SUCCESS; // 返回处理结果
}




//ControlFrame_and_para *input
int MAC_INTRASYNC_RxCCData()
{
	double cycle_number;
	double cycle_time_offset;
	int slot_time_offset;
	double time_offset;
	double T1_offset;
	double T3_offset;
	double T0_time;
	double T1_time;
	double T2_time;
	double T3_time;
	int slot_time;
	double T1_guding = 0;
	double T3_guding = 0;
	double timedelay = 0;
	int i;

    u8 sender_id = output.Intra_SyncFrame.src_node_id;
    u8 SNR = output.rx_snr;
	
	if((MAC_INTRASYNC_RxCCData_first_flag == 0)&&(output.Intra_SyncFrame.src_node_id == my_node_para.par_id))
	{	
		SYNC_flag = SYNC_flag + 1;
		
		for (i = 0; i < 4; i++) 
		{
			if(output.Intra_SyncFrame.MN_T1[i].RTT_node_id == my_node_para.my_node_id)
			{

				RTT_T1.superframe_number = 0;
				RTT_T1.slot_number = output.Intra_SyncFrame.MN_T1[i].T1_slot;
				RTT_T1.time_offset = output.Intra_SyncFrame.MN_T1[i].T1_time_offset;
				RTT_T1.frehop_num = output.Intra_SyncFrame.MN_T1[i].T1_frehop_num;
		        //AOM_DebugInfo("[INTRASYNC] T1_slot = %d, T1_time_offset = %d\n",output.Intra_SyncFrame.MN_T1[i].T1_slot, output.Intra_SyncFrame.MN_T1[i].T1_time_offset);
				
				
				RTT_T2.superframe_number = 0;
				RTT_T2.slot_number = output.Intra_SyncFrame.slot_number;
		        //AOM_DebugInfo("[INTRASYNC] RTT_T2.slot_number = %d\n",RTT_T2.slot_number);
				
				
				RTT_T3.superframe_number = output.rx_super_number;
				RTT_T3.slot_number = output.rx_slot_number;
				RTT_T3.time_offset = output.rx_slot_offset;
				RTT_T3.frehop_num = output.frehop_num;
		        //AOM_DebugInfo("[INTRASYNC] RTT_T3.slot_number = %d\n",RTT_T3.slot_number);
				
				
				RTT_T1_time_offset = (int32_t)(RTT_T1.time_offset);
				RTT_T3_time_offset = (int32_t)(RTT_T3.time_offset);

				
				T1_offset = RTT_T1_time_offset * 7.8125;//ns
				T3_offset = RTT_T3_time_offset * 7.8125;//ns
			    //AOM_DebugInfo("[INTRASYNC] T1_offset = %f\n",T1_offset);
			    //AOM_DebugInfo("[INTRASYNC] T3_offset = %f\n",T3_offset);
				T0_time = RTT_T0.slot_number * 1000000;//ns
				T1_time = RTT_T1.slot_number * 1000000 + T1_offset;
				T2_time = RTT_T2.slot_number * 1000000;
				T3_time = RTT_T3.slot_number * 1000000 + T3_offset;
				
				T1_guding = (RTT_T1.frehop_num*12800 + 9900) * 7.8125;
				T3_guding = output.guding_offset * 7.8125;
				
//				time_offset = (T1_time - T3_time - T0_time + T2_time) / 2;//ns
//				timedelay = ((T1_time - T0_time - guding) + (T3_time - T2_time - guding)) / 2;
				time_offset = ((T1_time - T0_time - T1_guding) - (T3_time  - T2_time - T3_guding)) / 2;//ns
				timedelay = ((T1_time - T0_time - T1_guding) + (T3_time - T2_time - T3_guding)) / 2;
				if(timedelay > 0)
				{
					my_node_para.delayof_parid = my_round(timedelay / 7.8125);
					first_timedelay = my_node_para.delayof_parid;
					//my_node_para.delayof_parid = 0;
					my_node_para.delayof_parid1 = my_node_para.delayof_parid;

				}
				else
				{
					my_node_para.delayof_parid = my_round(timedelay / 7.8125);
					first_timedelay = my_node_para.delayof_parid;
					//my_node_para.delayof_parid = 0;
					my_node_para.delayof_parid1 = my_node_para.delayof_parid;

				}

				//AOM_DebugInfo("[INTRASYNC] time_offset = %f\n",time_offset);
				slot_time_offset = time_offset / 1000000;
				cycle_time_offset = fmod(time_offset ,1000000.0);//ns
				
				slot_time = my_time_para.slot_number + 1 + slot_time_offset;
		        //AOM_DebugInfo("[INTRASYNC] slot_time_offset = %d\n",slot_time_offset);
		        //AOM_DebugInfo("[INTRASYNC] cycle_time_offset = %f\n",cycle_time_offset);
		        //AOM_DebugInfo("[INTRASYNC] slot_time = %d\n",slot_time);
				
				if(cycle_time_offset > 0)
				{
					cycle_number = my_round(cycle_time_offset / 7.8125);
				}
				else if(cycle_time_offset <0)
				{
					cycle_number = my_round(cycle_time_offset / 7.8125);
					slot_time = slot_time - 1;
					cycle_number = 128000 + cycle_number;
				}
				else
				{
	
				}
				RTT_time.superframe_number = 0;
				RTT_time.slot_number = slot_time;
				RTT_time.time_offset = cycle_number;
				jiluRTT_time.slot_number = RTT_time.slot_number;
				jiluRTT_time.time_offset = RTT_time.time_offset;

				if(RTT_time.slot_number < 10000)
				{
					RTT_time.flag = 2;
					zzw_time_sys_complete_flag = 1;
				}
				else
				{
					RTT_time.flag = 0;//无效
				}
				slotCalib(RTT_time.slot_number, RTT_time.superframe_number,RTT_time.time_offset);
//				change_time(0x03);
			   add_neighbor(sender_id,SYM,SNR);
			   my_node_para.my_node_state = IS2_state;
			   MAC_INTRASYNC_RxCCData_first_flag = 1;
				
			   return 1;
			}
			else
			{
				
				
			}
	
		}

		return 0;
	}
	else
	{
		return 0;
	}
}

int MAC_INTRAINFORSYNC_RxCCData()
{
	int i;
	int j;
    u8 sender_id = output.Intrainfor_Sync_frame.src_node_id;
    u8 dester_id = output.Intrainfor_Sync_frame.dest_node_id;
    u8 cluster_head = output.Intrainfor_Sync_frame.cluster_head;
    u8 SNR = output.rx_snr;
	
    
    
	if(sender_id == my_node_para.par_id)
	{	
		INFORSYNC_flag = INFORSYNC_flag + 1;
		if(MAC_INTRAINFORSYNC_RxCCData_first_flag[dester_id] == 0)
		{
			MAC_INTRAINFORSYNC_RxCCData_first_flag[dester_id] = 1;
		

			for (i = 0; i < 5; i++) 
			{
				if(output.Intrainfor_Sync_frame.neighber_route[i].dest_id != 0)
				{

					add_route(output.Intrainfor_Sync_frame.neighber_route[i].dest_id,
							output.Intrainfor_Sync_frame.src_node_id,
							output.Intrainfor_Sync_frame.neighber_route[i].seq_num,
							output.Intrainfor_Sync_frame.neighber_route[i].hop_count + routing_table.entries[my_node_para.par_id-1].hop_count);
					
				}
				else
				{
					
				}

			}
			for (j = 0; j < 2; j++) 
			{
				if(output.Intrainfor_Sync_frame.NC_infor[j].cluster_head_id != 0)
				{

					if((find_cluster_entry(output.Intrainfor_Sync_frame.NC_infor[j].cluster_head_id) == 1)
							&&(my_node_para.my_node_id == output.Intrainfor_Sync_frame.NC_infor[j].GW_node_id))
					{
						my_node_para.GW_Node_of_CH = output.Intrainfor_Sync_frame.NC_infor[j].cluster_head_id;
						my_node_para.my_node_role = GW_Node;
					}
					
				}
				else
				{
					
				}

			}
			return 1;
		}
		else
		{
			return 0;
		}
	}
	else
	{
		INFORSYNC_flag = INFORSYNC_flag + 1;
		return 0;
	}
}

/*
 * ******************************
 * CREATE:zhao，状态确认帧解析
 * ******************************
 */
int MAC_STATECONFIRM_RxCCData()
{
	int i ;
	// 1. 提取关键信息
	u8 sender_id = output.STAT_CONF_frame.src_node_id;
	u8 dester_id = output.STAT_CONF_frame.dest_node_id;
	u8 cluster_head = output.STAT_CONF_frame.cluster_head;
	u8 SNR = output.rx_snr;
	//AOM_DebugInfo("STATECONFIRM: sender_id = %d\n", sender_id);
	if(sender_id == my_node_para.par_id)
	{	
		STATECONFIRM = STATECONFIRM + 1;
		//AOM_DebugInfo("STATECONFIRM: MAC_STATECONFIRM_first_flag[dester_id] = %d\n", MAC_STATECONFIRM_first_flag[dester_id]);
		if(MAC_STATECONFIRM_first_flag[dester_id] == 0)
		{
			MAC_STATECONFIRM_first_flag[dester_id] = 1;
		

			for (i = 0; i < 10; i++) 
			{
				//AOM_DebugInfo("STATECONFIRM: output.STAT_CONF_frame.resource_allo[i].MN_id = %d\n", output.STAT_CONF_frame.resource_allo[i].MN_id);
				if(output.STAT_CONF_frame.resource_allo[i].MN_id == my_node_para.my_node_id)
				{
					my_node_para.allocated_slot = output.STAT_CONF_frame.resource_allo[i].allocated_slot;
					//AOM_DebugInfo("STATECONFIRM: my_node_para.allocated_slot = %d\n", my_node_para.allocated_slot);
				}
			}
		}
	}
	else
	{
		STATECONFIRM = STATECONFIRM + 1;
	}
	return 1;
}

int MAC_STATECONFBACK_RxCCData()
{
	// 1. 提取关键信息
	u8 sender_id = output.State_Conf_Back_frame.src_node_id;
	u8 dester_id = output.State_Conf_Back_frame.dest_node_id;
	u8 cluster_head = output.State_Conf_Back_frame.cluster_head;
	u8 SNR = output.rx_snr;
	int i ;
	if((cluster_head == my_node_para.par_id)&&(my_node_para.my_node_role == CH_Node))
	{	
		STATECONFBACK = STATECONFBACK + 1;
		//AOM_DebugInfo("TATECONFBACK: routing_table.entries[sender_id - 1].is_valid  = %d\n", routing_table.entries[sender_id - 1].is_valid );
		if(output.State_Conf_Back_frame.back_sure == 1)
		{
		    for (i = 0; i < 50; i++)
		     {
		         RoutingEntry* entry = &routing_table.entries[i];
		         if( (entry->dest_id == sender_id)&&(entry->is_valid == 1))
		         {
					 entry->back_sure = output.State_Conf_Back_frame.back_sure;
		         }
		     }

			//AOM_DebugInfo("TATECONFBACK: routing_table.entries[sender_id - 1].back_sure  = %d\n", routing_table.entries[sender_id - 1].back_sure );
//			ch_time_table.source_node_id = sender_id;
//			ch_time_table.delayofnode = output.State_Conf_Back_frame.timedelay_src;

			ch_time_table1.delayofnode[ch_time_table1.node_num].delayofnode = output.State_Conf_Back_frame.timedelay_src;
			ch_time_table1.delayofnode[ch_time_table1.node_num].source_node_id = sender_id;
                        ch_time_table1.delayofnode[ch_time_table1.node_num].valid = 1;
                        ch_time_table1.node_num = ch_time_table1.node_num + 1;
		}
	}
	else
	{
		STATECONFBACK = STATECONFBACK + 1;
	}
}

int MAC_FIXEDDATAFRAME_RxCCData()
{
	// 1. 提取关键信息
	u8 sender_id = output.FIXEDDATA_frame.src_node_id;
	u8 dester_id = output.FIXEDDATA_frame.dest_node_id;
	u8 SNR = output.rx_snr;
	u32 crc_jiaoyan = 0x01111111;
	u32 crc = output.FIXEDDATA_frame.crc;
	int i;
	FIXED_DATA_RX_CNT = FIXED_DATA_RX_CNT + 1;
	if ((my_node_para.my_node_role == CH_Node)&&(output.crcflag == 0))
	{
		if(output.FIXEDDATA_frame.quitnet_flag == 1)
		{
			//主节点收到子节点的退网申请，进行处理。
//			delete_route(sender_id);
		}
		else
		{
			
		}
		
//		for (i = 0; i < 3; i++)
//		{
//			//AOM_DebugInfo("updata T1:CH_RTT_T1.neighber_cnt=%d\n",CH_RTT_T1.neighber_cnt);
//			if((CH_RTT_T3.CENTER_RTT_T1[i].node_id == sender_id)&&(CH_RTT_T3.CENTER_RTT_T1[i].valid == 1))
//			{
//				CH_RTT_T3.CENTER_RTT_T1[i].node_id = 0;
//				CH_RTT_T3.CENTER_RTT_T1[i].valid = 0;
//				CH_RTT_T3.CENTER_RTT_T1[i].superframe_number = 0;
//				CH_RTT_T3.CENTER_RTT_T1[i].slot_number = 0;
//				CH_RTT_T3.CENTER_RTT_T1[i].time_offset = 0;
//				CH_RTT_T3.CENTER_RTT_T1[i].frehop_num = 0;
//				CH_RTT_T3.CENTER_RTT_T1[i].lifetime = 0;
//				CH_RTT_T3.neighber_cnt --;
//			}
//		}
		
		for (i = 0; i < 4; i++)
		{
		  if(ch_time_table1.delayofnode[i].source_node_id == sender_id)
		  {
			ch_time_table1.delayofnode[i].delayofnode = output.FIXEDDATA_frame.timedelay_src;
			return 1;
		  }
		}
		if(ch_time_table1.node_num < 5)
		{
			ch_time_table1.delayofnode[ch_time_table1.node_num].delayofnode = output.FIXEDDATA_frame.timedelay_src;
			ch_time_table1.delayofnode[ch_time_table1.node_num].source_node_id = sender_id;
			ch_time_table1.delayofnode[ch_time_table1.node_num].valid = 1;
			ch_time_table1.node_num = ch_time_table1.node_num + 1;
			test_ch_time_table1_num = ch_time_table1.node_num;
			return 1;
		}

		
	}
	else if((my_node_para.my_node_role == CH_Node)&&(output.crcflag == 0)&&(my_node_para.quit_flag == 1))
	{
		//已经申请退网的主节点收到二级节点发来的帧，就可以安心初始化或者关机了。
		//my_node_para.my_node_role = MN_Node;
		my_node_para.quit_flag = 0;
		zzw_init();
		XGpioPs_WritePin(&Gpio, EMIO5_SLOTMODE1, 1);//时隙模式1
		XGpioPs_WritePin(&Gpio, EMIO6_SLOTMODE2, 0);
		g_SlotMode = 1;//时隙模式1

		XGpioPs_WritePin(&Gpio, EMIO2_SYNCSTATUS, 0x0);//握手后全部拉低
		XGpioPs_WritePin(&Gpio, EMIO3_TIMEBASE, 0x0);
		
//		XGpioPs_WritePin(&Gpio, EMIO11_NODESTATE, 0x0);//状态
//		XGpioPs_WritePin(&Gpio, EMIO12_NODEROLE, 0x0);
		return 1;
	}
	else
	{
		err_ruwangframe_cnt5 ++;
		return 1;
	}
        
        
}

int MAC_BEACONFRAME_RxCCData()
{
	
//	u8 sender_id = output.BEACON_frame.src_node_id;
//	u8 dester_id = output.BEACON_frame.dest_node_id;
	u8 SNR = output.rx_snr;
	double cycle_number;
	double cycle_time_offset;
	int slot_time_offset;
	double time_offset;
	double T1_offset;
	double T3_offset;
	double T0_time;
	double T1_time;
	double T2_time;
	double T3_time;
	int slot_time;
	int super_time;
	int number_of_super;
	double guding = 0;
	double timedelay = 0;
	u32 crc_jiaoyan = 0x01111111;
	u32 crc = output.BEACON_frame.crc;
	

	BACON_RX_cnt = BACON_RX_cnt + 1;
	if((NET_RTT_T0.flag == 1)&&(output.crcflag == 0))
	{
		NET_RTT_T0.flag = 0;
		
		NET_RTT_T1.superframe_number = output.rx_super_number;
		NET_RTT_T1.slot_number = output.BEACON_frame.T1_slot_number;
		NET_RTT_T1.time_offset = output.BEACON_frame.T1_time_offset;
	    //AOM_DebugInfo("[BEACONFRAME] T1_slot = %d, T1_time_offset = %d\n",output.BEACON_frame.T1_slot_number, output.BEACON_frame.T1_time_offset);
	    
	    NET_RTT_T2.superframe_number = output.BEACON_frame.T2_superframe_number;
	    NET_RTT_T2.slot_number = output.BEACON_frame.T2_slot_number;
		//AOM_DebugInfo("[BEACONFRAME] RTT_T2.slot_number = %d\n",output.BEACON_frame.T2_slot_number);
		
		NET_RTT_T3.superframe_number = output.rx_super_number;
		NET_RTT_T3.slot_number = output.rx_slot_number;
		NET_RTT_T3.time_offset = output.rx_slot_offset;
	    //AOM_DebugInfo("[BEACONFRAME] RTT_T3.slot_number = %d\n",output.rx_slot_number);
		if((NET_RTT_T0.superframe_number == NET_RTT_T1.superframe_number)
			&&(NET_RTT_T2.superframe_number == NET_RTT_T3.superframe_number))
		{
			RTT_T1_time_offset = (int32_t)(NET_RTT_T1.time_offset);
			RTT_T3_time_offset = (int32_t)(NET_RTT_T3.time_offset);

			T1_offset = RTT_T1_time_offset * 7.8125;//ns
			T3_offset = RTT_T3_time_offset * 7.8125;//ns
			//AOM_DebugInfo("[BEACONFRAME] T1_offset = %f\n",T1_offset);
			//AOM_DebugInfo("[BEACONFRAME] T3_offset = %f\n",T3_offset);
			T0_time = NET_RTT_T0.superframe_number * 200 * 1000000 + NET_RTT_T0.slot_number * 1000000;//ns
			T1_time = NET_RTT_T1.superframe_number * 200 * 1000000 + NET_RTT_T1.slot_number * 1000000 + T1_offset;
			T2_time = NET_RTT_T2.superframe_number * 200 * 1000000 + NET_RTT_T2.slot_number * 1000000;
			T3_time = NET_RTT_T3.superframe_number * 200 * 1000000 + NET_RTT_T3.slot_number * 1000000 + T3_offset;
			time_offset = (T1_time - T3_time - T0_time + T2_time) / 2;//ns

			guding = output.guding_offset * 7.8125;
			timedelay = ((T1_time - T0_time - guding) + (T3_time - T2_time - guding)) / 2;
			if(timedelay > 0)
			{
				my_node_para.delayof_parid = my_round(timedelay / 7.8125);
			}
			else
			{
				my_node_para.delayof_parid = my_round(timedelay / 7.8125);
			}

			if(pingjuntime == 0)
			{
				pingjuntime = my_node_para.delayof_parid;
			}
			else
			{
				pingjuntime = (pingjuntime + my_node_para.delayof_parid)/2;
			}


			slot_time_offset = time_offset / 1000000;
			cycle_time_offset = fmod(time_offset ,1000000.0);//ns
			slot_time = my_time_para.slot_number + 1 + slot_time_offset;
			//AOM_DebugInfo("[BEACONFRAME] time_offset = %f\n", time_offset);
			//AOM_DebugInfo("[BEACONFRAME] slot_time_offset = %d\n",slot_time_offset);
			//AOM_DebugInfo("[BEACONFRAME] cycle_time_offset = %f\n",cycle_time_offset);
			//AOM_DebugInfo("[BEACONFRAME] slot_time = %d\n",slot_time);

			if(cycle_time_offset > 0)
			{
				cycle_number = my_round(cycle_time_offset / 7.8125);
			}
			else if(cycle_time_offset <0)
			{
				cycle_number = my_round(cycle_time_offset / 7.8125);
				slot_time = slot_time - 1;
				cycle_number = 128000 + cycle_number;
			}
			else
			{

			}

			if(slot_time < 0)
			{
				number_of_super = slot_time / 200;
				super_time = my_time_para.superframe_number + number_of_super;
				slot_time = 199 + slot_time;
				if(super_time < 0)
				{
					super_time = 5 + super_time;
				}
			}
			else if(slot_time > 199)
			{
				number_of_super = slot_time / 200;
				super_time = my_time_para.superframe_number + number_of_super;
				slot_time = slot_time % 200;
				if(super_time > 4)
				{
					super_time = super_time % 5;

				}
			}
			else
			{
				super_time = my_time_para.superframe_number;
			}


			RTT_time.superframe_number = super_time;
			RTT_time.slot_number = slot_time;
			RTT_time.time_offset = cycle_number;

			slotCalib(RTT_time.slot_number, RTT_time.superframe_number,RTT_time.time_offset);
			if(RTT_time.slot_number > 5)
			{
				ceshi1 = 1;
			}
		}
		else
		{
			
		}
	}
	else
	{
		//cuozhen
		NET_RTT_T0.flag = 0;
		err_ruwangframe_cnt5 ++;
	}
	return 1;
}


int MAC_DATACTRLFRAME_RxCCData()
{
	// 1. 提取关键信息
	u8 sender_id = output.DATA_moni_frame.src_node_id;
	u8 dester_id = output.DATA_moni_frame.dest_node_id;
	u8 SNR = output.rx_snr;
	u32 crc_jiaoyan = 0x01111111;
	u32 crc = output.DATA_moni_frame.crc;

    if ((my_node_para.my_node_role == CH_Node)&&(output.crcflag == 0))
    {
    	if(retimerepay_cnt<100)
    	{
    		retimerepay[retimerepay_cnt] = output.rx_retime_offset;
    		slot[retimerepay_cnt] = output.timestamp.slot_number;
    		superslot[retimerepay_cnt] = output.timestamp.superframe_number;
    		retimerepay_cnt ++;
    	}
        T2(&output,output.rx_retime_offset,sender_id);
//        ch_time_table1.source_node_id = sender_id;
//        ch_time_table1.delayofnode = output.DATA_moni_frame.timedelay_src;

    }
    else
    {
    	err_frame_cnt ++;
    }
    return 1;
}

int MAC_CHCONFRAME_RxCCData()
{

//	u8 sender_id = output.CH_con_frame.src_node_id;
//	u8 dester_id = output.FIXEDDATA_frame.dest_node_id;
	u8 SNR = output.rx_snr;
	double cycle_number;
	double cycle_time_offset;
	int slot_time_offset;
	double time_offset;
	double T1_offset;
	double T3_offset;
	double T0_time;
	double T1_time;
	double T2_time;
	double T3_time;
	int slot_time;
	int super_time;
	int number_of_super;
	double guding = 0;
	double timedelay = 0;
	signed char s;
	u32 crc_jiaoyan = 0x01111111;
	u32 crc = output.CH_con_frame.crc;
    int i;

    
	s = (signed char)output.rx_retime_offset;
	CHCON = CHCON + 1;
	if((chNET_RTT_T0.flag == 1)&&(output.crcflag == 0))
	{
		chNET_RTT_T0.flag = 0;
        for (i = 0; i < 4; i++)
        {
			if(output.CH_con_frame.CHCT_T1node_time[i].T1_node_id == my_node_para.my_node_id)
			{
				chNET_RTT_T1.superframe_number = output.CH_con_frame.CHCT_T1node_time[i].T1_superframe_number;
				chNET_RTT_T1.slot_number = output.CH_con_frame.CHCT_T1node_time[i].T1_slot_number;
				chNET_RTT_T1.time_offset = output.CH_con_frame.CHCT_T1node_time[i].T1_time_offset;
				shengji_flag = output.CH_con_frame.CHCT_T1node_time[i].shengji;
			}

			
        }

        if((shengji_flag == 201)&&(my_node_para.my_node_role == MN_Node) && (my_node_para.par_id_2_flag == 0))
        {
        	//普通节点更换簇首
        	my_node_para.par_id = my_node_para.par_id_2;

        }
        else if((shengji_flag == 201)&&(my_node_para.my_node_role == MN_Node) && (my_node_para.par_id_2_flag == 1))
        {
        	//二级节点进行升级，并重置二级节点的相关参数
        	my_node_para.my_node_role = CH_Node;
        	my_node_para.par_id = my_node_para.my_node_id;
        	my_node_para.par_id_2_flag = 0;
        	my_node_para.par_id_2 = 0;
        	changged = 1;
        }
        else if((shengji_flag != 201)&&(my_node_para.my_node_role == MN_Node)&&(shengji_flag > 0))
        {
        	//有效的二级节点信息
        	my_node_para.par_id_2 = shengji_flag;
			if(my_node_para.par_id_2 == my_node_para.my_node_id)
			{
				my_node_para.par_id_2_flag = 1;
			}
        }
        else
        {
        	//无效的二级节点
        }
        
	    chNET_RTT_T2.superframe_number = output.CH_con_frame.T2_superframe_number;
	    chNET_RTT_T2.slot_number = output.CH_con_frame.T2_slot_number;
		//AOM_DebugInfo("[BEACONFRAME] RTT_T2.slot_number = %d\n",output.BEACON_frame.T2_slot_number);

		chNET_RTT_T3.superframe_number = output.timestamp.superframe_number;
		chNET_RTT_T3.slot_number = output.timestamp.slot_number - 1;
		chNET_RTT_T3.time_offset = my_node_para.delayof_parid1 + s;
	    //AOM_DebugInfo("[BEACONFRAME] RTT_T3.slot_number = %d\n",output.rx_slot_number);

		if((chNET_RTT_T0.superframe_number == chNET_RTT_T1.superframe_number)
			&&(chNET_RTT_T2.superframe_number == chNET_RTT_T3.superframe_number))
		{
			chRTT_T1_time_offset = (int32_t)(chNET_RTT_T1.time_offset);
			chRTT_T3_time_offset = (int32_t)(chNET_RTT_T3.time_offset);

			T1_offset = chRTT_T1_time_offset * 7.8125;//ns
			T3_offset = chRTT_T3_time_offset * 7.8125;//ns
			//AOM_DebugInfo("[BEACONFRAME] T1_offset = %f\n",T1_offset);
			//AOM_DebugInfo("[BEACONFRAME] T3_offset = %f\n",T3_offset);
			T0_time = chNET_RTT_T0.superframe_number * 200 * 1000000 + chNET_RTT_T0.slot_number * 1000000;//ns
			T1_time = chNET_RTT_T1.superframe_number * 200 * 1000000 + chNET_RTT_T1.slot_number * 1000000 + T1_offset;
			T2_time = chNET_RTT_T2.superframe_number * 200 * 1000000 + chNET_RTT_T2.slot_number * 1000000;
			T3_time = chNET_RTT_T3.superframe_number * 200 * 1000000 + chNET_RTT_T3.slot_number * 1000000 + T3_offset;
			time_offset = (T1_time - T3_time - T0_time + T2_time) / 2;//ns

			timedelay = ((T1_time - T0_time) + (T3_time - T2_time)) / 2;
			if(timedelay > 0)
			{
				my_node_para.delayof_parid1 = my_round(timedelay / 7.8125);
			}
			else
			{
				my_node_para.delayof_parid1 = my_round(timedelay / 7.8125);
			}

			if(timedelayrepay_cnt < 100)
			{
				timedelayrepay[timedelayrepay_cnt] = my_node_para.delayof_parid1;
				timedelayrepay_cnt ++;
			}
	    	if(retimerepay_cnt<100)
	    	{
	    		retimerepay[retimerepay_cnt] = output.rx_retime_offset;
	    		retimerepay_cnt ++;
	    	}
	//		if(pingjuntime = 0)
	//		{
	//			pingjuntime = my_node_para.delayof_parid;
	//		}
	//		else
	//		{
	//			pingjuntime = (pingjuntime + my_node_para.delayof_parid)/2;
	//		}

			//AOM_DebugInfo("[BEACONFRAME] time_offset = %f\n", time_offset);
			slot_time_offset = time_offset / 1000000;
			cycle_time_offset = fmod(time_offset ,1000000.0);//ns
			slot_time = my_time_para.slot_number + 1 + slot_time_offset;
			//AOM_DebugInfo("[BEACONFRAME] slot_time_offset = %d\n",slot_time_offset);
			//AOM_DebugInfo("[BEACONFRAME] cycle_time_offset = %f\n",cycle_time_offset);
			//AOM_DebugInfo("[BEACONFRAME] slot_time = %d\n",slot_time);

			if(cycle_time_offset > 0)
			{
				cycle_number = my_round(cycle_time_offset / 7.8125);
			}
			else if(cycle_time_offset <0)
			{
				cycle_number = my_round(cycle_time_offset / 7.8125);
				slot_time = slot_time - 1;
				cycle_number = 128000 + cycle_number;
			}
			else
			{

			}

			if(slot_time < 0)
			{
				number_of_super = slot_time / 200;
				super_time = my_time_para.superframe_number + number_of_super;
				slot_time = 199 + slot_time;
				if(super_time < 0)
				{
					super_time = 5 + super_time;
				}
			}
			else if(slot_time > 199)
			{
				number_of_super = slot_time / 200;
				super_time = my_time_para.superframe_number + number_of_super;
				slot_time = slot_time % 200;
				if(super_time > 4)
				{
					super_time = super_time % 5;

				}
			}
			else
			{

				super_time = my_time_para.superframe_number;
			}

			chRTT_time.superframe_number = super_time;
			chRTT_time.slot_number = slot_time;
			chRTT_time.time_offset = cycle_number;
			slotCalib(chRTT_time.slot_number, chRTT_time.superframe_number,chRTT_time.time_offset);
			
			my_node_para.u16_mninnet_time = 6;
			
			
			
		}
		else
		{
			//bugengxin
		}
	}
    else
    {
    	err_frame_cnt ++;
    	chNET_RTT_T0.flag = 0;
    }
	return 1;
}

void MAC_Delayedentry_RxCCData()
{
	// 1. 提取关键信息
    int chazhi0 = 0;
    int chazhi1 = 0;
    int chazhislot = 0;

	double cycle_number;
	double cycle_time_offset;
	int slot_time_offset;
	double time_offset;
	double T1_offset;
	double T3_offset;
	double T0_time;
	double T1_time;
	double T2_time;
	double T3_time;
	int slot_time;
	double T3_guding = 0;
	double T1_guding = 0;
	double timedelay = 0;

	u8 sender_id = output.Delayedentry_frame.src_node_id;
	u8 dester_id = output.Delayedentry_frame.dest_node_id;
	u16 sender_slottime = output.Delayedentry_frame.slot_number;
	u16 sender_supertime = output.Delayedentry_frame.superframe_number;
	u8 SNR = output.rx_snr;

    if ((my_node_para.my_node_state < DT_state)&&(output.crcflag == 0))
    {
		chazhi0 = (output.timestamp.slot_number - output.rx_slot_number) * 128000;
        chazhi1 = 128000 - output.rx_slot_offset + chazhi0 + output.guding_offset ;
        if(chazhi1 >= 0)
        {
        	chazhislot = chazhi1 / 128000;
        	sender_slottime = sender_slottime + chazhislot + 1;
        }
        else if(chazhi1 < 0)
        {
        	chazhi0 = chazhi0 - 1;
        	chazhi1 = 128000 - chazhi1;
        }

        my_node_para.par_id = sender_id;
        my_node_para.slottime = sender_slottime;
        my_node_para.superslottime =sender_supertime;
        my_node_para.sync_time = 1;
        //AOM_DebugInfo("[HELLO] my_node_para.sync_time %d\n",my_node_para.sync_time);
        my_node_para.sync_valid = 1;
        my_node_para.my_node_role = DL_MN_Node;
		my_node_para.my_node_state = DT_state;
        my_node_para.allocated_slot = 1;
        beidou_rtc = output.Delayedentry_frame.rtc;
		if(g_SlotMode == 1)
		{

			XGpioPs_WritePin(&Gpio, EMIO5_SLOTMODE1, 0);
			XGpioPs_WritePin(&Gpio, EMIO6_SLOTMODE2, 1);//时隙模式2
			g_SlotMode = 2;//时隙模式2
//				printf("时隙模式2\r\n");
		}
    }
    else if((my_node_para.my_node_state == DT_state)&&(output.crcflag == 0)&&(MAC_INTRASYNC_RxCCData_first_flag == 0)&&(my_node_para.my_node_role == DL_MN_Node))
    {
    	test_rtt_nodeid = output.Delayedentry_frame.rtt_node_id;
    	if((sender_id == my_node_para.par_id)&&(output.Delayedentry_frame.rtt_node_id == my_node_para.my_node_id))
		{
				RTT_T1.superframe_number = output.Delayedentry_frame.T1_superframe_number;
				RTT_T1.slot_number = output.Delayedentry_frame.T1_slot_number;
				RTT_T1.time_offset = output.Delayedentry_frame.T1_time_offset;
				RTT_T1.frehop_num = output.Delayedentry_frame.T1_frehop_num;
				//AOM_DebugInfo("[INTRASYNC] T1_slot = %d, T1_time_offset = %d\n",output.Intra_SyncFrame.MN_T1[i].T1_slot, output.Intra_SyncFrame.MN_T1[i].T1_time_offset);

				RTT_T2.superframe_number = output.Delayedentry_frame.T2_superframe_number;
				RTT_T2.slot_number = output.Delayedentry_frame.T2_slot_number;
				//AOM_DebugInfo("[INTRASYNC] RTT_T2.slot_number = %d\n",RTT_T2.slot_number);

				RTT_T3.superframe_number = output.rx_super_number;
				RTT_T3.slot_number = output.rx_slot_number;
				RTT_T3.time_offset = output.rx_slot_offset;
				RTT_T3.frehop_num = output.frehop_num;
				//AOM_DebugInfo("[INTRASYNC] RTT_T3.slot_number = %d\n",RTT_T3.slot_number);
				
				
				
				/***************  观察量 **************************************************************/
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT0.superframe_number = RTT_T0.superframe_number;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT0.slot_number = RTT_T0.slot_number;
				
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT1.superframe_number = RTT_T1.superframe_number;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT1.slot_number = RTT_T1.slot_number;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT1.time_offset = RTT_T1.time_offset;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT1.frehop_num = RTT_T1.frehop_num;
				
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT2.superframe_number = RTT_T2.superframe_number;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT2.slot_number = RTT_T2.slot_number;
				
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT3_rx.superframe_number = RTT_T3.superframe_number;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT3_rx.slot_number = RTT_T3.slot_number;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT3_rx.time_offset = RTT_T3.time_offset;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT3_rx.frehop_num = RTT_T3.frehop_num;
				/***************  观察量 **************************************************************/
				
				
				
				RTT_T1_time_offset = (int32_t)(RTT_T1.time_offset);
				RTT_T3_time_offset = (int32_t)(RTT_T3.time_offset);


				T1_offset = RTT_T1_time_offset * 7.8125;//ns
				T3_offset = RTT_T3_time_offset * 7.8125;//ns
				//AOM_DebugInfo("[INTRASYNC] T1_offset = %f\n",T1_offset);
				//AOM_DebugInfo("[INTRASYNC] T3_offset = %f\n",T3_offset);
				T0_time = RTT_T0.slot_number * 1000000;//ns
				T1_time = RTT_T1.slot_number * 1000000 + T1_offset;
				T2_time = RTT_T2.slot_number * 1000000;
				T3_time = RTT_T3.slot_number * 1000000 + T3_offset;
				
				T1_guding = (RTT_T1.frehop_num*12800 + 9900) * 7.8125;
				T3_guding = output.guding_offset * 7.8125;
				
				time_offset = ((T1_time - T0_time - T1_guding) - (T3_time  - T2_time - T3_guding)) / 2;//ns
				timedelay = ((T1_time - T0_time - T1_guding) + (T3_time - T2_time - T3_guding)) / 2;
				
				if(timedelay > 0)
				{
					my_node_para.delayof_parid = my_round(timedelay / 7.8125);
					first_timedelay = my_node_para.delayof_parid;
					//my_node_para.delayof_parid = 0;
					my_node_para.delayof_parid1 = my_node_para.delayof_parid;

				}
				else
				{
					my_node_para.delayof_parid = my_round(timedelay / 7.8125);
					first_timedelay = my_node_para.delayof_parid;
					//my_node_para.delayof_parid = 0;
					my_node_para.delayof_parid1 = my_node_para.delayof_parid;

				}

				//AOM_DebugInfo("[INTRASYNC] time_offset = %f\n",time_offset);
				slot_time_offset = time_offset / 1000000;
				cycle_time_offset = fmod(time_offset ,1000000.0);//ns

				slot_time = my_time_para.slot_number + 1 + slot_time_offset;
				//AOM_DebugInfo("[INTRASYNC] slot_time_offset = %d\n",slot_time_offset);
				//AOM_DebugInfo("[INTRASYNC] cycle_time_offset = %f\n",cycle_time_offset);
				//AOM_DebugInfo("[INTRASYNC] slot_time = %d\n",slot_time);

				if(cycle_time_offset > 0)
				{
					cycle_number = my_round(cycle_time_offset / 7.8125);
				}
				else if(cycle_time_offset <0)
				{
					cycle_number = my_round(cycle_time_offset / 7.8125);
					slot_time = slot_time - 1;
					cycle_number = 128000 + cycle_number;
				}
				else
				{

				}
				RTT_time.superframe_number = sender_supertime;
				RTT_time.slot_number = slot_time;
				RTT_time.time_offset = cycle_number;
				jiluRTT_time.slot_number = RTT_time.slot_number;
				jiluRTT_time.time_offset = RTT_time.time_offset;

				if(RTT_time.slot_number < 10000)
				{
					RTT_time.flag = 2;
					zzw_time_sys_complete_flag = 1;
				}
				else
				{
					RTT_time.flag = 0;//无效
				}
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTTtime.superframe_number = RTT_time.superframe_number;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTTtime.slot_number = RTT_time.slot_number;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTTtime.time_offset = RTT_time.time_offset;
				g_uw_toa_calculate_cnt++;
				slotCalib(RTT_time.slot_number, RTT_time.superframe_number,RTT_time.time_offset);
	//				change_time(0x03);

			   add_neighbor(sender_id,SYM,SNR);
			   my_node_para.my_node_role = MN_Node;
			   //my_node_para.u16_mninnet_time = 5;
			   MAC_INTRASYNC_RxCCData_first_flag = 1;
               my_node_para.allocated_slot = output.Delayedentry_frame.allocated_slot;
               
               err_ruwangframe_cnt1 ++;
			   //my_node_para.allocated_slot = 1;
		}
    	else
    	{
    		err_ruwangframe_cnt2 ++;
    	}


    }
    else if((my_node_para.my_node_state == DT_state)&&(output.crcflag == 0)&&(MAC_INTRASYNC_RxCCData_first_flag == 0)&&(my_node_para.my_node_role == CH_Node))
    {
    	//簇融合
    	if(my_node_para.my_node_id > sender_id)
    	{
    		chazhi0 = (output.timestamp.slot_number - output.rx_slot_number) * 128000;
            chazhi1 = 128000 - output.rx_slot_offset + chazhi0 + output.guding_offset ;
            if(chazhi1 >= 0)
            {
            	chazhislot = chazhi1 / 128000;
            	sender_slottime = sender_slottime + chazhislot + 1;
            }
            else if(chazhi1 < 0)
            {
            	chazhi0 = chazhi0 - 1;
            	chazhi1 = 128000 - chazhi1;
            }

            my_node_para.par_id = sender_id;
            my_node_para.slottime = sender_slottime;
            my_node_para.superslottime =sender_supertime;
            my_node_para.sync_time = 1;
            //AOM_DebugInfo("[HELLO] my_node_para.sync_time %d\n",my_node_para.sync_time);
            my_node_para.sync_valid = 1;
            my_node_para.my_node_role = DL_MN_Node;
    		my_node_para.my_node_state = DT_state;
            my_node_para.allocated_slot = 1;
            beidou_rtc = output.Delayedentry_frame.rtc;
            MAC_INTRASYNC_RxCCData_first_flag = 2;
    	}
    	else
    	{
    		
    	}
    	
    	err_ruwangframe_cnt3 ++;
    }
    else if((my_node_para.my_node_state == DT_state)&&(output.crcflag == 0)&&(MAC_INTRASYNC_RxCCData_first_flag == 2)&&(my_node_para.my_node_role == DL_MN_Node))
    {
    	if(sender_id == my_node_para.par_id)
		{
				RTT_T1.superframe_number = output.Delayedentry_frame.T1_superframe_number;
				RTT_T1.slot_number = output.Delayedentry_frame.T1_slot_number;
				RTT_T1.time_offset = output.Delayedentry_frame.T1_time_offset;
				RTT_T1.frehop_num = output.Delayedentry_frame.T1_frehop_num;
				//AOM_DebugInfo("[INTRASYNC] T1_slot = %d, T1_time_offset = %d\n",output.Intra_SyncFrame.MN_T1[i].T1_slot, output.Intra_SyncFrame.MN_T1[i].T1_time_offset);

				RTT_T2.superframe_number = output.Delayedentry_frame.T2_superframe_number;
				RTT_T2.slot_number = output.Delayedentry_frame.T2_slot_number;
				//AOM_DebugInfo("[INTRASYNC] RTT_T2.slot_number = %d\n",RTT_T2.slot_number);

				RTT_T3.superframe_number = output.rx_super_number;
				RTT_T3.slot_number = output.rx_slot_number;
				RTT_T3.time_offset = output.rx_slot_offset;
				RTT_T3.frehop_num = output.frehop_num;
				//AOM_DebugInfo("[INTRASYNC] RTT_T3.slot_number = %d\n",RTT_T3.slot_number);
				
				
				
				/***************  观察量 **************************************************************/
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT0.superframe_number = RTT_T0.superframe_number;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT0.slot_number = RTT_T0.slot_number;
				
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT1.superframe_number = RTT_T1.superframe_number;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT1.slot_number = RTT_T1.slot_number;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT1.time_offset = RTT_T1.time_offset;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT1.frehop_num = RTT_T1.frehop_num;
				
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT2.superframe_number = RTT_T2.superframe_number;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT2.slot_number = RTT_T2.slot_number;
				
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT3_rx.superframe_number = RTT_T3.superframe_number;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT3_rx.slot_number = RTT_T3.slot_number;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT3_rx.time_offset = RTT_T3.time_offset;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTT3_rx.frehop_num = RTT_T3.frehop_num;
				/***************  观察量 **************************************************************/
				
				
				
				RTT_T1_time_offset = (int32_t)(RTT_T1.time_offset);
				RTT_T3_time_offset = (int32_t)(RTT_T3.time_offset);


				T1_offset = RTT_T1_time_offset * 7.8125;//ns
				T3_offset = RTT_T3_time_offset * 7.8125;//ns
				//AOM_DebugInfo("[INTRASYNC] T1_offset = %f\n",T1_offset);
				//AOM_DebugInfo("[INTRASYNC] T3_offset = %f\n",T3_offset);
				T0_time = RTT_T0.slot_number * 1000000;//ns
				T1_time = RTT_T1.slot_number * 1000000 + T1_offset;
				T2_time = RTT_T2.slot_number * 1000000;
				T3_time = RTT_T3.slot_number * 1000000 + T3_offset;
				
				T1_guding = (RTT_T1.frehop_num*12800 + 9900) * 7.8125;
				T3_guding = output.guding_offset * 7.8125;
				
				time_offset = ((T1_time - T0_time - T1_guding) - (T3_time  - T2_time - T3_guding)) / 2;//ns
				timedelay = ((T1_time - T0_time - T1_guding) + (T3_time - T2_time - T3_guding)) / 2;
				
				if(timedelay > 0)
				{
					my_node_para.delayof_parid = my_round(timedelay / 7.8125);
					first_timedelay = my_node_para.delayof_parid;
					//my_node_para.delayof_parid = 0;
					my_node_para.delayof_parid1 = my_node_para.delayof_parid;

				}
				else
				{
					my_node_para.delayof_parid = my_round(timedelay / 7.8125);
					first_timedelay = my_node_para.delayof_parid;
					//my_node_para.delayof_parid = 0;
					my_node_para.delayof_parid1 = my_node_para.delayof_parid;

				}

				//AOM_DebugInfo("[INTRASYNC] time_offset = %f\n",time_offset);
				slot_time_offset = time_offset / 1000000;
				cycle_time_offset = fmod(time_offset ,1000000.0);//ns

				slot_time = my_time_para.slot_number + 1 + slot_time_offset;
				//AOM_DebugInfo("[INTRASYNC] slot_time_offset = %d\n",slot_time_offset);
				//AOM_DebugInfo("[INTRASYNC] cycle_time_offset = %f\n",cycle_time_offset);
				//AOM_DebugInfo("[INTRASYNC] slot_time = %d\n",slot_time);

				if(cycle_time_offset > 0)
				{
					cycle_number = my_round(cycle_time_offset / 7.8125);
				}
				else if(cycle_time_offset <0)
				{
					cycle_number = my_round(cycle_time_offset / 7.8125);
					slot_time = slot_time - 1;
					cycle_number = 128000 + cycle_number;
				}
				else
				{

				}
				RTT_time.superframe_number = sender_supertime;
				RTT_time.slot_number = slot_time;
				RTT_time.time_offset = cycle_number;
				jiluRTT_time.slot_number = RTT_time.slot_number;
				jiluRTT_time.time_offset = RTT_time.time_offset;

				if(RTT_time.slot_number < 10000)
				{
					RTT_time.flag = 2;
					zzw_time_sys_complete_flag = 1;
				}
				else
				{
					RTT_time.flag = 0;//无效
				}
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTTtime.superframe_number = RTT_time.superframe_number;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTTtime.slot_number = RTT_time.slot_number;
				g_psToa_calculate[g_uw_toa_calculate_cnt%50].RTTtime.time_offset = RTT_time.time_offset;
				g_uw_toa_calculate_cnt++;
				slotCalib(RTT_time.slot_number, RTT_time.superframe_number,RTT_time.time_offset);
	//				change_time(0x03);

			   add_neighbor(sender_id,SYM,SNR);
			   my_node_para.my_node_role = MN_Node;
			   //my_node_para.u16_mninnet_time = 5;
			   MAC_INTRASYNC_RxCCData_first_flag = 1;
               my_node_para.allocated_slot = output.Delayedentry_frame.allocated_slot;
               
               err_ruwangframe_cnt5 ++;
			   //my_node_para.allocated_slot = 1;
		}
    }
    else
    {
    	err_ruwangframe_cnt4 ++;
    }

}

void MAC_Delayedjoin_RxCCData()
{
	u8 sender_id = output.Delayedjoin_frame.src_node_id;
	u8 dester_id = output.Delayedjoin_frame.dest_node_id;
	u8 SNR = output.rx_snr;
	test_Delayedjoin1 ++;
	test_dest_id = dester_id;
    if ((dester_id == my_node_para.my_node_id) && (my_node_para.my_node_role == CH_Node)&&(output.crcflag == 0))
    {
    	test_Delayedjoin2 ++;
    	test_sender_id = sender_id;
        T3(&output,output.rx_slot_offset,sender_id);
        add_neighbor(sender_id, SYM, SNR);
    }

}

void hm_rec_control_para()
{
	u32 gps_info;
	u32 reserve_info;
	//接收存储控制信息


//	memcpy(&gps_info,gps_address,4);
//	memcpy(&reserve_info,reserve_address,4);//
	hm_extract_parameters(reserve_info);
}

void hm_extract_parameters(u32 PLctps)
{
    speed_level_ct_param = (uint8_t)(PLctps & 0xFF);         // 提取低8位（速率档控制参数）
    cascade_ct_param = (uint8_t)((PLctps >> 8) & 0xFF); // 提取8-15位（级联时隙控制参数）
}

void hm_voice_down()
{
    if(1 == XGpioPs_ReadPin(&Gpio, VOIDCE_AD_DATA_RECV))
//    if((my_node_para.my_node_state == DT_state)&&(my_node_para.my_node_role <= 4))
    {
//		if(my_time_para.slot_number%50==17)
		{
			g_uc_read_ad_data_flag = 1;
			g_u32readad++;
		}

   }
    WNU_SplitPTT();
	if (1 == g_uc_read_ad_data_flag)
	{
	    g_u16CurrentSlot = my_time_para.slot_number;
        WNU_IpDataReq((u8 *)0x40000000,C_HL_PTT_DATA_LEN,0);
		g_uc_read_ad_data_flag = 0;
	}
}



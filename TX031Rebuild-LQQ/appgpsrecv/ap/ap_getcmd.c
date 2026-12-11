/*
 * ap_getcmd.c
 *
 *  Created on: 2023年9月13日
 *      Author: Renee1
 */
#include <stdio.h>
#include "xil_types.h"
#include "ap_reportcmd.h"
#include "ap_getcmd.h"
#include "wire_order_creat.h"
#include "main.h"
#include "xil_io.h"
#include "base_com.h"

void SendToZzwBroadcastLocationInfo();
void SendToZzwSelectFreq();


ZZW_SYSTEM_CONFIG_TYPE     basic_SystemConfig=
{
	ZZW_RFS_MAC_ADDRESS_DEFAULT_VALUE,           /* MAC地址 */
	ZZW_RFS_NODE_STATE,                          /* 用户状态 */
	ZZW_RFS_TRANSMIT_POWER_DEFAULT_VALUE,        /* 发射功率 */
	ZZW_RFS_NETWORK_SCALE_DEFAULT_VALUE,         /* 网络规模 */
	ZZW_RFS_FIXED_FREQUENCY_DEFAULT_VALUE,       /* 定频频率 */
	ZZW_RFS_OPERATING_MODE_DEFAULT_VALUE,        /* 系统模式 */
	ZZW_RFS_HOP_FREQUENCY_DEFAULT_VALUE,         /* 跳频表号 */
	ZZW_RFS_CHANNEL_NUMBER_DEFAULT_VALUE,        /* 信道号*/
	ZZW_RFS_CHANNEL_BANDWIDTH_DEFAULT_VALUE,     /* 信道带宽 */
	ZZW_RFS_NETWORK_NUMBER_DEFAULT_VALUE,        /* 网络号*/
	ZZW_RFS_WORK_WAVEFORM_DEFAULT_VALUE,         /* 工作波形 */
	ZZW_RFS_RF_RX_GAIN,                          /* 射频增益 */
	ZZW_RFS_RF_FREQUENCY_POINT,					 /* 射频频点 */
	ZZW_RFS_P2P_ROLE,							 /* 点对点模式角色 */
	ZZW_RFS_Wire_Dire_Flag,						 /* 天线波束模式 */
	ZZW_RFS_Node_Role,							 /* 节点角色 */

};

ZZW_SYSTEM_CONFIG_TYPE system_para;
recv_ap_str recvap_cmd;
u8 sys_init_flag = 0;
extern u8 wire_control;
u8 tem_cnt = 0;
//u8 tem_cnt_flag = 0;
u8 tem_report_flag = 0;
u8 tem_complete = 0;
u16 g_u16crcerrornum=0;
extern u8 wire_control_flag;
int i = 0;
extern node_time_para my_time_para;
extern ZZW_SYSTEM_CONFIG_TYPE     gSystemConfig;
extern u8 p2p_role;
extern u8 speed_level;

extern u16 g_u16DestId;
extern u8 g_u8MyNodeId ;
extern u8 my_node_id;
extern u8 g_u8SilentMode;
extern u8 g_u8TxWaveBeam;
extern u8 g_u8RxWaveBeam;
extern u8 g_u8ZzwMode;
extern u8 g_u8ZzwRelayNodeID;
extern u8 g_u8ZzwWorkBand;
extern u8 g_u8ZzwWorkFreqBand;
extern u8 g_u8ZzwTxPower;
extern u8 g_u8ZzwSelfNodeID;
extern u8 g_u8ZzwFreqMonitorSwitch;
extern u8 g_u8DirectedTransID;
extern u16 g_u16ZzwSelectFreq;

u16 getCRC16(u8 *buf, u32 len)
{
	u16 data, crc = 0xFFFF;
	u32 i;
    for (; len > 0; len--, buf++)
    {
        data = ((u16) *buf) << 8;
        for (i = 0; i < 8; i++, data <<= 1)
        {
            if ((crc ^ data) & 0x8000)
                crc = (u16) ((crc << 1) ^ 0x1021);
            else
                crc <<= 1;
        }
    }
    return crc;
}

void ap_getParams(char* Params)
{
	system_para = basic_SystemConfig;
}

void ap_get_cmd()
{
	u8  *pu8data = NULL;
	u32 u32len = 0;
	u32 u32datatemp = 0;
	u16 crc = 0,calcrc=0;
	u32 u32reportdatalen = 0;
	u32 u32StartAddrRead1 = 0;
	u32 read_i = 0;
	u32 read_data_1 = 0;

	(void)u32reportdatalen;
	
	/*TODO:需要添加XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR的具体宏定义*/
	if (1 == Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+0x3000))
	{
		Xil_Out32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+0x3000, 0);
		
		u32StartAddrRead1 = XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR + 0x00003010;

		u32reportlen = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+0x3004);
		if (0 == u32reportlen)
		{
			return;
		}
		for(read_i = 0; read_i < u32reportlen; read_i++)
		{
			read_data_1 = Xil_In32(u32StartAddrRead1 + 4*read_i);
			g_u32frompcdata[read_i]=read_data_1;
			u32datatemp = SP_Htonl(read_data_1);
			memcpy(g_u8frompcdata+ 4*read_i,&((u32datatemp)),4);

		}
		pu8data = (u8 *)g_u8frompcdata;
		u32len = ((u32)pu8data[1]<<8)|pu8data[2];
		crc = ((u16)pu8data[u32len+3]<<8)|pu8data[u32len+4];
		calcrc = getCRC16(pu8data, u32len+3);

		if(crc != calcrc)
		{
//			printf("crc no same!crc=%x,calcrc=%x\n",crc,calcrc);
			g_u16crcerrornum++;
		}
		else
		{

			recvap_cmd.cmd_type = g_u8frompcdata[0];
			recvap_cmd.data_length = ((u16)g_u8frompcdata[1]<<8)|g_u8frompcdata[2];
			recvap_cmd.cmd_length = recvap_cmd.data_length+5;
			recvap_cmd.cmd_data = g_u8frompcdata[3];
			//memcpy(&recvap_cmd,recv_ap_addr,16);
			//if (recvap_cmd.cmd_flag == 1)

				//if(recvap_cmd.cmd_length == 6)
				{

					switch(recvap_cmd.cmd_type)
					{
						case 0x10:

							sys_init_flag = 1;
							ap_cmd_type = recvap_cmd.cmd_type;
							if (system_para.msystemMode != recvap_cmd.cmd_data)
							{
								system_para.msystemMode = recvap_cmd.cmd_data;
                                zzw_init();
								if((system_para.mMac == 1)&&(system_para.msystemMode == 2))
								{
									g_u8p2pDstId = 2;
								}
								else if((system_para.mMac == 2)&&(system_para.msystemMode == 2))
								{
									g_u8p2pDstId = 1;
								}
								else
								{

								}
							}
							break;
						case 0x11:
							system_para.p2p_Role = recvap_cmd.cmd_data;
							p2p_role = system_para.p2p_Role;

							sys_init_flag = 1;
							ap_cmd_type = recvap_cmd.cmd_type;
							break;
						case 0x12:
							ap_cmd_type = recvap_cmd.cmd_type;
							break;
						case 0x13:
							if((recvap_cmd.cmd_data == 0)||(recvap_cmd.cmd_data == 1)||(recvap_cmd.cmd_data == 2))
							{
							    system_para.mNodestate = recvap_cmd.cmd_data+1;
								speed_level = system_para.mNodestate;
							    ap_cmd_type = recvap_cmd.cmd_type;
							}
							break;
						case 0x14:
							if((recvap_cmd.cmd_data>0)&&(recvap_cmd.cmd_data<=8))
							{
							    system_para.mMac = recvap_cmd.cmd_data;
	                            my_node_id = system_para.mMac;
	                            g_u8MyNodeId = my_node_id;								
							    ap_cmd_type = recvap_cmd.cmd_type;

								if((system_para.mMac == 1)&&(system_para.msystemMode == 2))
								{
									g_u8p2pDstId = 2;
								}
								else if((system_para.mMac == 2)&&(system_para.msystemMode == 2))
								{
									g_u8p2pDstId = 1;
								}
								else
								{

								}


								zzw_init();
							}
							break;
						case 0x15:
							system_para.node_role = recvap_cmd.cmd_data;
							ap_cmd_type = recvap_cmd.cmd_type;
							break;
						case 0x16:
							ap_cmd_type = recvap_cmd.cmd_type;
							break;
						case 0x17:
							if((recvap_cmd.cmd_data>=0)&&(recvap_cmd.cmd_data<=8)&&(recvap_cmd.cmd_data!=my_node_id))
							{
							    ap_cmd_type = recvap_cmd.cmd_type;
							    g_u16DestId=recvap_cmd.cmd_data;
								if (g_u8p2pDstId != g_u16DestId)
								{
                                    g_u8p2pDstId = (u8)g_u16DestId;
									zzw_init();
								}
								
							}
							break;	
						case 0x18:
							ap_cmd_type = recvap_cmd.cmd_type;
							g_u8SilentMode = recvap_cmd.cmd_data;
							break;
						case 0x19:
							ap_cmd_type = recvap_cmd.cmd_type;
							if (log_f != g_u8frompcdata[3])
							{
                                log_f = g_u8frompcdata[3];
								/*测试模式才给发送波束和接收波束赋值*/

								zzw_init();
							}
							if (2==log_f)
							{
							    g_u8TxWaveBeam = g_u8frompcdata[4];
							    g_u8RxWaveBeam = g_u8frompcdata[5];
							}
							
							break;	
                        /*1.1.12.	定向传输对ID配置*/
						case 0x21:
							ap_cmd_type = recvap_cmd.cmd_type;
							g_u8DirectedTransID = recvap_cmd.cmd_data;
							break;
						/*1.1.13.	工作带宽查询 */
						case 0x22:
							ap_cmd_type = recvap_cmd.cmd_type;
							
							break;
						/*1.1.14.	工作频段查询 */
						case 0x23:
							ap_cmd_type = recvap_cmd.cmd_type;
						
							break;
						/*1.1.16.	相控阵天线温度查询 */
						case 0x30:
							wire_control = 1;
							tem_cnt_flag = 1;


							ap_cmd_type = recvap_cmd.cmd_type;
							break;
                        /*1.1.17.	相控阵天线版本查询          */ 
						case 0x31:
							ap_cmd_type = recvap_cmd.cmd_type;
							break;
						/*1.1.18.	芯片温度查询 */
						case 0x32:
							ap_cmd_type = recvap_cmd.cmd_type;
							break;
						case 0x33:

							ap_cmd_type = recvap_cmd.cmd_type;
//							system_para.msystemMode = gSystemConfig.msystemMode;
							break;
						case 0x34:

							ap_cmd_type = recvap_cmd.cmd_type;
							system_para.p2p_Role = p2p_role;
							break;
						/*1.1.20.	BIT文件下载 */
						case 0x39:
							ap_cmd_type = recvap_cmd.cmd_type;
							break;							
						case 0x40:
							ap_cmd_type = recvap_cmd.cmd_type;
							break;

						/*自组网消息类型*/	
						case 0x60:
							ap_cmd_type = recvap_cmd.cmd_type;
							break;
						/*1.1.2.	发送本节点定位信息广播*/	
						case 0x61:
							ap_cmd_type = recvap_cmd.cmd_type;
			                /*触发发送本节点的定位信息给自组网模块进行广播*/
							SendToZzwBroadcastLocationInfo();							
							break;	
						/*1.1.3.	网络拓扑方式配置*/	
						case 0x62:
							ap_cmd_type = recvap_cmd.cmd_type;
							g_u8ZzwMode = g_u8frompcdata[3];
							g_u8ZzwRelayNodeID = g_u8frompcdata[4];
							break;	
						/*1.1.4.	工作带宽配置*/	
						case 0x63:
							ap_cmd_type = recvap_cmd.cmd_type;
							g_u8ZzwWorkBand = g_u8frompcdata[3];
							break;
						/*1.1.5.	工作频段配置*/	
						case 0x64:
							ap_cmd_type = recvap_cmd.cmd_type;
							g_u8ZzwWorkFreqBand = g_u8frompcdata[3];
							break;
						/*1.1.6.	发送功率配置*/	
						case 0x65:
							ap_cmd_type = recvap_cmd.cmd_type;
							g_u8ZzwTxPower = g_u8frompcdata[3];
							break;
						/*1.1.7.	节点ID配置*/	
						case 0x66:
							ap_cmd_type = recvap_cmd.cmd_type;
							if((recvap_cmd.cmd_data>0)&&(recvap_cmd.cmd_data<=6))
							{
							    g_u8ZzwSelfNodeID = g_u8frompcdata[3];
							}
							break;	
						/*1.1.8.	工作带宽查询*/	
						case 0x67:
							ap_cmd_type = recvap_cmd.cmd_type;
							break;	
						/*1.1.9.	工作频段查询*/	
						case 0x68:
							ap_cmd_type = recvap_cmd.cmd_type;
							break;	
						/*1.1.11.	频谱监测*/	
						case 0x70:
							ap_cmd_type = recvap_cmd.cmd_type;
							g_u8ZzwFreqMonitorSwitch = g_u8frompcdata[3];
							break;	
						/*1.1.12.	自适应选频配置*/	
						case 0x71:
							ap_cmd_type = recvap_cmd.cmd_type;
							g_u16ZzwSelectFreq = ((u16)g_u8frompcdata[3]<<8)|g_u8frompcdata[4];
						    SendToZzwSelectFreq();
							break;							
					}
			
			
				}
			


		}
		
	}

//	ap_cmd_type = 0x10;
//	if(i == 30 )
//	{
//		ap_cmd_type = 0x30;
//		wire_control = 1;
//		tem_cnt_flag = 1;
//		i = 40;
//	}
//	else if (i == 40)
//	{
//		i = 40;
//	}
//	else
//	{
//		i++;
//	}
//	if((my_time_para.corres_node = 1) && (my_time_para.superframe_number == 0) && (tem_report_flag == 0))
//	{
//		wire_control = 1;
//		tem_report_flag = 1;
//		tem_cnt_flag = 1;
//	}
//
//	if ((tem_cnt_flag == 1) && (wire_control = 0))
//	{
//
//		if(tem_cnt > 16)
//		{
//			ap_cmd_type = 0x00;
//			tem_cnt_flag = 0;
//			tem_cnt = 0;
////				tem_complete = 1;
//		}
//		else
//		{
//			ap_cmd_type = 0x30;
//			tem_cnt = tem_cnt + 1;
//		}
//	}
//
//	if (wire_control_flag == 1)
//	{
//		wire_control = 0;
//	}
//	else if (wire_control == 1)
//	{
//
//		if (wire_control_cnt == 16)
//		{
//			wire_control = 0;
//			wire_control_cnt = 0;
//		}
//		else
//		{
//			wire_control_cnt = wire_control_cnt + 1;
//		}
//
//	}

    return;

}




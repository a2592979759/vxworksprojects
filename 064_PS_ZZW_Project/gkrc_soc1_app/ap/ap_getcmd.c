/*
 * ap_getcmd.c
 *
 *  Created on: 2023年9月13日
 *      Author: Renee1
 */
#include <stdio.h>
#include "xil_types.h"

#include "ap_getcmd.h"
//#include "wire_order_creat.h"
#include "main.h"
#include "xil_io.h"
ZZW_SYSTEM_CONFIG_TYPE     basic_SystemConfig=
										{
										ZZW_RFS_MAC_ADDRESS_DEFAULT_VALUE,           /* MAC地址 */
										ZZW_RFS_USER_RATE_DEFAULT_VALUE,             /* 用户速率 */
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
										ZZW_RFS_DT_nodepair_Index,					 /* 定向传输节点对序号*/
										ZZW_RFS_Destination_node};					 /* 目的节点*/




// ????
u8 wire_dire_flag = 1;

ZZW_SYSTEM_CONFIG_TYPE system_para;


u8 sys_init_flag = 0;

extern wire_control;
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

void ap_getParams()
{
    system_para.mMac = basic_SystemConfig.mMac;
	system_para.mUserRate = basic_SystemConfig.mUserRate;
	system_para.mTransmitPower = basic_SystemConfig.mTransmitPower;
	system_para.mNetworkScale = basic_SystemConfig.mNetworkScale;
	system_para.mFixedFrequency = basic_SystemConfig.mFixedFrequency;
	system_para.msystemMode = basic_SystemConfig.msystemMode;
	system_para.mHopFrequency = basic_SystemConfig.mHopFrequency;
	system_para.mChannelNumber = basic_SystemConfig.mChannelNumber;
	system_para.mChannelBandwidth = basic_SystemConfig.mChannelBandwidth;
	system_para.mNetworkNumber = basic_SystemConfig.mNetworkNumber;
	system_para.mWorkWaveform  = basic_SystemConfig.mWorkWaveform;
	system_para.rf_rx_gain = basic_SystemConfig.rf_rx_gain;
	system_para.rf_frequency_point = basic_SystemConfig.rf_frequency_point;
	system_para.p2p_Role = basic_SystemConfig.p2p_Role;
	system_para.wire_dire_flag = basic_SystemConfig.wire_dire_flag;
	system_para.node_role = basic_SystemConfig.node_role;
	system_para.DT_nodepair_Index = basic_SystemConfig.DT_nodepair_Index;
	system_para.Destination_node = basic_SystemConfig.Destination_node;
}

void ap_get_cmd()
{

}




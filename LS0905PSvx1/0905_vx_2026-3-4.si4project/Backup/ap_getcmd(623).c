/*
 * ap_getcmd.c
 *
 * 创建日期: 2025年11月3日
 * 作者: Renee1
 */
#include <stdio.h>
#include "ap_getcmd.h"
#include "main.h"
#include "hm_uplink.h"
//#include "sysLib.h"
#include "mac_task_init.h"

// 系统配置参数（带默认值）
ZZW_SYSTEM_CONFIG_TYPE basic_SystemConfig = {
    ZZW_RFS_MAC_ADDRESS_DEFAULT_VALUE,       // MAC地址
    ZZW_RFS_USER_RATE_DEFAULT_VALUE,         // 用户数据速率
    ZZW_RFS_TRANSMIT_POWER_DEFAULT_VALUE,    // 发射功率
    ZZW_RFS_NETWORK_SCALE_DEFAULT_VALUE,     // 网络规模
    ZZW_RFS_FIXED_FREQUENCY_DEFAULT_VALUE,   // 定频频率
    ZZW_RFS_OPERATING_MODE_DEFAULT_VALUE,    // 工作模式
    ZZW_RFS_HOP_FREQUENCY_DEFAULT_VALUE,     // 跳频表号
    ZZW_RFS_CHANNEL_NUMBER_DEFAULT_VALUE,    // 信道号
    ZZW_RFS_CHANNEL_BANDWIDTH_DEFAULT_VALUE, // 信道带宽
    ZZW_RFS_NETWORK_NUMBER_DEFAULT_VALUE,    // 网络号
    ZZW_RFS_WORK_WAVEFORM_DEFAULT_VALUE,     // 工作波形
    ZZW_RFS_RF_RX_GAIN,                      // 射频接收增益
    ZZW_RFS_RF_FREQUENCY_POINT,              // 射频频率点
    ZZW_RFS_P2P_ROLE,                        // 点对点角色
    ZZW_RFS_Wire_Dire_Flag,                  // 天线波束模式
    ZZW_RFS_Node_Role                      // 节点角色

};

// 全局变量

ZZW_SYSTEM_CONFIG_TYPE system_para; // 系统参数
AP_para_downlink ap_para_downlink;  // 下行参数
u8 sys_init_flag = 0;               // 系统初始化标志
u8 tem_cnt = 0;                     // 临时计数器
u8 tem_report_flag = 0;             // 报告标志
u8 tem_complete = 0;                // 完成标志
u16 g_u16crcerrornum = 0;           // CRC错误计数器
recv_ap_str recvap_cmd;
u8 g_u8InitID;


// 外部变量声明
extern u8 wire_control_flag;
extern node_time_para my_time_para;
extern ZZW_SYSTEM_CONFIG_TYPE gSystemConfig;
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
extern unsigned char g_puc_analysis_udp_data[UDP_MAX_RECV_MSG_NUM];
/**
 * @brief 计算CRC16校验值
 * @param buf 数据缓冲区
 * @param len 数据长度
 * @return CRC16校验值
 */
u16 getCRC16(u8 *buf, u32 len)
{
    u16 data, crc = 0xFFFF;
    u32 i;
    
    for (; len > 0; len--, buf++) {
        data = ((u16)*buf) << 8;
        for (i = 0; i < 8; i++, data <<= 1) {
            // 检查最高位
            if ((crc ^ data) & 0x8000) {
                crc = (u16)((crc << 1) ^ 0x1021);  // CCITT多项式
            } else {
                crc <<= 1;
            }
        }
    }
    return crc;
}

/**
 * @brief 从默认配置复制系统参数
 */
void ap_getParams()
{
	system_para = basic_SystemConfig;
	
//	FILE *pFile = NULL;
//	char buf[32] = {0};
//	s32 s32len = 0;
//	u8  u8usedefaultconfig = 0;
//
//	pFile = fopen("/mmc0:1/nvram","r+b");
//	if (NULL == pFile)
//	{
//		printf("fopen nvram err\n");
//		u8usedefaultconfig = 1;
//	}
//	else
//	{
//		fseek(pFile,0,SEEK_SET);
//		s32len = fread(buf,1,sizeof(g_u8InitID),pFile);
//		if(s32len <= 0)
//		{
//	        u8usedefaultconfig = 1;
//		}
//		else
//		{
//		    memcpy(&g_u8InitID,buf,sizeof(g_u8InitID));
//		}
//		fclose(pFile);
//	}
//
//    if(1 == u8usedefaultconfig)
//    {
//        // 直接结构体赋值提高效率
//        system_para = basic_SystemConfig;
//    }
//	else
//	{
//	    // 直接结构体赋值提高效率
//	    system_para = basic_SystemConfig;
//	    system_para.mMac = g_u8InitID;
//	}
	
	

    
}

/**
 * @brief 接收数据函数（待实现）
 */
void rec_to_ap()
{
	/*XXX:temp*/
	int i;
	unsigned int uw_count_i = 0;
    // 待实现：从AP接收数据的逻辑
	if(ap_get_cmd == 1)
	{
		ap_get_cmd = 0;
		recvap_cmd.cmd_flag = g_puc_analysis_udp_data[0];
		for(i = 0;i < UDP_MAX_RECV_MSG_NUM;i++)
		{
			if(g_puc_analysis_udp_data[i] != 0)
			{
				uw_count_i++;
			}
		}
		printf("recv data:%u %u %u %u %u count:%d\r\n",g_puc_analysis_udp_data[0],g_puc_analysis_udp_data[1],\
		g_puc_analysis_udp_data[2],g_puc_analysis_udp_data[3],g_puc_analysis_udp_data[4],uw_count_i);
		uw_count_i = 0;
		switch(recvap_cmd.cmd_flag)
		{
			case 0x60:
				ap_cmd_type = 0x61;
				
//				sys_init_flag = 1;
//				ap_cmd_type = recvap_cmd.cmd_type;
//				if (system_para.msystemMode != recvap_cmd.cmd_data)
//				{
//					system_para.msystemMode = recvap_cmd.cmd_data;
//                    zzw_init();
//				}
				break;
			case 99:

		    default:
		    break;
		}
		
	}
	
	
	
}

/**
 * @brief 发送数据函数（待实现）
 */
void send_to_ap()
{
    // 待实现：向AP发送数据的逻辑
	unsigned char command[8] = {0};
	
	if ((100 == (my_time_para.slot_number % 199))&&(DT_state == my_node_para.my_node_state))
	{
	    if (0 == ap_cmd_type)
	    {
		    ap_cmd_type = 0x10;
	    }
		else
        {
            
		}
	}
	else if((1000 == (my_time_para.slot_number % 10000))&&(DT_state >= my_node_para.my_node_state))
	{
	    if (0 == ap_cmd_type)
	    {
		    ap_cmd_type = 0x10;
	    }
		else
        {
            
		}
	}
	else
	{
		
	}
	
	switch(ap_cmd_type)
	{
		case 0x10:
			command[0] = 0x10;
			command[1] = 0x08;
			command[2] = my_node_para.my_node_id;
			if((my_node_para.my_node_state == DT_state)&&(my_node_para.my_node_role <= 4))
			{
				command[3] = 0x01;
			}
			else
			{
				command[3] = 0x00;
			}
//			checksum = crc_ccitt(&command[0],4);
//			command[4] = (checksum >> 8) & 0xFF;
//			command[5] = checksum & 0xFF;
			command[4] = my_node_para.my_node_role;
			command[5] = 0x00;
			command[6] = 0xFF;
			command[7] = 0xFF;
			
			udp_data_send_to_pc_task(command,sizeof(command));
			
			break;
		case 0x61:
			command[0] = 0x61;
			command[1] = 0x08;
			command[2] = my_node_para.my_node_id;
			if((my_node_para.my_node_state == DT_state)&&(my_node_para.my_node_role <= 4))
			{
				command[3] = 0x01;
			}
			else
			{
				command[3] = 0x00;
			}
//			checksum = crc_ccitt(&command[0],4);
//			command[4] = (checksum >> 8) & 0xFF;
//			command[5] = checksum & 0xFF;
			command[4] = my_node_para.my_node_role;
			command[5] = 0x00;
			command[6] = 0xFF;
			command[7] = 0xFF;
			udp_data_send_to_pc_task(command,sizeof(command));
			
			break;
		case 99:

	//		printf("don't do nothing\n");


	    default:
	    break;
	}
	ap_cmd_type = 0x00;

}

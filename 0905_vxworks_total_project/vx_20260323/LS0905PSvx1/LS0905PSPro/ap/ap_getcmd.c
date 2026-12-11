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
#include "udp_port_func.h"
#define debug_test
#ifdef debug_test
void send_iperf_data_to_ap_test();
void recv_iperf_data_form_ap();
void WNU_IpDataReq(u8      *pu8Buffer,u16 u16Len,u8 u8Datatype);

#endif
extern unsigned int g_uw_my_node_id;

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
    ZZW_RFS_Node_Role                        // 节点角色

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

extern sUdp_and_iperf_t g_sUdp_and_iperf;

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
#if 0	
	FILE *pFile = NULL;
	char buf[32] = {0};
	s32 s32len = 0;
	u8  u8usedefaultconfig = 0;

	pFile = fopen("/mmc0:1/nvram","r+b");
	if (NULL == pFile)
	{
		printf("fopen nvram err\n");
		u8usedefaultconfig = 1;
	}
	else
	{
		fseek(pFile,0,SEEK_SET);
		s32len = fread(buf,1,sizeof(g_u8InitID),pFile);
		if(s32len <= 0)
		{
	        u8usedefaultconfig = 1;
		}
		else
		{
		    memcpy(&g_u8InitID,buf,sizeof(g_u8InitID));
		}
		fclose(pFile);
	}

    if(1 == u8usedefaultconfig)
    {
        // 直接结构体赋值提高效率
        system_para = basic_SystemConfig;
    }
	else
	{
	    // 直接结构体赋值提高效率
	    system_para = basic_SystemConfig;
	    system_para.mMac = g_u8InitID;
	}
#endif	    
}

/**
 * @brief 接收数据函数（待实现）
 */
void rec_to_ap()
{
    //TODO：从AP接收数据的逻辑
	if(g_sUdp_and_iperf.eAp_get_cmd_flag == eGet_form_pc_ap_cmd)
	{
		g_sUdp_and_iperf.eAp_get_cmd_flag = eAp_cmd_null;
		recvap_cmd.cmd_flag = g_sUdp_and_iperf.eRecv_from_ap_cmd;
		switch(recvap_cmd.cmd_flag)
		{
			case eNode_id_set_frame:
				g_sUdp_and_iperf.eSend_to_ap_cmd = eNode_id_set_ack_frame;
				break;
			case eUndefine_recv_frame:
				printf("recv from ap:eUndefine_recv_frame\r\n");
		    default:
		    break;
		}

	}
	
}

void recv_iperf_data_form_ap()
{
	if(g_sUdp_and_iperf.eAp_get_cmd_flag == eGet_form_iperf_ap_cmd)
	{
		g_sUdp_and_iperf.eAp_get_cmd_flag = eAp_cmd_null;
#if 0
		send_iperf_data_to_ap_test();
#else
        WNU_IpDataReq((u8 *)g_sUdp_and_iperf.puc_recv_iperf_data, g_sUdp_and_iperf.uw_recv_udp_len, 1);
		//recv_iperf_data,g_sUdp_and_iperf.puc_recv_iperf_data   g_sUdp_and_iperf.uw_recv_udp_len
		//udp_data_send_to_pc_task();
		
#endif
	}
}


/**
 * @brief 发送数据函数（待实现）
 */
void send_to_ap()
{	
    //TODO：向AP发送数据的逻辑
	unsigned char command[32] = {0};		
	if ((100 == (my_time_para.slot_number % 199))&&(DT_state == my_node_para.my_node_state))
	{
		if(g_sUdp_and_iperf.eSend_to_ap_cmd == eUndefine_send_frame)
		{
			g_sUdp_and_iperf.eSend_to_ap_cmd = eNode_state_report_frame;
		}
	}
	else if((1000 == (my_time_para.slot_number % 10000))&&(DT_state >= my_node_para.my_node_state))
	{
		if(g_sUdp_and_iperf.eSend_to_ap_cmd == eUndefine_send_frame)
		{
			g_sUdp_and_iperf.eSend_to_ap_cmd = eNode_state_report_frame;
		}
	}
	else
	{
		
	}
	
	switch(g_sUdp_and_iperf.eSend_to_ap_cmd)
	{
		case eNode_state_report_frame:
			command[0] = UDP_HEAD_AA;
			command[1] = UDP_HEAD_55;
			
			command[2] = eNode_state_report_frame;
			command[3] = 0x08;										//忽略head和tail
			command[4] = my_node_para.my_node_id;
			if((my_node_para.my_node_state == DT_state)&&(my_node_para.my_node_role <= 4))
			{
				command[5] = 0x01;
			}
			else
			{
				command[5] = 0x00;
			}
			command[6] = my_node_para.my_node_role;
			command[7] = 0x00;
			command[8] = 0xFF;
			command[9] = 0xFF;
			command[10] = UDP_TAIL_55;
			command[11] = UDP_TAIL_AA;
			
			udp_data_send_to_pc_task(command,command[3]+4);
			
			break;
		case eNode_id_set_ack_frame:
			command[0] = UDP_HEAD_AA;
			command[1] = UDP_HEAD_55;

			command[2] = eNode_id_set_ack_frame;
			command[3] = 0x08;										//忽略head和tail
			command[4] = my_node_para.my_node_id;
			if((my_node_para.my_node_state == DT_state)&&(my_node_para.my_node_role <= 4))
			{
				command[5] = 0x01;
			}
			else
			{
				command[5] = 0x00;
			}

			command[6] = my_node_para.my_node_role;
			command[7] = 0x00;
			command[8] = 0xFF;
			command[9] = 0xFF;
			
			command[10] = UDP_TAIL_55;
			command[11] = UDP_TAIL_AA;
			udp_data_send_to_pc_task(command,command[3]+4);
			
			break;
		case eUndefine_send_frame:
//			printf("send to ap:eUndefine_send_frame\r\n");

	    default:
	    break;
	}
	g_sUdp_and_iperf.eSend_to_ap_cmd = eUndefine_send_frame;
}
unsigned int send_iperf_data_count1 = 0;
unsigned int send_iperf_data_count2 = 0;
unsigned int recv_iperf_data_length = 0;
unsigned int recv_iperf_data[IPERF_MAX_RECV_MSG_NUM] = {0};
void send_iperf_data_to_ap_test()
{
	/*XXX:temp_send_ap*/
	g_sUdp_and_iperf.uw_send_udp_len = g_sUdp_and_iperf.uw_recv_udp_len;
	recv_iperf_data_length = g_sUdp_and_iperf.uw_recv_udp_len;
	memcpy(g_sUdp_and_iperf.puc_send_iperf_data,g_sUdp_and_iperf.puc_recv_iperf_data,g_sUdp_and_iperf.uw_send_udp_len);
	memcpy(recv_iperf_data,g_sUdp_and_iperf.puc_recv_iperf_data,g_sUdp_and_iperf.uw_send_udp_len);
	send_iperf_data_count1++;
	udp_data_send_to_pc_task(g_sUdp_and_iperf.puc_send_iperf_data,g_sUdp_and_iperf.uw_send_udp_len);
	send_iperf_data_count2++;
}

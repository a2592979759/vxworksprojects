/*
 * ap_getcmd.h
 *
 *  Created on: 2023年9月13日
 *      Author: Renee1
 */

#ifndef SRC_AP_GETCMD_H_
#define SRC_AP_GETCMD_H_
#include "string.h"
#include "stdlib.h"

extern u32 g_u32frompcdata[100];
extern u32 u32reportlen;
extern u8 g_u8frompcdata[100];


void ap_getParams(char* Params);
void ap_get_cmd();
extern u16 getCRC16(u8 *buf, u32 len);
extern int zzw_init();


#define Active_FAIl        0

#define recv_ap_addr 0x42003010U
/************全局变量定义和声明*************/
/* ZZW出厂设置初始值 */
#define ZZW_RFS_MAC_ADDRESS_DEFAULT_VALUE       1     // MAC地址
#define ZZW_RFS_NODE_STATE                      6     // 用户状态
#define ZZW_RFS_TRANSMIT_POWER_DEFAULT_VALUE    1     // 发射功率
#define ZZW_RFS_NETWORK_SCALE_DEFAULT_VALUE     6     // 网络规模
#define ZZW_RFS_FIXED_FREQUENCY_DEFAULT_VALUE   26 // 定频频率
#define ZZW_RFS_OPERATING_MODE_DEFAULT_VALUE    1     // 系统模式 (定向组网模式1)
#define ZZW_RFS_HOP_FREQUENCY_DEFAULT_VALUE     0     // 跳频表号
#define ZZW_RFS_CHANNEL_NUMBER_DEFAULT_VALUE    1     // 信道号
#define ZZW_RFS_CHANNEL_BANDWIDTH_DEFAULT_VALUE 0     // 信道带宽
#define ZZW_RFS_NETWORK_NUMBER_DEFAULT_VALUE    1     // 网络号
#define ZZW_RFS_WORK_WAVEFORM_DEFAULT_VALUE     1     // 工作波形
#define ZZW_RFS_RF_RX_GAIN                      0     // 射频增益
#define ZZW_RFS_RF_FREQUENCY_POINT              0     // 射频频点
#define ZZW_RFS_P2P_ROLE                        1     // 点对点角色 (1发送，2接收)
#define ZZW_RFS_Wire_Dire_Flag                  1     // 天线波束标志 (1固定，2自产生)
#define ZZW_RFS_Node_Role                       2     // 节点角色 (0)
#define ZZW_RFS_link_slot_ctrl_model            1     // 级联时隙控制模型
#define ZZW_RFS_link_slot_ctrl_para             1     // 级联时隙控制参数
#define ZZW_RFS_speed_level_ctrl_model          1     // 速度等级控制模型
#define ZZW_RFS_speed_level_ctrl_para           1     // 速度等级控制参数
//天线状态信息结构体
typedef struct {
	u32 cmd_flag;
	u32 cmd_length;
	u16 redundance;
    u8 cmd_type;         // shifou
    u16 data_length;
    u8 cmd_data;
    u16 crc;

} recv_ap_str;

u8 tem_cnt_flag;
u8 ap_cmd_type;

#endif /* SRC_AP_GETCMD_H_ */

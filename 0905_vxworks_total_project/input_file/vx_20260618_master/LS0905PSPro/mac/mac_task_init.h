
#ifndef TASK_INIT_H
#define TASK_INIT_H

#include "main.h"

/* ZZW出厂设置初始值 */
#define ZZW_RFS_MAC_ADDRESS_DEFAULT_VALUE       1     // MAC地址
#define ZZW_RFS_USER_RATE_DEFAULT_VALUE         3     // 用户速率
#define ZZW_RFS_TRANSMIT_POWER_DEFAULT_VALUE    1     // 发射功率
#define ZZW_RFS_NETWORK_SCALE_DEFAULT_VALUE     6     // 网络规模
#define ZZW_RFS_FIXED_FREQUENCY_DEFAULT_VALUE   50554 // 定频频率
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
#define ZZW_RFS_Node_Role                       0     // 节点角色 (0)
#define ZZW_RFS_link_slot_ctrl_model            1     // 级联时隙控制模型
#define ZZW_RFS_link_slot_ctrl_para             1     // 级联时隙控制参数
#define ZZW_RFS_speed_level_ctrl_model          1     // 速度等级控制模型
#define ZZW_RFS_speed_level_ctrl_para           1     // 速度等级控制参数
#define AOM_DEBUG_INFO_LOG_PATH     "debuginfo"



/************函数声明*************/
int zzw_init();
extern s32 RRM_Init();


#endif /*TASK_INIT_H*/


/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: task_init.c
*
* 功能说明: 各个任务模块初始化，创建任务和消息队列
*
* 修改历史: 
* 编号    日期          修改人               内容描述
* 001   20230531    liujisheng      创建基础版本
*******************************************************************************/
//#include "mac_task.h"
#include <mac_task_init.h>
#include "main.h"
#include "ap_getcmd.h"
#include "wire_order_creat.h"
#define _FILE_        ("task_init.c")

void beam_pair_manager_init();

u8 g_u8CCMRequestStsNum = 0;

u8 g_u8MyNodeId ;
u8 g_u8node_state;

u8 speed_level;
//u8 node_state;
u8 systype;
u8 p2p_role;
u8 my_node_id;
u8 neighber_node_id[4] = {0};

extern ZZW_SYSTEM_CONFIG_TYPE system_para;
extern u8 state_change_flag;
//ZZW_SYSTEM_CONFIG_TYPE     gSystemConfig=
//										{
//										ZZW_RFS_MAC_ADDRESS_DEFAULT_VALUE,          /* MAC地址 */
//										ZZW_RFS_USER_RATE_DEFAULT_VALUE,             /* 用户速率 */
//										ZZW_RFS_TRANSMIT_POWER_DEFAULT_VALUE,        /* 发射功率 */
//										ZZW_RFS_NETWORK_SCALE_DEFAULT_VALUE,         /* 网络规模 */
//										ZZW_RFS_FIXED_FREQUENCY_DEFAULT_VALUE,       /* 定频频率 */
//										ZZW_RFS_OPERATING_MODE_DEFAULT_VALUE,        /* 系统模式 */
//										ZZW_RFS_HOP_FREQUENCY_DEFAULT_VALUE,         /* 跳频表号 */
//										ZZW_RFS_CHANNEL_NUMBER_DEFAULT_VALUE,        /* 信道号*/
//										ZZW_RFS_CHANNEL_BANDWIDTH_DEFAULT_VALUE,     /* 信道带宽 */
//										ZZW_RFS_NETWORK_NUMBER_DEFAULT_VALUE,        /* 网络号*/
//										ZZW_RFS_WORK_WAVEFORM_DEFAULT_VALUE,         /* 工作波形 */
//										ZZW_RFS_RF_RX_GAIN,                          /* 射频增益 */
//										ZZW_RFS_RF_FREQUENCY_POINT,
//										ZZW_RFS_P2P_ROLE};                 /* 射频频点 */
/******************************函数定义***************************************/


/******************************函数功能***********************************************/
int zzw_init()
{
    ap_getParams(NULL);

    my_node_para.my_node_id = system_para.mMac;
//    my_node_para.my_node_id = g_uw_my_node_id;
    my_node_para.my_node_state = system_para.mNodestate;
    my_node_para.my_node_role = system_para.node_role;
    my_node_para.frenum = system_para.mFixedFrequency;


//    speed_level_ctrl_model = ZZW_RFS_speed_level_ctrl_model;
//    speed_level_ct_param = ZZW_RFS_speed_level_ctrl_para;
//    cascade_ct_model = ZZW_RFS_link_slot_ctrl_model;
//    cascade_ct_param = ZZW_RFS_link_slot_ctrl_para;



//    init_neighbor_table(my_node_para.my_node_id);
//    init_cluster_neighbor_list(my_node_para.my_node_id);
//    init_routing_tables(my_node_para.my_node_id);

    beam_pair_manager_init();
//    init_frequency_hopping_sequence(system_para.mHopFrequency);
//    rtt_engine_init();
//    g_u8MyNodeId = my_node_para.my_node_id;
//	RRM_Init();
//    MacInitGlobalPara();
//    MAC_INTRASYNC_RxCCData_first_flag = 0;
	
    return 1;
}


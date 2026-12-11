#include "hm_rtt.h"
#include "hm_IAR_route.h"
#include "mac_task_init.h"
#include "main.h"
#include <string.h>
//#include "py_timer.h"
#include "ap_getcmd.h"
//#include "mac_fre_hopping.h"

#define _FILE_ ("task_init.c")

// 外部变量声明
extern char g_au8path[20];
extern ZZW_SYSTEM_CONFIG_TYPE system_para;
extern unsigned int g_uw_my_node_id;
u8 g_u8MyNodeId ;

/**
 * @brief 初始化
 * @return 初始化结果（1=成功, 0=失败）
 */
int zzw_init()
{

    ap_getParams();
    
//    my_node_para.my_node_id = system_para.mMac;
    my_node_para.my_node_id = g_uw_my_node_id;
    my_node_para.my_node_state = INIT_state;
    my_node_para.my_node_role = system_para.node_role;
    my_node_para.u16_mninnet_time = 5;
    my_node_para.par_id_2_flag = 0;
    
    
    speed_level_ctrl_model = ZZW_RFS_speed_level_ctrl_model;
    speed_level_ct_param = ZZW_RFS_speed_level_ctrl_para;
    cascade_ct_model = ZZW_RFS_link_slot_ctrl_model;
    cascade_ct_param = ZZW_RFS_link_slot_ctrl_para;
    

    
    init_neighbor_table(my_node_para.my_node_id);              
    init_cluster_neighbor_list(my_node_para.my_node_id);         
    init_routing_tables(my_node_para.my_node_id);   
//    init_frequency_hopping_sequence(system_para.mHopFrequency);
    
    rtt_engine_init();
    

    
    g_u8MyNodeId = my_node_para.my_node_id;

	RRM_Init();
    MacInitGlobalPara();
    MAC_INTRASYNC_RxCCData_first_flag = 0;
    

//    kalman_filter_init(0.001, 0.1, 1.0, 0.1, 0, 1);
    
    return 1; // 初始化成功
}

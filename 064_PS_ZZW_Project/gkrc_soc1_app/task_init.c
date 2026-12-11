
#include "wnc_route.h"
#include "mac_com.h"
#include "task_init.h"
#include "main.h"
#define _FILE_        ("task_init.c")


volatile int node_state;
volatile int my_node_id;
volatile int g_u8MyNodeId;
volatile int speed_level_ct_param;
volatile int cascade_ct_param;
volatile int speed_level_ctrl_model;
volatile int cascade_ct_model;

extern ZZW_SYSTEM_CONFIG_TYPE system_para;
u8 neighber_node_id[4];

/******************************º¯Êý¹¦ÄÜ***********************************************/
int zzw_init()
{
	my_node_id = system_para.mMac;
	g_u8MyNodeId = my_node_id;
	node_state = INIT_state;
	speed_level_ctrl_model = ZZZ_RFS_speed_level_ctrl_model;
	speed_level_ct_param = speed_level_ctrl_model;
	cascade_ct_model = ZZW_RFS_link_slot;
	cascade_ct_param = cascade_ct_model;

	Zzw_init_neighber(my_node_id);
	//Zzw_Route_Init();
	
    return 1;
}





int Zzw_init_neighber(int node_id)
{

	neighber_node_id[0] = 0;
	neighber_node_id[1] = 0;
	neighber_node_id[2] = 0;
	neighber_node_id[3] = 1;

	return 1;
}


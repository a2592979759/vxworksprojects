/*
 * main.h
 *
 *  Created on: 2023年9月12日
 *      Author: Renee1
 */

#ifndef SRC_MAIN_H_
#define SRC_MAIN_H_
#include "xil_types.h"

#define XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR  0x40000000
#define ZZW_PARAMETER_SET      0
/************全局变量定义和声明*************/
extern volatile int node_state;
extern volatile int my_node_id;
extern volatile int g_u8MyNodeId;
extern volatile int speed_level_ct_param;
extern volatile int cascade_ct_param;
extern volatile int speed_level_ctrl_model;
extern volatile int cascade_ct_model;
typedef struct zzw_system_config_type
{
	u8     mMac;                      /* MAC地址 */
	u16    mUserRate;                 /* 用户速率档*/
	u16    mTransmitPower;            /* 发射功率 */
	u16    mNetworkScale;             /* 网络规模 */
	u32    mFixedFrequency;           /* 定频频率 */
	u16    msystemMode;               /* 系统模式 */
	u16    mHopFrequency;             /* 跳频表号 */
	u16    mChannelNumber;            /* 信道号 */
	u16    mChannelBandwidth;         /* 信道带宽 */
	u16    mNetworkNumber;            /* 网络号 */
	u16    mWorkWaveform;             /* 工作波形 */
	u8     rf_rx_gain;                /* 射频增益 */
	u32    rf_frequency_point;        /* 射频频点 */

	u8     p2p_Role;                  /* 点对点角色 */
	u8     wire_dire_flag;            /* 天线模式*/
	u8     node_role;                 /* 节点角色*/

	u8	   DT_nodepair_Index;		  /* 定向传输节点对序号*/
	u8	   Destination_node;		  /* 目的节点*/
}ZZW_SYSTEM_CONFIG_TYPE;

/*节点时隙编号*/
typedef struct node_time_para_st
{
	u32 superframe_number;
	u32 complex_number;
	u32 slot_number;
	//u32 microslot_number;
	//u32 corres_node;
} node_time_para;

/*邻节点信息表*/
typedef struct neighber_node_information_st
{
	u8 neighber_node_id1;
	u8 neighber_node_id2;
	u8 DT_nodepair_Index ;
	u8 neighber_node_num;

} neighber_node_information;




//变量声明
//#define log_f							  (1)				/*测试模式1.组网2.固定波束直接数传3.测试*/

#define KOS_SUCCESS                       (1)
#define KOS_FAILURE                       (0)
#define Error                             (-1)
#define NODE_NUM                          (8)
#define py_init_complete                  (0)
#define active_phy                        (1)
#define arm2py_para                       (2)
#define systype_net                       (3)
#define systype_p2p                       (2)
#define systype_direc                     (1)
#define AN_SuFra                          (1)
#define DT_SuFra                          (2)
#define DATA_slot                         (2)
#define CONTROL_slot                      (1)
#define ZZW_HM_SUPER_FRAME_MS             (12)
#define ZZW_HM_COMPLEX_FRAME_MS           (ZZW_HM_SUPER_FRAME_MS/480)
#define ZZW_HM_SLOT_FRAME_MS              (ZZW_HM_COMPLEX_FRAME_MS/8)
#define ZZW_HM_MINSLOT_FRAME_MS           (ZZW_HM_SLOT_FRAME_MS/8)
#define ZZW_HM_COMPLEX_FRAME_NUM          (480)                   /* 时帧数 */
#define ZZW_HM_SLOT_FRAME_NUM             (8)                   /* 时隙数 */
#define ZZW_HM_MINSLOT_FRAME_NUM          (8)                   /* 微时隙数 */
#define INIT_state                        (0)
#define SCN_state                         (1)
#define NET_state                         (2)
#define SUCCESS                           (1)
#define FAILURE                           (0)
#define WORK_STATE                        (1)
#define ALLDATA_STATE                     (2)
#define ALLSEND_ALLREC                    (3)
#define MSG_BUF_SIZE                      (100)
#define MSG_NUM                           (10)
#define INT_NUM                           (0)
#define TIMER_INTERVAL                    (1000)
#define send_node                         (1)
#define rec_node                          (2)
#define FRAME_SIZE_1                      (1)
#define FRAME_SIZE_2                      (15)
#define FRAME_SIZE_3                      (134)
#define SHM_NAME                          "my_shm"   // 共享内存名称
#define SHM_SIZE                          (892 *134 *2)       // 共享内存大小
#define SHM_SIZE_CONTROL                  (892 *2)
#define NODE_ID_MAX                       (8)
#define MAX_PACKET_SIZE                   (876)  // 定义网络数据包最大为876字节
#define MAX_LIST_SIZE                     (876 * 10)  // 定义每个队列的最大长度为876*10字节

#define FRAME_BUFFER_SIZE                 (892)  // 定义MAC帧缓冲区的大小为1024字节
#define DEST_ADDR_OFFSET                  (18)   // MAC帧中目的地址的偏移量

#define max_packets                       (134)
#define C_SYS_OK                          (0)
#define C_SYS_ERR                         (-1)



/* ZZW出厂设置初始值 */
#define ZZW_RFS_MAC_ADDRESS_DEFAULT_VALUE               1        /* (MAC地址) */
#define ZZW_RFS_USER_RATE_DEFAULT_VALUE                 3        /* (用户速率) */
#define ZZW_RFS_TRANSMIT_POWER_DEFAULT_VALUE            1        /* (发射功率) */
#define ZZW_RFS_NETWORK_SCALE_DEFAULT_VALUE             6        /* (网络规模) */
#define ZZW_RFS_FIXED_FREQUENCY_DEFAULT_VALUE           50554    /* (定频频率) */
#define ZZW_RFS_OPERATING_MODE_DEFAULT_VALUE            1        /* (系统模式) 定向组网模式1*/
#define ZZW_RFS_HOP_FREQUENCY_DEFAULT_VALUE             0        /* (跳频表号) */
#define ZZW_RFS_CHANNEL_NUMBER_DEFAULT_VALUE            1        /* (信道号) */
#define ZZW_RFS_CHANNEL_BANDWIDTH_DEFAULT_VALUE         0        /* (信道带宽) */
#define ZZW_RFS_NETWORK_NUMBER_DEFAULT_VALUE            1        /* (网络号) */
#define ZZW_RFS_WORK_WAVEFORM_DEFAULT_VALUE             1        /* (工作波形) */
#define ZZW_RFS_RF_RX_GAIN                              0        /* 射频增益 */
#define ZZW_RFS_RF_FREQUENCY_POINT                      0        /* 射频频点 */
#define ZZW_RFS_P2P_ROLE                                1		 /* 1发送，2接收 */
#define ZZW_RFS_Wire_Dire_Flag                          1        /* 天线波束标志，1，固定2.自产生 */
#define ZZW_RFS_Node_Role                               2	     /* 节点角色 */
#define ZZW_RFS_DT_nodepair_Index                       1	     /* 定向传输节点对序号*/
#define ZZW_RFS_Destination_node                        5	     /* 目的节点*/
#define ZZW_RFS_link_slot                               1		 /* 级联数*/
#define ZZZ_RFS_speed_level_ctrl_model                  1

extern u8 log_f;
//函数声明


void zzw_main();
void py();
void mac_time_control();
void mac_SR_control();
uint32_t cascade_control(u32 link_slot);
int main();
uint32_t cascade_control1(u32 link_slot);
uint32_t speed_control(int con_speed_control);
int calculate_code_blocks(u32 speed_level, u32 cascade);
void hm_control_data_charge();
//uint32_t speed_control()；






//u32 slot_control();
//u8 slot_type();
//u8 directional();

//s32 net_main();
//void initQueue(u32 size);
//void enqueue(u32 value, char *data, u32 dataSize);
//void dequeue(u32 value, char *data, u32 dataSize);
//void insert_packet();
//void quchu();
//void remove_packet();
//void AOM_DebugInfo(char *param,...);
//s32 ServerSocketTask();
//
//u8 g_u8p2pDstId;
//u8 g_u8p2pDstIndex;




#endif /* SRC_MAIN_H_ */

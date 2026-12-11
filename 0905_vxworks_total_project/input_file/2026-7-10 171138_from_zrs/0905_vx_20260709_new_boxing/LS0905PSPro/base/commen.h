#ifndef NODE_STATE_H
#define NODE_STATE_H

#include <hm_IAR_route.h>
#include "mac_task_init.h"
#include "main.h"
#include "hm_ICR_route.h"



// ================================
// 枚举类型定义
// ================================
typedef enum {
    SLOT_UNKNOWN = 0,
    SLOT_BEACON,
    SLOT_CONTROL_SYNC,
    SLOT_CONTROL_REQUEST,
    SLOT_JOIN,
    SLOT_CONTROL_MAINT,
    SLOT_IDLE,
    SLOT_DATA_DYNAMIC,
    SLOT_DATA_FIXED
} SlotType;

// ================================
// 核心数据结构
// ================================




typedef struct {
    uint8_t cluster_head_id;
    uint8_t GW_node_id;
} NC_node_infor;

typedef struct {
    uint8_t dest_id;
    uint8_t source_id;
    uint8_t hop_count;
    uint8_t seq_num;
} INTRAINFOR_infor;

typedef struct {
    u8 MN_id;
    u8 allocated_slot;
} resource_allocation;

// ================================
// 帧结构定义
// ================================
typedef struct {
    u8  frame_type;
    u8  frame_len;
    u8  src_node_id;
    u8  dest_node_id;
} Control_Frame_Header;

typedef struct {
    u8  frame_type;
    u8  frame_len;
    u8  src_node_id;
    u8  dest_node_id;
    
    u16 cluster_head;
    u16 lifetime;
    u32 superframe_number;
    u32 slot_number;
    u8  tx2_slot[4];
    
    u8  redundancy[17];
    
    u16 crc;
} HelloFrame;

typedef struct {
    u8 head_id;
    u8 hop_count;
} neighbor_clusters;

typedef struct {
    u8  frame_type;
    u8  frame_len;
    u8  src_node_id;
    u8  dest_node_id;
    
    u8 cluster_head;
    u8 superframe_number;
    u8 slot_number;
    
    neighbor_clusters N_CH[MAX_ADJACENT_CLUSTERS-1];
    
    u16 crc;
} HelloBackFrame;


typedef struct {
    u8 RTT_node_id;
    u8 T1_frehop_num;
    u16 T1_slot;
    u32 T1_time_offset;
} MN_RTT_Time; 


typedef struct {
  
    u8  frame_type;
    u8  src_node_id;
    u16 slot_number;
    
    MN_RTT_Time MN_T1[4];//8byte_>32bit
    //of all 36bit

    u16 crc;
} IntraSyncFrame;

typedef struct {
    u8  frame_type;
    u8  frame_len;
    u8  src_node_id;
    u8  dest_node_id;
    
    u8 cluster_head;
    u16 slot_number;
    
    NC_node_infor NC_infor[2];
    
    INTRAINFOR_infor neighber_route[5];
    
    u8 reserve[6];
    
    u16 crc;
} INTRAINFOR_SYNC;

typedef struct {
    u8  frame_type;
    u8  frame_len;
    u8  src_node_id;
    u8  dest_node_id;
    
    u8 cluster_head;
    u16 slot_number;
    
    resource_allocation resource_allo[10];
    
    u8 reserve[10];
    
    u16 crc;
} STAT_CONF;

typedef struct {
    u8  frame_type;
    u8  frame_len;
    u8  src_node_id;
    u8  dest_node_id;
    
    u8 cluster_head;
    u16 slot_number;
    
    u32 back_sure;
    u32 timedelay_src;
    u8 reserve[22];
    
    u16 crc;
} STATE_CONF_BACK;

//typedef struct {
//    u8  frame_type;
//    u8  frame_len;
//    u8  src_node_id;
//    u8  dest_node_id;
//    
//    u32 timedelay_src;
//    u16 quitnet_flag;
//    u8 reserve[2];
//    
//    
//    u8 reserve1[24];//36
//    
//    u32 crc;
//} FIXED_DATA_FRAME;

typedef struct {
    u8  frame_type;
    u8  frame_len;
    u8  src_node_id;
    u8  dest_node_id;
    
    u16 superframe_number;
    u16 slot_number;
    
    u8 reserve[29];
    
    u16 crc;
} FIXED_DATA_FRAME;

typedef struct {
    u8  frame_type;
    u8  frame_len;
    u8  src_node_id;
    u8  dest_node_id;

    u16 superframe_number;
    u16 slot_number;

    /* rtt */
    u8  rtt_node_id;
    u8  T2_superframe_number;
    u16 T2_slot_number;

    u8 T1_frehop_num;
    u8 T1_superframe_number;
    u16 T1_slot_number;
    u32 T1_time_offset;
    
    u8 allocated_slot;
    u8 reserve[3];//36

    u32 rtc;
    u8 reserve1[8];//36

    u32 crc;
} Delayed_Entry_FRAME;

typedef struct {
    u8  frame_type;
    u8  frame_len;
    u8  src_node_id;
    u8  dest_node_id;

    u16 superframe_number;
    u16 slot_number;
    u8 reserve[28];//36

    u32 crc;
} Delayed_join_FRAME;

typedef struct {
    u8  frame_type;
    u8  frame_len;
    u8  src_node_id;
    u8  dest_node_id;

    u16 superframe_number;
    u16 slot_number;
    u8 reserve[28];//36

    u32 crc;
} ceshi_DATA_FRAME;

typedef struct {
    u8  frame_type;
    u8  T2_superframe_number;
    u16 T2_slot_number;
    
    u8 T1_frehop_num;
    u8 T1_superframe_number;
    u16 T1_slot_number;
    u32 T1_time_offset;
    
    u8 reserve[24];
    
    u32 crc;
} BEACON_FRAME;

typedef struct {
    u8 T1_node_id;
    u8 T1_superframe_number;
    u8 T1_slot_number;
    u8 shengji;
    u32 T1_time_offset;
} CHCTROL_FRAME_time;

typedef struct {
    u8  frame_type;
    u8  T2_superframe_number;
    u16 T2_slot_number;

    CHCTROL_FRAME_time CHCT_T1node_time[4];//4+32=36

    u32 crc;//以后低12位可用，现在低28位可用。
} CHCTROL_FRAME;

typedef struct {
    u8  frame_type;
    u8  frame_len;
    u8  src_node_id;
    u8  dest_node_id;

    u16 superframe_number;
    u16 slot_number;
    u32 timedelay_src;
    u8 reserve[24];

    u32 crc;
} DATA_FRAME_moni;

typedef struct {
    u8 frame_len;
    u8 frame_type;
    u8 next_hop_node;
    u8 last_hop_node;
    u8 source_node;
    u8 dest_node;
    u8 time_slot;
    u8 compl_slot;
    u8 super_slot;
    u8 T1_time_slot;
    u8 T1_compl_slot;
    u8 T1_super_slot;
    u32 T1_time_offset;
    
    Route_table route_info[3];
    
    u8 reserve[16];
} NET_Control_Frame;

typedef struct {
    uint32_t data_length;
    uint32_t rx_snr;
    uint32_t rx_rate;
    uint32_t rx_super_number;
    uint32_t rx_slot_number;
    uint32_t rx_slot_offset;
//    int rx_retime_offset;
    int16_t  rx_retime_offset;
    uint32_t frehop_num;
    uint32_t guding_offset;
    char    crcflag;
    Control_Frame_Header frame_control;
    HelloFrame hello_frame;
    HelloBackFrame hello_backframe;
    IntraSyncFrame Intra_SyncFrame;
    INTRAINFOR_SYNC Intrainfor_Sync_frame;
    STAT_CONF STAT_CONF_frame;
    STATE_CONF_BACK State_Conf_Back_frame;
    FIXED_DATA_FRAME FIXEDDATA_frame;
    BEACON_FRAME BEACON_frame;
    DATA_FRAME_moni DATA_moni_frame;
    CHCTROL_FRAME CH_con_frame;
    Delayed_Entry_FRAME Delayedentry_frame;
    Delayed_join_FRAME Delayedjoin_frame;
    node_time_para timestamp;
} ControlFrame_and_para;

typedef struct {
    u32 model_para;
    u32 dbf_para;
    u32 beam_number;
    u32 slot_tod;
    u32 remote_upgrade;
    u32 on_off;
    u32 SR_flag;
    u32 cascade;
    u32 speed_level;
    u32 code_blocks;
    u32 frame_flag;
} Para_control;

typedef struct MSG_MAC2PHY_at {
    u16 prim_id;
    u16 u16SuperFrameNum;
    u16 u16FrameNum;
    u16 u16TimeSlotNum;
    u16 u16MicroSlotNum;
    u16 u16MsgLength;
    u8  u8SlotState;
    u8  u8FrameFlag;
    u8  au8Rvd[2];
    u32 u32TbsLength;
    u8  u8Data[80];
} MSG_MAC2PHY;

typedef struct UDP_Packet_t {
    char destNode[16];
    char data[860];
    struct UDP_Packet_t *next;
} UDP_Packet;

typedef struct {
    uint32_t start_slot;
    uint32_t end_slot;
    SlotType slot_type;
    uint8_t sr_flag;
    uint8_t frame_type;
    uint8_t speed_level;
    uint8_t cascade;
} SlotConfig;

typedef struct {
    uint32_t start_slot;
    uint32_t end_slot;
    SlotType slot_type;
    uint8_t sr_flag;
    uint8_t frame_type;
    uint8_t speed_level;
    uint8_t cascade;
} SlotConfig1;

// ================================
// 时隙表
// ================================
static const SlotConfig slot_configs[] = {
    {0,     0,      SLOT_BEACON,           RADIO_RX,   FRAME_RX_BEACON       ,RATE_300K,     1},
    {1,     3,      SLOT_JOIN,             RADIO_RX,   FRAME_RX_SYNC         ,RATE_300K,     3},
    {4,     8,      SLOT_CONTROL_SYNC,     RADIO_TX,   FRAME_INTRACTRL       ,RATE_300K,     1},
    {9,     9,      SLOT_JOIN,             RADIO_RX,   FRAME_RX_CHCTRL       ,RATE_300K,     1},
    {9,     12,     SLOT_JOIN,             RADIO_RX,   FRAME_RX_JOIN         ,RATE_300K,     3},
    {13,    15,     SLOT_JOIN,    		   RADIO_RX,   FRAME_RX_JOIN         ,RATE_300K,     3}

};
static const SlotConfig1 CH_slot_configs[] = {
    {0,     0,      SLOT_BEACON,           RADIO_TX,   FRAME_BEACON       ,RATE_300K,     1},
    {1,     3,      SLOT_JOIN,             RADIO_TX,   FRAME_SYNC         ,RATE_300K,     3},
    {4,     8,      SLOT_CONTROL_SYNC,     RADIO_RX,   FRAME_RX_INTRACTRL ,RATE_300K,     1},
    {9,     9,      SLOT_JOIN,             RADIO_TX,   FRAME_CHCTRL       ,RATE_300K,     1},
    {10,    12,     SLOT_JOIN,             RADIO_RX,   FRAME_RX_JOIN      ,RATE_300K,     3},
    {13,    15,     SLOT_JOIN,    		   RADIO_RX,   FRAME_RX_JOIN      ,RATE_300K,     3}

};
#endif // NODE_STATE_H

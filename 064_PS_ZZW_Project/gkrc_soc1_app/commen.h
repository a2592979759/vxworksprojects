#include <wnc_route.h>

//typedef struct zzw_system_config_type
//{
//	u8     mMac;                      /* MAC地址 */
//	u16    mUserRate;                 /* 用户速率档*/
//	u16    mTransmitPower;            /* 发射功率 */
//	u16    mNetworkScale;             /* 网络规模 */
//	u32    mFixedFrequency;           /* 定频频率 */
//	u16    msystemMode;               /* 系统模式 */
//	u16    mHopFrequency;             /* 跳频表号 */
//	u16    mChannelNumber;            /* 信道号 */
//	u16    mChannelBandwidth;         /* 信道带宽 */
//	u16    mNetworkNumber;            /* 网络号 */
//	u16    mWorkWaveform;             /* 工作波形 */
//	u8     rf_rx_gain;                /* 射频增益 */
//	u32    rf_frequency_point;        /* 射频频点 */
//	u8     p2p_Role;                  /* 测试角色 */
//}ZZW_SYSTEM_CONFIG_TYPE;

/*节点状态*/
typedef struct node_state_para_st
{
	u8 node_state;
	u8 superframe_type;
	u8 system_type;
	u8 node_net_state;
	u8 slot_type;
	u8 direc_index;
} node_state_para;

/*节点时隙编号*/
//typedef struct node_time_para_st
//{
//	u32 superframe_number;
//	u32 complex_number;
//	u32 slot_number;
//	u32 microslot_number;
//	u32 corres_node;
//} node_time_para;

//控制帧数据体876字节
typedef struct {
//	u16 u32control_data_len;                        //控制帧数据体长度 2字节
//	STRU_LOCAL_ROUTE_LIST_INFO u256route_table[32];  //路由表 256字节
//	u64 Gps_info;                           //gps 8字节
//	u32 net_para;
	u8 reserved[828];
} Control_Frame_Data;

//控制帧帧头结构体
typedef struct {
	u8 proto_type;         // 协议类型
	u8 frame_type;         // 帧类型
    u16 frame_len;         // 帧长度
    u8 next_hop_node:4;     // 上一跳节点 ID
    u8 last_hop_node:4;     // 下一跳节点 ID

    u8 source_node:4;         // 目的节点 ID
    u8 dest_node:4;       // 源节点 ID
    u16 frame_seq_num;     // 帧序列号
    u8 tx_beam_index;     // 发波束号
    u8 rx_beam_index;     // 对端最优发波束号
    u8 u8NodeNetState;    //节点网络状态
    u8 reserver;		//
    //12

    u32 time_slot;
    u32 compl_slot;
    u32 super_slot;
    //12


    u32 au32Neigher_Info[8];
    //32

    u32 crc;
    //4

    //Control_Frame_Data control_data;	//480Byte

} Control_Frame_Header;

////gps信息结构体
//typedef struct {
//	u64 latitude;
//	u64 longitude;
//	u32 tv_sec_now;
//	u32 tv_nsec_now;
//} Gps_info;



typedef struct 
{
    u8             u8packType;      /* 消息类型 */
    u8             u8packLength;    /* 消息长度 */
}PACK_HEADER_PARA;


//数据帧帧头结构体
typedef struct {
	u8 proto_type;         // 协议类型
	u8 frame_type;         // 帧类型
    u16 frame_header_len;         // 帧长度
    u8 next_hop_node:4;     // 上一跳节点 ID
    u8 last_hop_node:4;     // 下一跳节点 ID
    u8 source_node:4;         // 目的节点 ID
    u8 dest_node:4;       // 源节点 ID
    u16 frame_seq_num;       //数据帧序号
    u8 u8FrameBlockNum;  //数据帧中级联个数
    u8 u8Speedlevel;        //速率档
    u16 u16HeadPara;      //数据包包头参数，暂时用于表示数据包的长度
    //12
//    u32 time_slot;
//    u32 compl_slot;
//    u32 super_slot;
    //12
//24B
} Data_Frame_Header;

//para
typedef struct {
	u32 model_para;         // 协议类型
	u32 dbf_para;         // 帧类型
    u32 beam_number;         // 帧长度
    u32 slot_tod;   // 上一跳节点 ID
    u32 remote_upgrade;    // 下一跳节点 ID
    u32 on_off;        // 目的节点 ID
    u32 SR_flag;
    u32 cascade;
    u32 speed_level;
    u32 code_blocks;
    u32 frame_flag;
    //44B

} Para_control;
/*
 * 定义队列结构体及相关操作函数。
 */

typedef struct {
    u8 *buffer;  // 缓冲区指针
    u32 head;  // 队首指针
    u32 tail;  // 队尾指针
    u32 size;  // 队列大小
} Queue;

/*任务表*/
typedef struct MSG_MAC2PHY_at
{
    u16           prim_id;                          /* 消息类型 */
	u16           u16SuperFrameNum;                 /*当前超帧号*/
    u16           u16FrameNum;                      /* 当前帧号 */
    u16           u16TimeSlotNum;                   /* 当前时隙号 */
	u16           u16MicroSlotNum;                  /* 当前时隙号 */
    u16           u16MsgLength;                     /* 消息长度 */
	u8            u8SlotState;                      /*时隙状态，入网状态或数传状态*/
	u8            u8FrameFlag;                       /*时隙收发标志位*/
	u8            au8Rvd[2];                        /*保留位*/
	
    u32           u32TbsLength;                      /* 数据部分字节数*/
	u8            u8Data[80];
    
} MSG_MAC2PHY;

typedef struct UDP_Packet_t
{
    char destNode[16];  // 目的节点字段
    char data[860];
    // 其他数据包字段...
    struct UDP_Packet_t *next;  // 链表节点指针
} UDP_Packet;


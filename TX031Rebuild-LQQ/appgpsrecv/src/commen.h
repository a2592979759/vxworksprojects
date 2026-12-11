#include "main.h"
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

/*
 * 定义队列结构体及相关操作函数。
 */

typedef struct {
    u8 *buffer;  // 缓冲区指针
    u32 head;  // 队首指针
    u32 tail;  // 队尾指针
    u32 size;  // 队列大小
} Queue;



typedef struct UDP_Packet_t
{
    char destNode[16];  // 目的节点字段
    char data[860];
    // 其他数据包字段...
    struct UDP_Packet_t *next;  // 链表节点指针
} UDP_Packet;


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

typedef struct {
	u8 u8frame_type;         // 帧类型
    u8 u8my_nodeid;         // 目的节点 ID
    u8 u8dest_node;       // 源节点 ID
    u8 u8par_id;     // 簇首ID
    //4
    u16 u16tx_beam_index;     // 发波束号
    u16 u16rx_beam_index;     // 接收波束号
    u16 u16peer_tx_beam;		//对端最优发波束
    u16 u16peer_rx_beam;		//对端最优收波束
    //8
    u8 u8data[24];		//数据

    u8 u8gps_info[20];

    u32 crc;
} HelloFrame;


typedef struct {
    u8  frame_type;
} Control_Frame_Header;

//数据帧帧头结构体
typedef struct {
	u8 proto_type;         // 协议类型
	u8 frame_type;         // 帧类型
    u16 frame_len;         // 帧长度
    u8 last_hop_node:4;     // 上一跳节点 ID
    u8 next_hop_node:4;     // 下一跳节点 ID
    u8 dest_node:4;         // 目的节点 ID
    u8 source_node:4;       // 源节点 ID
    u16 frame_seq_num;       //数据帧序号
    u8 u8FramePacketNum;  //数据帧中数据包的个数
    u8 u8PacketSn;        //数据块序号
    u16 u16HeadPara;      //数据包包头参数，暂时用于表示数据包的长度
//    u8 tx_beam_index;     // 最优发波束号

} Data_Frame_Header;

typedef struct {
    // 控制帧参数 (11个字段)
    uint32_t frame_header;			//物理层加的帧头
    uint32_t data_length;           // 数据长度
    uint32_t beam_id;               // 波束编号
    uint32_t rx_slot_number;        // 接收时隙号
    uint32_t frame_start_end_flag;  // 数据帧起始结束标识
    uint32_t slot_offset;           // 时隙内偏移
    uint32_t corr_peak_value1;      // 相关峰幅值1
    uint32_t corr_peak_value2;      // 相关峰幅值2
    uint32_t corr_peak_value3;      // 相关峰幅值3
    uint32_t rx_rate;               // 接收速率档
    uint32_t rx_snr;                // 接收信噪比
    uint32_t rx_azimuth_angle;      // 接收方位角

    Control_Frame_Header frame_control;

    HelloFrame hello_frame;
    HelloFrame hello_backframe;
    HelloFrame Intra_SyncFrame;

    node_time_para timestamp;
} ControlFrame_and_para;









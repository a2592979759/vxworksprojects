/*
 * zhaorunsen
 * route_table
 *
 */

#ifndef hm_rtt_h
#define hm_rtt_h

#include "commonvx.h"
#include "main.h"
#include "commen.h"


#define MAX_NEIGHBORS 50



// 邻居节点RTT状态
typedef struct {
    uint8_t dest_node_id;
    node_time_para T0;
    node_time_para T1;
    node_time_para T2;
    node_time_para T3;
    node_time_para T1_to_destnode;
    u8  valid_cnt;
    double last_RTT;
    uint8_t valid;                // 记录是否有效
} NeighborRTT;

// 全局RTT引擎状态

typedef struct {
    NeighborRTT neighbors[MAX_NEIGHBORS];  // 邻居RTT状态
    uint8_t neighbor_count;                // 邻居数量
    double avg_RTT_slot;
    double avg_RTT_cycle;
} RTT_Engine;

/* 中心节点时隙信息 */
typedef struct {
    u8 valid;  // 超帧号
    u16 superframe_number;
    u16 slot_number;        // 时隙号
    u32 time_offset;        // 时间偏移
    u8 frehop_num;
    u8 node_id;
    u8 lifetime;
} Center_node_time_para;

/* 中心节点时隙信息 */
typedef struct {
	Center_node_time_para CENTER_RTT_T1[CH_MAX_NODES];
    u8 neighber_cnt;        //
    u8 u8current_nodeid;
} CH_node_time_para;

// timedelay
typedef struct {
    u8 source_node_id;
    int  delayofnode;
    uint8_t valid;                // 记录是否有效
} Time_delay_of_one;

typedef struct {
    u8 node_num;
    Time_delay_of_one  delayofnode[4];
} Time_delay;


// 定义二级节点选择标准的结构体
typedef struct {
    uint8_t node_id;           // 节点ID
    uint8_t hop_count;         // 跳数
    uint16_t seq_num;          // 序列号（反映路由新鲜度）
    float last_update;        // 最后更新时间
    uint8_t neighbor_count;    // 邻居数量（需要通过其他方式获取）
    uint8_t link_quality;      // 链路质量（0-100）
    uint8_t battery_level;     // 电池电量（0-100，如果有）
    uint16_t score;            // 综合评分
} CandidateNode;


void rtt_engine_init();
void rtt_rec(NET_Control_Frame* frame,uint32_t slot_offset);
void rtt_updata(uint8_t node_id,uint8_t t1_flag,uint32_t slot_offset,NET_Control_Frame* frame);
void avg_rtt_jisuan();
void rtt_jisuan(int i);
void T1_jisuan(uint8_t destAddr);
void valid_jisuan(uint8_t destAddr);
int T1(ControlFrame_and_para* frame,uint32_t slot_offset,uint8_t sender_id);
int T2(ControlFrame_and_para* frame,int retime_offset,uint8_t sender_id);
int T3(ControlFrame_and_para* frame,uint32_t slot_offset,uint8_t sender_id);
extern RTT_node_time_para Dis_RTT_time;
extern CH_node_time_para CH_RTT_T3;
void mac_chabnormal_quit();
void mac_chactive_quit();
void mac_mnabnormal_quit();
void mac_mnactive_quit();


#endif /*hm_rtt_h*/

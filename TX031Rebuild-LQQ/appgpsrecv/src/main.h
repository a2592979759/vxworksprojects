/*
 * main.h
 *
 *  Created on: 2023年9月12日
 *      Author: Renee1
 */

#ifndef SRC_MAIN_H_
#define SRC_MAIN_H_

#include "xil_types.h"
#include <vxWorks.h>
#include <sysLib.h>
#include <stdio.h>
unsigned long long _ts_start;
double _ts_freq;
#define TS_INIT()   do{_ts_freq = (double)sysTimestampFreq();}while(0)
#define TS_START()  do{_ts_start=sysTimestamp();}while(0)
#define TS_END_US() ((double)(sysTimestamp() - _ts_start) / _ts_freq * 1000000.0)

#define UN_EXTERN
/*------------------------ 宏定义常量 ------------------------*/


//bram

#define XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR					0

// 系统参数
#define MAX_NODES               6
#define CH_MAX_NODES            3
#define NODE_ID_MAX             6

// 系统类型
#define py_init_complete        0
#define systype_danzaibo        2
#define systype_tiaopin         1
#define systype_dingpin         0
#define active_phy              1

// 时隙规划
#define ZZW_HM_SLOT_FRAME_NUM   200
#define ZZW_HM_COMPLEX_FRAME_NUM   100
#define ZZW_HM_SUPER_FRAME_NUM  10

#define ZZW_BASE_LINK_SLOT_NUM  1
#define ZZW_NETCTRL_LINK_SLOT_NUM  4
#define ZZW_NETDATA_LINK_SLOT_NUM  196

// 节点状态
#define INIT_state              0   //
#define SCAN_state              1   //
#define Election_state          2   //
#define IS_state                3   //
#define IS2_state               4   //
#define ICN_state               5   //
#define DT_state                6   //

// 节点角色
#define SS_Node                 5   //
#define CH_Node                 4   //
#define GW_Node                 3   //
#define MN_Node                 2   //
#define IS_Node                 1   //
#define UK_Node                 0   //

#define IS_MN_Node              6   //
#define DL_MN_Node              7   //

// 收发状态
#define RADIO_IDLE              99
#define RADIO_TX                5
#define RADIO_RX                3

// ================================
// 组网阶段帧类型定义
// ================================
// 帧类型
#define FRAME_UNKNOWN           0x00   // 未知帧
#define FRAME_HELLO             0x01   // Hello帧
#define FRAME_HELLO_BACK        0x02   // Hello反馈帧
#define FRAME_INTRA_SYNC        0x03
#define FRAME_NETCTRL           0x05

#define FRAME_DATA 				0x06
//#define FRAME_ELECTION          0x05
//
//#define FRAME_CTRL              0x07

// 接收帧类型
#define FRAME_RX_HELLO          0x0A   // 接收Hello帧
#define FRAME_RX_HELLO_ACK      0x0B   // 接收Hello反馈帧
#define FRAME_RX_INTRA_SYNC     0x0C
#define FRAME_RX_NETCTRLL       0x0D

#define FRAME_RX_STATE_CONFIRM  0x0E
#define FRAME_RX_DATA           0x0F

//#define FRAME_RX_ELECTION       0x10
//
//#define FRAME_RX_CTRL           0x11
//#define FRAME_RX_RESERVED       0x12

// ================================
// 网络运行阶段帧类型定义
// ================================
//#define FRAME_BEACON        20
//#define FRAME_SYNC          21
//#define FRAME_INTRACTRL     22
//#define FRAME_CHCTRL        23
//#define FRAME_JOIN          24
//#define FRAME_INTERCTRL     25
//#define FRAME_INTERSOURCE   26
//#define FRAME_DATA          27
//#define FRAME_FIXED_DATA    28
//#define FRAME_ceshi    		29
//
//
//#define FRAME_RX_BEACON        30
//#define FRAME_RX_SYNC          31
//#define FRAME_RX_INTRACTRL     32
//#define FRAME_RX_CHCTRL        33
//#define FRAME_RX_JOIN          34
//#define FRAME_RX_INTERCTRL     35
//#define FRAME_RX_INTERSOURCE   36
//#define FRAME_RX_DATA          37
//#define FRAME_RX_FIXED_DATA    38



// 速率档定义
#define RATE_ruwang             1   // 4-1
#define RATE_weihu              2   // 4-2
#define RATE_300M               9   // 300Mbps (最高)

// 网络参数
#define SUPERFRAME_SLOTS        50
#define MAX_BACKOFF             40

// 返回码
#define KOS_SUCCESS             1
#define KOS_FAILURE             0
#define Error                   (-1)

// 通用定义
#define MSG_BUF_SIZE            100
#define MSG_NUM                 10
#define INT_NUM                 0
#define TIMER_INTERVAL          1000
#define SHM_NAME                "my_shm"         // 共享内存名称
#define SHM_SIZE                (892 * 134 * 2)  // 共享内存大小
#define SHM_SIZE_CONTROL        (892 * 2)        // 控制信息共享内存大小
#define MAX_PACKET_SIZE         876              // 网络数据包最大大小
#define MAX_LIST_SIZE           (876 * 10)       // 队列最大长度
#define FRAME_BUFFER_SIZE       892              // MAC帧缓冲区大小
#define DEST_ADDR_OFFSET        18               // MAC帧目的地址偏移量

// 数据包相关
#define false                   0  // 无效
#define true                    1  // 有效
//#define C_SYS_OK                0
//#define C_SYS_ERR               (-1)

#define MAX_ADJACENT_CLUSTERS 16
#define MAX_ROLE_GATEWAY 10
#define MAX_HOPS 10


/*------------------------ 类型定义 ------------------------*/

// 系统消息头
typedef struct {
    u8 u8SysType;    // 系统类型
    u8 u8MsgType;    // 消息类型
} STRU_MSG_HEADER;

// 系统配置参数
typedef struct {
    u8  mMac;                // MAC地址
    u16 mNodestate;           // 用户速率档
    u16 mTransmitPower;      // 发射功率
    u16 mNetworkScale;       // 网络规模
    u32 mFixedFrequency;     // 定频频率
    u16 msystemMode;         // 系统模式
    u16 mHopFrequency;       // 跳频表号
    u16 mChannelNumber;      // 信道号
    u16 mChannelBandwidth;   // 信道带宽
    u16 mNetworkNumber;      // 网络号
    u16 mWorkWaveform;       // 工作波形
    u8  rf_rx_gain;          // 射频增益
    u32 rf_frequency_point;  // 射频频点
    u8  p2p_Role;            // 点对点角色
    u8  wire_dire_flag;      // 天线模式
    u8  node_role;           // 节点角色
} ZZW_SYSTEM_CONFIG_TYPE;

// 节点本地参数
typedef struct {

    u16 my_node_id;          //
    u8  my_node_role;        //
    u8  my_node_state;       //
    u32  my_lifetime;         //


    u8  spd_lvl;
    u8  cas;
    u8  tx_pwr;              //
    u8  frenum;                  //

    u16 clst_id;
    u16 par_id;
    u16 par_id_lifetime;
    u16 sync_time;
    u16 sync_id;
    u8  sync_valid;
    u8  IS_Node_flag;

    u8 tx1_slot[5];
    u8 tx2_slot[5];
    u8  src_check_slot;
    int delayof_parid;
    int delayof_parid1;

    u8  bat_lvl;
    u8  GW_Node_of_CH;
    u8  allocated_slot;
    u8  allocated_slot_flag;


    u16 slottime;
    u16 superslottime;

    u16 u16_mninnet_time;
    u16 par_id_2;			//	子节点
    u16 par_id_2_flag;
    u16 quit_flag;


} NodeLocalParams;

// 节点时隙信息
typedef struct {
    u32 superframe_number;   // 超帧
    u32 complex_number;         // 时隙
    u32 slot_number;          // 微时隙
} node_time_para;

// RTT节点时隙信息
typedef struct {
	u16 superframe_number;   // 超帧号
    u16 slot_number;         // 时隙号
//    u16 time_offset;         // 时间偏移
    u32 time_offset;         // 时间偏移
    u8 flag;                // 状态标志
} RTT_node_time_para;




// 控制参数
typedef struct {
    u8 frame_flag;            // 帧标志位
    u8 SR_flag;
    u8 speed_level;
    u8 cascade;
    u8 code_blocks;
    u16 beam_num;
} ControlParams;


typedef struct{
	unsigned int shixi;						/*时隙*/
	unsigned int chaozhen;					/*超帧*/

}TimeGap_t;

typedef struct{/*时间上报 PL->PS   */
	TimeGap_t 		timeGap;
	unsigned int	timeSetAck_time			:1;
	unsigned int	timeSetAck_shixi		:1;
	unsigned int	timeSetAck_chaozhen		:1;
	unsigned int	res						:29;
}TimeSet_Res;


typedef struct{	/*时间设置与校准指令*/
	int shixiShift		:16;						/*时隙偏移个数*/
	int chaozhenShift	:16;						/*超帧偏移个数*/
	int	timeShift;									/*时钟偏移*/
}TimeSet_Cmd;


typedef struct {//信道控制参数
    unsigned int GPIOPin            :8;//0：消息下发中断；1：时间设置与校准指令中断)
    unsigned int resv1		        :8;/*  */
    unsigned int framType 			:8;/*该时隙发送帧或接收帧消息类型：控制帧：0x01   数据帧：0x02*/
    unsigned int R_T_Status         :8;/* 空闲时隙：0       发送时隙：1     接收 时隙：2 */
    unsigned int workMode			:8;//工作模式0 定频 1跳频  2单载波
    unsigned int cascadeSlot		:8;//目前为1，暂不考虑多时隙级联
    unsigned int speed				:8;//速率档0->入网帧，1->250K，2->500K,3->2M,4->5M
    unsigned int symbolspeed		:8;//符号速率等级00->2M，01->4M，10->8M，11->16Msps
} chanCtrlPara_t;

//######################发参############################

typedef struct{//发参

	chanCtrlPara_t  chanpara;          	    					/*信道控制参数 */
	unsigned int    sendFramLen;								/*发送帧长度*/
			 int    receivetd;		    					    /*TIMEDELAY*/
	unsigned int    freqCode[300];							    //跳频点序列
	unsigned int    data[1600];			    					/*用户信息比特*/
	unsigned int    netstat;									/*网络状态标识  1:当前处于时隙模式1下，2:当前处于时隙模式2下*/
	unsigned int    PN[4];
	unsigned int    WALSH[5];


	unsigned int     resv[86];
}SendMsg_t;



extern u8 log_f;
//函数声明

/*------------------------ 外部变量声明 ------------------------*/
extern u8 log_f;                   // 日志标志
extern volatile int speed_level_ct_param;
extern volatile int cascade_ct_param;
extern volatile int speed_level_ctrl_model;
extern volatile int cascade_ct_model;
extern int MAC_INTRASYNC_RxCCData_first_flag;
extern NodeLocalParams my_node_para;
extern u8  g_uc_read_ad_data_flag;
extern u8  g_uc_write_ad_data_flag;
extern s32 s32Socket;                      // 套接字句柄
extern struct sockaddr_in addr1;           // 网络地址结构
extern unsigned int g_SlotMode;
extern u8 ap_cmd_type;
extern u32 beidou_rtc;
extern u8 active_quitnet;
extern u8 changged;
extern u32 flag_ofmnquit;
extern u32 slot_jisuan;
extern u8 u8firstrx_flag;
extern u8 u8Chfirstrx_flag;
extern u8 u8secondrx_flag;
extern node_time_para my_time_para;
extern node_time_para new_time;
extern ControlParams ctrl_para;
extern int beam_buffer[4];
/*------------------------ 函数声明 ------------------------*/

void zzw_main();
void py();
void mac_time_control();
void mac_zsm();
int main();
int get_beam_from_three_slots_ago(u32 current_time_slot);
int mac_INIT_state_control();
int mac_SCAN_state_control();
int mac_DT_state_control();
u32 slot_control();
u8 slot_type();
u8 directional();

s32 net_main();
void initQueue(u32 size);
void enqueue(u32 value, char *data, u32 dataSize);
void dequeue(u32 value, char *data, u32 dataSize);
void insert_packet();
void quchu();
void remove_packet();
void AOM_DebugInfo(char *param,...);
s32 ServerSocketTask();

u8 g_u8p2pDstId;
u8 g_u8p2pDstIndex;

extern volatile u32 ps_bram_flag;
extern volatile u32 micro_intrr_flag;
extern volatile u32 u32MicroSlotNum;
extern volatile u32 intrr_type;
extern volatile u32 u32TimeSlotnum;
extern unsigned int beidou_rtc;

#endif /* SRC_MAIN_H_ */

/*
 * wire_order_creat.h
 *
 *  Created on: 2023年9月13日
 *      Author: Renee1
 */

#ifndef SRC_WIRE_ORDER_CREAT_H_
#define SRC_WIRE_ORDER_CREAT_H_


#include "main.h"
#include "xparameters.h"
#include <stdint.h>

// 波束相关定义
#define BEAM_NUM_TOTAL       300     // 总波束数量
#define BEAM_BROADCAST       1000       // 广播波束
#define SCAN_SLOT_THRESHOLD1 90000   // 第一阈值
#define SCAN_SLOT_THRESHOLD2 96000   // 第二阈值
#define SCAN_SLOT_MAX        100000  // 最大时隙数
#define CYCLE_SLOTS_300      300     // 300时隙周期
#define CYCLE_SLOTS_20       20      // 20时隙周期
#define CYCLE_BEAM_SWEEP     20      // 波束扫描轮数
#define BEAM_ADJUST_RANGE    10      // 波束调整范围





// 波束对结构体
typedef struct {
    int slot_num;
    int peer_tx_beam;
    int local_rx_beam;
    uint8_t sender_id;
    int local_optimal_tx_beam;
    u8 tx_beam_valid;
    u8 rx_beam_valid;
    int SNR;                    // 信噪比
} BeamPairInfo;

// 最优波束对管理器
typedef struct {
    BeamPairInfo best_pair;      // 当前最优波束对
    u8 initialized;            // 是否已初始化
    int beam_history_count;      // 历史波束对计数
} BestBeamPairManager;






























void CCreate(int wire_dire_flag, int node_role, int beam_number, int slot_flag);
int SCommand(int wire_dire_flag, int node_role, int slot_number, int microslot_number);
int BCommand(int wire_dire_flag, int node_role, int beam_number, int tx_rx_flag);
int getWireNum(int wire_dire_flag, int node_role, int beam_number, int slot_flag);
int wire_main();
int custom_WireNum(int beam_number, int slot_flag);
void assign_0x41(unsigned char *command, int beam_num,int node_role);
void assign_0x22(unsigned char *command, int beam_num,int node_role);
void assign_0x12(int wire_dire_flag, int node_role, int counter_microslot_number);
void assign_0x21(int wire_dire_flag, int node_role, int counter_microslot_number);
void assign_0x3C(int wire_dire_flag, int node_role, int counter_slot_number, int counter_microslot_number);
int getWireNum0x3C(int wire_dire_flag, int node_role, int counter_slot_number);
int getWireNum0x12(int node_role,int counter_microslot_number);
void temperature(unsigned char *command, int chip_num, int counter_num);
void update_beam_pair(int slot_num,int peer_tx_beam,int local_rx_beam,int local_tx_beam,uint8_t sender_id,int SNR);
void get_best_beam_pair();
uint32_t Mac_ReturnWaveBeamNo(
    uint8_t u8NodeId,
    uint8_t u8NodeState,
    uint8_t u8Noderole,
    uint32_t u32Slotnum);
#define Ground_Slave_Node  0
#define Ground_Master_Node 1
#define Aerial_Node        2

#define Wire_flag_Init          1
#define Wire_flag_up            2

#define Trans              5
#define Recieve            3

#define Wire_1             1
#define Wire_2             2
#define Wire_3             3
#define Wire_Failure       -1

/*指令0x12*/
typedef struct state_0x12
{
	u8 command;
	u8 wire_dire_flag;
	u8 wire_num;
	u8 node_role;

	u8 data[22];
} state_0x12;




#endif /* SRC_WIRE_ORDER_CREAT_H_ */

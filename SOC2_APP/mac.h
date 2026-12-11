#ifndef _MAC_H_
#define _MAC_H_



#include "globals.h"



/*
 * 测试指令发送函数，将测试指令打包写入bram
 */
void testCommandSend(unsigned int main_FPGA,unsigned int slave_FPGA,unsigned int test_number,unsigned int test_type,unsigned int test_content);

/*
 * 测试结果接收函数
 */
void testDataRecv(void);

/*
 * 全部按顺序测试一次
 */
void allTestCommand(void);

/*
 * 读取PL上报状态任务
 */
void readStatusTask(void);

/*
 * 读取PL上报状态
 */
void getPLStatus(void);

/*
 * 接收上位机阈值设置数据函数
 */
void hostDataRecvTask(void);



#endif //_MAC_H_

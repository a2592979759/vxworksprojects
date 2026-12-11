#ifndef _GT_H_
#define _GT_H_



#include "../globals.h"



/*
 * 先进行SOC2的所有GT链路的测试
 */
void testSOC2GT(void);

/*
 * 进行其他GT链路的测试
 */
void testAllGT(void);

/*
 * GT测试结果接收处理函数
 */
void recvGTData(int main_FPGA);



#endif //_GT_H_

#ifndef _AD_DA_H_
#define _AD_DA_H_



#include "../globals.h"



/*
 * ADC数据测试
 */
void testAdcData(void);

/*
 * ADC/DAC位宽测试
 */
void testAdcDacBit(void);

/*
 * ADC/DAC数据测试结果接收处理函数
 */
void recvAdcData();

/*
 * ADC/DAC位宽测试结果接收处理函数
 */
void recvAdcDacBit(void);



#endif //_AD_DA_H_

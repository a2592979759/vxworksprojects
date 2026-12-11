#ifndef _SOC_H_
#define _SOC_H_



#include "../globals.h"



/*
 * CPU占用率计算函数
 */
void cpuUtilization(void);

/*
 * CPU占用率回调函数
 */
void spyCallback(const char *fmt, ...);

/*
 * 内存占用率计算函数
 */
void memUtilization(void);

/*
 * 磁盘占用率计算函数
 */
void diskUtilization(void);



#endif //_SOC_H_

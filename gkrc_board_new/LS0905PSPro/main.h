#ifndef _MAIN_H_
#define _MAIN_H_
/*
 * @File:main.h
 * @Author: zhouyu
 * @Date:2024-7-18
 * @Description: main.h包含整个工程公用性质代码
 *      (1)标准头文件、库文件、自定义头文件
 *      (2)全局宏定义、声明等
 * @Other
 *
 */

/* C include files. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
//#include <stat.h>
#include <stdarg.h>
#include <time.h>

/* vxWorks include files. */

#include <vxworks.h>
#include <taskLib.h>
#include <semLib.h>
#include <msgQLib.h>
#include <logLib.h>
#include <iv.h>
#include <intLib.h>
#include <sysLib.h>
#include <math.h>
#include <socket.h>
#include <in.h>
#include <.\tipc\tipc.h>

/* User include files. */
//#include "fmql_gpio.h"//GPIO驱动
#include "gpio_emio.h"
#include "softwareVersion.h"
#include "mac.h"
#include "pldriver.h"
#include "intNumDefine.h"
#include "bram.h"
#include "gpio/fmql_gpio.h"
#include "gic/vxGic.h"
/*全局宏定义*/

//#define ZHU_ZHAN //主站--端机1     外同步时基站
#define CONG_ZHAN //从站--端机2      外同步非时基站


extern int g_isrFlag;
extern unsigned int g_SendMsgFlag;
extern unsigned int g_SendTimeFlag;

extern char SoftWareVersion[20];
//extern FGpioPs_T GPIOC; //Bank C 包含EMIO0~31
extern unsigned char g_srcData[];
extern unsigned int g_srcData1[];

void getTotalVer(void);
void debug_printf(int enable, const char *format, ...);
void Status_printf(int enable, FILE *fp, const char *format, ...);
void Debug_PrintArr( int enable, char *Promt, unsigned char *buf, int len);
void Debug_PrintArrUint32( int enable, char *Promt, unsigned int *buf, int len, int jinzhi);

void BramReadTest(void);
void BramWriteTest(int select);





void testdeviceInit(void);
#endif


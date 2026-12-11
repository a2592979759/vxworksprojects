#ifndef _TESTLOG_H_
#define _TESTLOG_H_



#include "globals.h"



#define LOGFILENAME "/mmc0:0/log.txt"							//日志文件名
#define TEMPORARY_LOGFILENAME "/mmc0:0/log/temporary_log.txt"		//临时日志文件名



/*
 * 创建并将字符串输出到日志文件
 */
void testLogPrint(const char *write_data, int dev);



#endif //_TESTLOG_H_

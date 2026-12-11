/******************************************************************************
* Copyright (C) 2023    
* 功能：	1.调试函数 printf()、	logMsg()	的重定义
* 		2.调试数据批量输出
*		3.调试数据缓存输出
******************************************************************************/
#include <stdio.h>
#include <logLib.h>
#include "common_allfile.h"
#define OPEN_DEBUG 			(1)
#define CLOSE_DEBUG 		(0)
#define MAX_CACHEBUF_LEN 	(150)

/* 调试打印开关*/
char OPEN_DEBUG_FLAG = CLOSE_DEBUG;
char TEST_COUNT = 0;

/* cache 缓存数组参数定义*/
char cache_buf[] = {0};
int  cache_bufLen_pr = 0;

//*****************************************************************************
//  名称: printf_debug
//  功能: 打印数组	  
//  返回: 0
//  注释:  
//  日期: 2023年5月 
//*****************************************************************************
int printf_debug(char *format, ...)
{
	if(OPEN_DEBUG_FLAG == OPEN_DEBUG){
		va_list args;
		va_start(args,format);
		vprintf(format,args);
		va_end(args);
	}
	return 0;
}
//*****************************************************************************
//  名称: logMsg_debug
//  功能: 打印数组	 
//  返回: 0
//  注释:  
//  日期: 2023年5月 
//*****************************************************************************
int logMsg_debug(char *fmt,int *arg1,int *arg2,int *arg3,int *arg4,int *arg5,int *arg6)
{
	if(OPEN_DEBUG_FLAG == OPEN_DEBUG){
		logMsg(fmt, arg1, arg2, arg3, arg4, arg5, arg6);
	}
	return 0;
}
//*****************************************************************************
//  名称: printf_data
//  功能: 打印数组	 
//  参数: 数组	 
//       长度   
//  返回: 0
//  注释:  
//  日期: 2023年5月 
//*****************************************************************************
int printf_data(char *buf,int len)
{
	int count = 0;
	if(OPEN_DEBUG_FLAG == OPEN_DEBUG){
		 for(count = 0; count < len; count++)
		 {
			printf("0x%x	",buf[count]); 
		 }
	}
	return 0;
}
//*****************************************************************************
//  名称: logMsg_data
//  功能: 打印数组	 
//  参数: 数组	 
//       长度   
//  返回: 0
//  注释:  
//  日期: 2023年5月 
//*****************************************************************************
int logMsg_data(char *buf,int len)
{
	int count = 0;
	if(OPEN_DEBUG_FLAG == OPEN_DEBUG){
		 for(count = 0;count < len;count++)
		 {
			logMsg_debug("0x%x	",buf[count],2,3,4,5,6); 
		 }
	}
	return 0;
}
//*****************************************************************************
//  名称: check_dataType_len
//  功能: 检测程序运行环境 数据类型长度	    
//  返回: 0
//  日期: 2023年5月 
//*****************************************************************************
int check_dataType_len()
{
	printf("char		:%d		\n",sizeof(char));
	printf("int			:%d		\n",sizeof(int));
	printf("UINT16		:%d		\n",sizeof(UINT16));
	printf("UINT32		:%d		\n",sizeof(UINT32));
	printf("short		:%d		\n",sizeof(short));
	printf("long		:%d		\n",sizeof(long));
	printf("long long	:%d		\n",sizeof(long long));
	return 0;
}
int test_all()
{
	printf_debug("printf_debug char	:%d	\n",sizeof(char));
	logMsg_debug("logMsg_debug int	:%d	\n",sizeof(int),2,3,4,5,6);
	return 0;
}

void printf_v()
{
	printf("soft version 2023\n");
	printf("SoftWare Make Time: %s , %s\n",__DATE__,__TIME__);
}


/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: sys_type_def.h
*
* 功能说明: 定义数据类型
*
* 修改历史:
* 编号    日期          修改人               内容描述
* 001   20230531    liujisheng      创建基础版本
*******************************************************************************/
#ifndef SYS_TYPE_DEF_H
#define SYS_TYPE_DEF_H

//#include "xil_types.h"
#include "fmsh_common_types.h"



#define C_SYS_OK   (0)
#define C_SYS_ERR   (-1)
//#define TRUE   (1)
//#define FALSE   (0)


typedef signed int SYS_STATUS;

typedef unsigned int SYS_BOOL;
#if 0
typedef signed char s8;
typedef unsigned char u8;
typedef signed short int s16;
typedef unsigned short int u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long int s64;
typedef unsigned long long int u64;
typedef float f32;
typedef double f64;
#endif





#endif /*SYS_TYPE_DEF_H*/

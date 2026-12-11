/****************************************************************
*commmonvx.h
****************************************************************/
#ifndef _COMMONVX_H__
#define _COMMONVX_H__

//#include <vxWorks.h>
//#include <sockLib.h>
//#include <inetLib.h>
//#include <hostlib.h>
#include <math.h>    
//#include <stdioLib.h>
//#include <strLib.h>
//#include <ioLib.h>
//#include "fioLib.h"
//#include <lstLib.h>
//#include <rngLib.h>
//#include <taskLib.h>
//#include <timers.h>
#include <xdevcfg_plvx.h>

typedef unsigned char  u8;
typedef unsigned short u16;
typedef unsigned int   u32;
//typedef uint64_t uint64;
//typedef int32_t int32_t;
//typedef  int   s32;
//typedef	short		s16;
//typedef	char		s8;
/*typedef unsigned long UINTPTR;*/

#ifndef NULL
#define NULL		0U
#endif

#define FPGA_SUCCESS                    0
#define FPGA_FAIL                       -1

#define POS(n)		(1 << n)
#define MASK(n)		((1 << n) - 1)

#define vxReadl(addr)        *(volatile u32 *)(addr)
#define vxWritel(data, addr)    *(volatile u32 *)(addr) = (data)

#define vxRead32(addr)        *(volatile unsigned int *)(addr)
#define vxWrite32(addr, data) *(volatile unsigned int *)(addr) = (data)

typedef void (*Xilvx_ExceptionHandler)(void *data);
typedef void (*Xilvx_InterruptHandler)(void *data);

int check_data_flag_little(unsigned char *pdata, int len);
int check_data_flag_big(unsigned char *pdata, int len);
int zynq_load_fs(char *pFilePath);

u32 get_reg_val(u32 addr, u8 off, u8 bits);
void set_reg_val(u32 addr, u8 off, u32 val, u8 bits);
void modify_reg_val(u32 addr, u8 off, u32 val, u8 bits);



#endif /*_COMMONVX_H__*/





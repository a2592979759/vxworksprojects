/**
 * @Filename : feng_type.h
 * @Revision : $Revision：1.00 $
 * @Author : Feng(更多编程相关知识和源码见微信公众号：不只会拍照的程序猿，欢迎订阅)
 * @Description : 数据类型自定义和类操作公用接口声明和定义
**/

#ifndef __FENG_TYPE_H__
#define __FENG_TYPE_H__

/* 变量类型定义 */
typedef char  						s8_t;
typedef unsigned char  				u8_t;
typedef short 	 					s16_t;
typedef unsigned short  			u16_t;
typedef int  						s32_t;
typedef unsigned int  				u32_t;
typedef long long  					s64_t;
typedef unsigned long long			u64_t;

/* 只读变量类型定义 */
typedef char const					sc8_t;
typedef unsigned char const 		uc8_t;
typedef short const 	 			sc16_t;
typedef unsigned short const  		uc16_t;
typedef int const 					sc32_t;
typedef unsigned int const  		uc32_t;
typedef long long const  			sc64_t;
typedef unsigned long long const 	uc64_t;		

/* 易变变量类型定义 */
typedef volatile char				vs8_t;
typedef volatile unsigned char 		vu8_t;
typedef volatile short 	 			vs16_t;
typedef volatile unsigned short  	vu16_t;
typedef volatile int 				vs32_t;
typedef volatile unsigned int  		vu32_t;
typedef volatile long long  		vs64_t;
typedef volatile unsigned long long vu64_t;

/* 类操作，不带参数 */
#define CLASS_CALL_0(THIS, func)			((THIS)->func(THIS))

/* 类操作，带参数 */
#define CLASS_CALL(THIS, func, args...)		((THIS)->func(THIS, args))

/**
 *  访问指定结构体成员
 *  @st - 结构体   		mem - 成员变量		off - 偏移量
**/
#define ST_MEM(st, mem)				st.mem
#define ST_MEM_OFF(st, mem, off)	st.mem[off]

#define TASK_SET(st, rs, pos)		do {	\
										ST_MEM(st, bSem).period = rs[pos].period;		\
										ST_MEM(st, task).core = rs[pos].core;		\
										ST_MEM(st, task).priority = rs[pos].priority;	\
									} while (0)

#define TASK_OFF_SET(st, of, rs, pos)	do {	\
											ST_MEM_OFF(st, bSem, of).period = rs[pos].period;		\
											ST_MEM_OFF(st, task, of).core = rs[pos].core;		\
											ST_MEM_OFF(st, task, of).priority = rs[pos].priority;	\
										} while (0)

#define ST_PMEM(st, mem)			st->mem
#define ST_PMEM_OFF(st, mem, off)	st->mem[off]

#define TASK_PSET(st, of, rs, pos)	do {	\
										ST_PMEM_OFF(st, bSem, of).period = rs[pos].period;		\
										ST_PMEM_OFF(st, task, of).core = rs[pos].core;		\
										ST_PMEM_OFF(st, task, of).priority = rs[pos].priority;	\
									} while (0)

#define ARRAY_SIZE(x)	(sizeof(x) / sizeof(x[0]))

/* #define DEBUG */
#ifdef DEBUG
#define PRINT_FLF()		do { 	\
							printf("<file:%s, line:%d function:%s> ",	\
									__FILE__, __LINE__, __FUNCTION__);	\
						} while (0)
#else
#define PRINT_FLF()		
#endif
#define PRINT_ERR(s)	do { 	\
							PRINT_FLF();	\
							printf("error: %s ...\n", s);	\
						} while (0)

#endif

#ifndef __REDEF_H_
#define __REDEF_H_

#include<stdint.h>

#ifndef NULL
#define NULL	0
#endif


#ifndef _ASMLANGUAGE


#else
typedef char   int8_t;
typedef short  int16_t;
typedef int    int32_t;
typedef long long    int64_t;

typedef unsigned char   uint8_t;
typedef unsigned short  uint16_t;
typedef unsigned int    uint32_t;
typedef unsigned long long    uint64_t;
#endif

typedef int vxlock_t;

static inline void vx_lock(vxlock_t *lock)
{(*lock) ++;}

static inline void vx_unlock(vxlock_t *lock)
{(*lock) --;}

static inline void vx_lock_init(vxlock_t *lock)
{(*lock) = 0;}


#define LOG_MSG0(Str                  ) logMsg(Str, 1, 2, 3, 4, 5, 6);
#define LOG_MSG1(Str,p1               ) logMsg(Str,p1, 2, 3, 4, 5, 6);
#define LOG_MSG2(Str,p1,p2            ) logMsg(Str,p1,p2, 3, 4, 5, 6);
#define LOG_MSG3(Str,p1,p2,p3         ) logMsg(Str,p1,p2,p3, 4, 5, 6);
#define LOG_MSG4(Str,p1,p2,p3,p4      ) logMsg(Str,p1,p2,p3,p4, 5, 6);
#define LOG_MSG5(Str,p1,p2,p3,p4,p5   ) logMsg(Str,p1,p2,p3,p4,p5, 6);
#define LOG_MSG6(Str,p1,p2,p3,p4,p5,p6) logMsg(Str,p1,p2,p3,p4,p5,p6);



#endif

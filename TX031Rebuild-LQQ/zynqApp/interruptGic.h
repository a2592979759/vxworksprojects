#ifndef __INCinterruptGich
#define __INCinterruptGich
#include "usrcommon.h"
#define INT_LVL_PL_0				(61)
#define INT_LVL_PL_1				(62)
#define INT_LVL_PL_2				(63)
#define INT_LVL_PL_3				(64)
#define INT_LVL_PL_4				(65)
#define INT_LVL_PL_5				(66)
#define INT_LVL_PL_6				(67)
#define INT_LVL_PL_7				(68)
#define INT_LVL_PL_8				(84)
#define INT_LVL_PL_9				(85)
#define INT_LVL_PL_10				(86)
#define INT_LVL_PL_11				(87)
#define INT_LVL_PL_12				(88)
#define INT_LVL_PL_13				(89)
#define INT_LVL_PL_14				(90)
#define INT_LVL_PL_15				(91)

#define INT_VEC_PL_0                IVEC_TO_INUM(INT_LVL_PL_0)
#define INT_VEC_PL_1                IVEC_TO_INUM(INT_LVL_PL_1)
#define INT_VEC_PL_2                IVEC_TO_INUM(INT_LVL_PL_2)
#define INT_VEC_PL_3                IVEC_TO_INUM(INT_LVL_PL_3)
#define INT_VEC_PL_4                IVEC_TO_INUM(INT_LVL_PL_4)
#define INT_VEC_PL_5                IVEC_TO_INUM(INT_LVL_PL_5)
#define INT_VEC_PL_6                IVEC_TO_INUM(INT_LVL_PL_6)
#define INT_VEC_PL_7                IVEC_TO_INUM(INT_LVL_PL_7)
#define INT_VEC_PL_8                IVEC_TO_INUM(INT_LVL_PL_8)
#define INT_VEC_PL_9                IVEC_TO_INUM(INT_LVL_PL_9)
#define INT_VEC_PL_10               IVEC_TO_INUM(INT_LVL_PL_10)
#define INT_VEC_PL_11               IVEC_TO_INUM(INT_LVL_PL_11)
#define INT_VEC_PL_12               IVEC_TO_INUM(INT_LVL_PL_12)
#define INT_VEC_PL_13               IVEC_TO_INUM(INT_LVL_PL_13)
#define INT_VEC_PL_14               IVEC_TO_INUM(INT_LVL_PL_14)
#define INT_VEC_PL_15               IVEC_TO_INUM(INT_LVL_PL_15)

void PLIsrInitOfNumber0();
#endif


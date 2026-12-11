#ifndef LAND_PN_CAL_H
#define LAND_PN_CAL_H

#define MASK_BITS_1         1
#define MASK_BITS_2         3
#define MASK_BITS_3         7
#define MASK_BITS_4         15
#define MASK_BITS_5         31
#define MASK_BITS_6         63
#define MASK_BITS_7         127
#define MASK_BITS_8         255
#define MASK_BITS_9         511
#define MASK_BITS_10        1023
#define MASK_BITS_11        2047
#define MASK_BITS_12        4095
#define MASK_BITS_13        0x1FFF
#define MASK_BITS_14        0x3FFF
#define MASK_BITS_15        0x7FFF
#define MASK_BITS_16        0xFFFF
#define MASK_BITS_18        0x3FFFF
#define MASK_BITS_19        0x7FFFF
#define MASK_BITS_20        0xFFFFF
#define MASK_BITS_21        0x1FFFFF
#define MASK_BITS_22        0x3FFFFF
#define MASK_BITS_23        0x7FFFFF
#define MASK_BITS_24        0xFFFFFF
#define MASK_BITS_25        0x1FFFFFF
#define MASK_BITS_26        0x3FFFFFF
#define MASK_BITS_27        0x7FFFFFF
#define MASK_BITS_28        0xFFFFFFF
#define MASK_BITS_30        0x3FFFFFFF
#define MASK_BITS_31        0x7FFFFFFF
#define MASK_BITS_32        0xFFFFFFFF

#define GOLD_LEN_LANDING    10//40  /* 320 bit 40*8 40字节， 10int */


//  0x0
//  0x55

//  0x33
// 0x66

// 0x0f
// 0x5a

// 0x3c
// 0x69
/*
计算同步/导频 码 walsh 码 int形式 值定义
*/
#define WALSH_1MS_500K          0x0
#define WALSH_1MS_2M            0x55555555
#define WALSH_2MS_500K          0x33333333
#define WALSH_2MS_2M            0x66666666

#define WALSH_3MS_500K          0x0F0F0F0F
#define WALSH_3MS_2M            0x5A5A5A5A
#define WALSH_4MS_500K          0x3C3C3C3C
#define WALSH_4MS_2M            0x69696969






#define ZJ_SYNC_BYTE_START      270//8620 bit

#define ZJ_SYNC_ALL_BYTE_START  423// 13532 bit 开始填充同步码，422.875  第一个半字节 Syn_seq[422] & 0xF0000000, 4bit,

#define ZJ_PILOT_BYTE_START     30 // 951bit 导频码，118.875字节，


#define ZJ_SYNC_BYTE_LEN        256 //字节
#define ZJ_PILOT_BYTE_LEN       48 //字节

#endif

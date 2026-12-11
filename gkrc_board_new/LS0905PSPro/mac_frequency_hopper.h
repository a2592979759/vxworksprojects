#ifndef FREQUENCY_HOPPER_H
#define FREQUENCY_HOPPER_H

#include <stdint.h>

#define BAK_INIT_DEFINE           0
#define TYPE_NOT_DEF			  1

#if TYPE_NOT_DEF
typedef unsigned char  	 		u8;
typedef unsigned short   		    u16;
typedef unsigned int 	 		    u32;
typedef unsigned long long 		uint64_t;
#endif

/*init define*/
#define HOP_SEQ_N	   59
#define HOP_SEQ_D	   3
#define HOP_SEQ_D_R	   9

#define NET_ID         0
#define TX_ID          255
#define RX_ID		   255
#define SEQ_LENGTH_PER_TOD  10
#define NUM_SEGMENTS   1

#define MAX_D_R 9
#define MAX_M 20
#define MAX_N 256


#if BAK_INIT_DEFINE
/*备份的初始化宏定义、切记不可修改,以免无法回退初始值*/
#define HOP_SEQ_N	   59
#define HOP_SEQ_D	   3
#define HOP_SEQ_D_R	   9

#define NET_ID         0
#define TX_ID          255
#define RX_ID		   255
#define SEQ_LENGTH_PER_TOD  10
#define NUM_SEGMENTS   1

#define MAX_D_R 9
#define MAX_M 20
#define MAX_N 256
#endif

/*跳频序列结果*/
typedef struct {
    u8* sequence;
    u32 total_length;
    u16 segment_length;
    u16 num_segments;
    u8 recent_freqs[MAX_D_R];
} FHSequence;


typedef struct {
    u8 poly_vector[MAX_M];
    char poly_str[100];
} PolyStruct;

typedef struct {
    u8 *sequence;
    u32 length;
} PNGenerator;

void get_finally_freq_hop();


#endif // FREQUENCY_HOPPER_H

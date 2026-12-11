#ifndef HOP_FREQ_SEQUENCE_H
#define HOP_FREQ_SEQUENCE_H

#define READ_HOP_FREQ_PARA_LEN 6
#define RET_OK      0
#define RET_FALSE  -1

/*
    N        总频点数
    D        最小频率间隔
    L_S1     一级同步头长度
    L_D      数据段长度（必须为偶数）
    N_half   半区大小（保留接口）
*/
#define PARAM_N         81
#define PARAM_D         16
#define PARAM_L_S1      4
#define PARAM_L_D       10
#define PARAM_N_HALF    PARAM_N/2

#define PARAM_NET_ID    0x1A2C
#define PARAM_NODE_ID   0x02
#define PARAM_TOD_SEC   1500000
#define PARAM_KEY_INT   39497

/* 蒙特卡洛参数 */
#define MC_N_SECONDS    10
#define MC_MS_STEP      1
#define SAMPLES_PER_SEC 1000
/*FIXME:add a file to modify g_sHop_sequence's parameter*/
typedef struct {
    int net_id;
    int node_id;
    int tod_sec;
    int key_int;
    int n;
    int d;
    int l_s1;
    int l_d;
    int n_half;
    int num_data_points;
} sHop_sequence_t;

/*FIXME:include hop_freq_sequence.h*/
extern sHop_sequence_t g_sHop_sequence;
extern unsigned int g_puw_check_generate_freq_data[PARAM_N];
extern unsigned int g_puw_generate_hop_data_init[PARAM_L_D];
extern unsigned int g_puw_generate_hop_data_new[PARAM_L_D] ;
extern int g_pw_generate_hop_sync_new[PARAM_L_S1];
extern unsigned int g_uw_seed_sync_head 				   ;

void generate_data_sequence_total();
void hop_freq_sequence_init();
#endif

/*
************************Copyright(c)2025 GKRC************************
************************All rights reserved. ************************
fileName:mac_frequency_hopper.c、mac_frequency_hopper.h
Author:zrs、lqq
version:V1.0.3
function:generate frequency hopping sequences. 
*/
/*
************************模块效率和执行流程************************
######模块优化:
init_code在128M的处理器下总耗时为53800个时钟周期，53800*7.8125ns = 0.42ms;
modify_code在128M的处理器下总耗时约28000个时钟周期，28000*7.8125ns = 0.218ms;

######模块使用：
1、DEBUG_SWITCH = 0 为板级验证开关,开启后ctrl + f 找到get_finally_freq_hop();在执行处进行调用，在执行文件处extern unsigned int bram_buffer_freqCode[300],即可调用跳频序列最终结果;
2、若有需要明确定义node_time_para,可以ctrl + f 找到node_time_para的参考定义,并定义实体sHop_freq_seq_para_t g_sHop_freq_seq_para;
3、若有需要ctrl + f 找到g_sHop_freq_seq_para并修改宏进行初始化赋值;
4、若有需要DEBUG_SWITCH = 1 仿真验证便于后续优化和扩展INIT_FREQ_CODE_SWITCH = 1为仿真初始代码，INIT_FREQ_CODE_SWITCH = 0 为暂定优化后的代码;

*/
/*
************************软件版本修改日志************************
1、2026-3-27 修改频点生成均匀性,不修改当前的板级逻辑


*/
#include "mac_frequency_hopper.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "main.h"
/*new define*/
/*仿真调试开关*/
#define DEBUG_SWITCH  			            0
#if DEBUG_SWITCH
/*初始版本代码与优化之后代码开关*/
#define INIT_FREQ_CODE_SWITCH               0
#define DEBUG_SLOT_NUMBER                   22
#define DEBUG_SLOT_SUPER_FRAME_NUMBER       3
#define DEBUG_WHILE_COUNT 2000

#endif

#if INIT_FREQ_CODE_SWITCH
void debug_printf_arr_uint( int enable, char *Promt, unsigned int *buf, int len, int jinzhi);
void debug_printf_arr_uchar( int enable, char *Promt, uint8_t *buf, int len);
void print_fh_histogram(const FHSequence* seq);
void calculate_fh_autocorrelation(const FHSequence* seq, int max_lag);
void init_distance_matrix(u8 N);
void free_distance_matrix();


void free_fh_sequence(FHSequence* seq);
PolyStruct get_primitive_polynomial(u8 m);
void generate_seed_and_state(u8 net_id, u8 tx_id, u8 rx_id, uint64_t tod_info,
                                   u8 m, u32* seed, u8* init_state);
PNGenerator create_pn_generator(u8 m, u8* poly_vector, u8* init_state,
                                      u32 total_bits_needed);
void generate_uniform_intervals(PNGenerator pn_gen, u8 N, u8 m,
                                      u16 required_length, u8* uniform_intervals);
void generate_frequency_sequence(u8* uniform_intervals, u8 N,
                                       u16 seq_length, u8* pn_values);
void wide_interval_with_uniformity(u8* pn_values, u8 N, u8 D, u8 D_R,
                                        u8* recent_freqs_in, u16 seq_length,
                                        u8* freq_sequence, u8* recent_freqs_out);
void generate_segment(u8 N, u8 D, u8 D_R, u8 net_id, u8 tx_id, u8 rx_id,
		uint64_t tod, u16 length, u8* recent_freqs_in,
                            u8* output, u8* recent_freqs_out);
#else

static void debug_printf_arr_uint( int enable, char *Promt, unsigned int *buf, int len, int jinzhi);
static void debug_printf_arr_uchar( int enable, char *Promt, uint8_t *buf, int len);
static void print_fh_histogram(const FHSequence* seq);
static void calculate_fh_autocorrelation(const FHSequence* seq, int max_lag);
static void init_distance_matrix(u8 N);
static void free_distance_matrix();

static FHSequence* generate_frequency_hopping_sequence(sHop_freq_seq_para_t *sHop_freq_seq_para);
static void free_fh_sequence(FHSequence* seq);
static PolyStruct get_primitive_polynomial(u8 m);
static void generate_frequency_sequence(sHop_freq_seq_para_t *sHop_freq_seq_para,u8* uniform_intervals,u8* pn_values);
static void generate_seed_and_state(sHop_freq_seq_para_t *sHop_freq_seq_para, uint64_t tod_info, u8 m, u32* seed, u8* init_state);
static PNGenerator create_pn_generator(u8 m, u8* poly_vector, u8* init_state,u32 total_bits_needed);
static void generate_uniform_intervals(sHop_freq_seq_para_t *sHop_freq_seq_para,PNGenerator pn_gen,u8 m,u8* uniform_intervals);
static void wide_interval_with_uniformity(sHop_freq_seq_para_t *sHop_freq_seq_para,u8* pn_values,u8* recent_freqs_in, u8* recent_freqs_out, u8* freq_sequence);
static void generate_segment(sHop_freq_seq_para_t *sHop_freq_seq_para,uint64_t tod,u8* recent_freqs_in,u8* recent_freqs_out,u8* output);

#endif

#if DEBUG_SWITCH
unsigned int g_uwDebug_while_count = 0;
#endif

#if INIT_FREQ_CODE_SWITCH
typedef struct {
	unsigned int slot_number;
	unsigned int superframe_number;
}node_time_para;
node_time_para g_sNode_time_para;
// 全局变量 - 避免栈溢出
static u16 (*distance_matrix)[MAX_N] = NULL;  // 距离矩阵

// 主生成函数
FHSequence* generate_frequency_hopping_sequence(
    u8 N, u8 D, u8 D_R, u8 net_id, u8 tx_id, u8 rx_id,
    u16 seq_length_per_tod, u16 num_segments)
{
	uint64_t base_tod;

    if (N < 1 || N > MAX_N) {
        return NULL;
    }

    if (D_R > MAX_D_R) {
        return NULL;
    }

    if (seq_length_per_tod == 0 || num_segments == 0) {
        return NULL;
    }

    if (distance_matrix == NULL) {
        init_distance_matrix(N);
        if (distance_matrix == NULL) {
            return NULL;
        }
    }

    FHSequence* result = (FHSequence*)malloc(sizeof(FHSequence));
    if (!result) {
        return NULL;
    }

    memset(result, 0, sizeof(FHSequence));
    result->segment_length = seq_length_per_tod;
    result->num_segments = num_segments;
    result->total_length = seq_length_per_tod * num_segments;

    result->sequence = (u8*)malloc(result->total_length * sizeof(u8));
    if (!result->sequence) {
        free(result);
        return NULL;
    }
#if 0
    if(my_node_para.my_node_state == DT_state)
    {
    	base_tod = g_sNode_time_para.slot_number + g_sNode_time_para.superframe_number * 200;
    }
    else
    {
    	base_tod = 0;
    }
#else
	base_tod = g_sNode_time_para.slot_number + g_sNode_time_para.superframe_number * 200;
#endif
    u8 recent_freqs[MAX_D_R] = {0};
    u16 i;
    for (i = 0; i < num_segments; i++)
    {
    	uint64_t tod = base_tod + i;
        u8* segment = result->sequence + i * seq_length_per_tod;
        u8 recent_freqs_out[MAX_D_R];

        generate_segment(N, D, D_R, net_id, tx_id, rx_id, tod,
                        seq_length_per_tod, recent_freqs,
                        segment, recent_freqs_out);


        memcpy(recent_freqs, recent_freqs_out, MAX_D_R * sizeof(u8));

        if (i == num_segments - 1) {
            memcpy(result->recent_freqs, recent_freqs_out, MAX_D_R * sizeof(u8));
        }
    }
//	debug_printf_arr_uchar(1,"recent_freqs_out",result->recent_freqs,MAX_D_R,10);

    return result;
}

// 释放跳频序列结果
void free_fh_sequence(FHSequence* seq) {
    if (seq) {
        if (seq->sequence) {
            free(seq->sequence);
        }
        free(seq);
    }
}

// 生成单段跳频序列
void generate_segment(u8 N, u8 D, u8 D_R, u8 net_id, u8 tx_id, u8 rx_id,
		uint64_t tod, u16 length, u8* recent_freqs_in,
                            u8* output, u8* recent_freqs_out) {
    u8 m = 9;

    PolyStruct poly_struct = get_primitive_polynomial(m);

    u32 seed = 0;
    u8 init_state[MAX_M] = {0};
    generate_seed_and_state(net_id, tx_id, rx_id, tod, m, &seed, init_state);

    u32 total_bits_needed = length * m;
    PNGenerator pn_gen = create_pn_generator(m, poly_struct.poly_vector,
                                            init_state, total_bits_needed);

    u8* uniform_intervals = (u8*)malloc(length * sizeof(u8));
    if (!uniform_intervals) {
        free(pn_gen.sequence);
        return;
    }
    generate_uniform_intervals(pn_gen, N, m, length, uniform_intervals);

    u8* pn_values = (u8*)malloc(length * sizeof(u8));
    if (!pn_values) {
        free(uniform_intervals);
        free(pn_gen.sequence);
        return;
    }
    generate_frequency_sequence(uniform_intervals, N, length, pn_values);
//	debug_printf_arr_uchar(1,"pucUniform_intervals",uniform_intervals,10,10);
//	debug_printf_arr_uchar(1,"pucPn_values",pn_values,10,10);

    wide_interval_with_uniformity(pn_values, N, D, D_R, recent_freqs_in,
                                 length, output, recent_freqs_out);

    free(uniform_intervals);
    free(pn_values);
    free(pn_gen.sequence);
}

// 获取本原多项式
PolyStruct get_primitive_polynomial(u8 m) {
    PolyStruct poly_struct;

    if (m == 9) {
        u8 poly_vector[] = {9, 5, 0};
        strncpy(poly_struct.poly_str, "x^9 + x^5 + 1", sizeof(poly_struct.poly_str));
        memcpy(poly_struct.poly_vector, poly_vector, sizeof(poly_vector));
    }
    else if (m == 10) {
        u8 poly_vector[] = {10, 7, 0};
        strncpy(poly_struct.poly_str, "x^10 + x^7 + 1", sizeof(poly_struct.poly_str));
        memcpy(poly_struct.poly_vector, poly_vector, sizeof(poly_vector));
    }
    else if (m == 11) {
        u8 poly_vector[] = {11, 9, 0};
        strncpy(poly_struct.poly_str, "x^11 + x^9 + 1", sizeof(poly_struct.poly_str));
        memcpy(poly_struct.poly_vector, poly_vector, sizeof(poly_vector));
    }
    else {
        u8 poly_vector[] = {9, 5, 0};
        strncpy(poly_struct.poly_str, "x^9 + x^5 + 1", sizeof(poly_struct.poly_str));
        memcpy(poly_struct.poly_vector, poly_vector, sizeof(poly_vector));
    }

    return poly_struct;
}

// 生成种子和初始状态
void generate_seed_and_state(u8 net_id, u8 tx_id, u8 rx_id, uint64_t tod_info,
                                   u8 m, u32* seed, u8* init_state) {
    u32 tod_low16 = (u32)(tod_info & 0xFFFF);
    u32 tod_mid16 = (u32)((tod_info >> 16) & 0xFFFF);
    u32 tod_high = (u32)((tod_info >> 32) & 0xFFFFFFFF);

    u8 net_low8 = net_id & 0xFF;
    u8 tx_low8 = tx_id & 0xFF;
    u8 rx_low8 = rx_id & 0xFF;

    uint64_t hash1 = 0;
    hash1 += (uint64_t)tod_low16 * 1103515245ULL;
    hash1 ^= (uint64_t)tod_low16 * 1103515245ULL >> 32;
    hash1 += (uint64_t)tod_mid16 * 1664525ULL;
    hash1 ^= (uint64_t)tod_mid16 * 1664525ULL >> 16;
    hash1 += (uint64_t)tod_high * 214013ULL;
    hash1 ^= (uint64_t)tod_high * 214013ULL >> 8;

    hash1 += (uint64_t)net_low8 * 1103515245ULL;
    hash1 ^= (uint64_t)net_low8 * 1103515245ULL >> 16;
    hash1 += (uint64_t)tx_low8 * 1664525ULL;
    hash1 ^= (uint64_t)tx_low8 * 1664525ULL >> 16;
    hash1 += (uint64_t)rx_low8 * 214013ULL;
    hash1 ^= (uint64_t)rx_low8 * 214013ULL >> 16;

    u32 max_seed = (u32)((1 << m) - 1);
    *seed = (u32)(hash1 % max_seed) + 1;

    u32 temp = *seed - 1;
    int i;
    for (i = 0; i < m; i++) {
        init_state[m - 1 - i] = (temp & (1 << i)) ? 1 : 0;
    }

    u8 all_zero = 1;
    for (i = 0; i < m; i++) {
        if (init_state[i] != 0) {
            all_zero = 0;
            break;
        }
    }
    if (all_zero) {
        init_state[m-1] = 1;
    }
}

// 创建PN序列生成器
PNGenerator create_pn_generator(u8 m, u8* poly_vector, u8* init_state,
                                     u32 total_bits_needed) {
    PNGenerator pn_gen;
    pn_gen.length = total_bits_needed;
    pn_gen.sequence = (u8*)malloc(total_bits_needed * sizeof(u8));
    if (!pn_gen.sequence) {
        pn_gen.length = 0;
        return pn_gen;
    }

    u8* state = (u8*)malloc(m * sizeof(u8));
    if (!state) {
        free(pn_gen.sequence);
        pn_gen.length = 0;
        return pn_gen;
    }
    memcpy(state, init_state, m);

    u8 feedback_tap = 0;
    u32 i;
    int j;
    for (i = 0; i < m; i++) {
        if (poly_vector[i] != 0 && poly_vector[i] != m) {
            feedback_tap = poly_vector[i];
            break;
        }
    }

    for (i = 0; i < total_bits_needed; i++) {
        pn_gen.sequence[i] = state[m - 1];

        u8 feedback = state[m - 1];
        if (feedback_tap > 0 && feedback_tap < m) {
            feedback ^= state[m - 1 - feedback_tap];
        }

        for (j = m - 1; j > 0; j--) {
            state[j] = state[j - 1];
        }
        state[0] = feedback;
    }

    free(state);
    return pn_gen;
}

// 生成均匀间隔值序列
void generate_uniform_intervals(PNGenerator pn_gen, u8 N, u8 m,
                                     u16 required_length, u8* uniform_intervals) {
    u32 total_bits = pn_gen.length;
    u32 bits_per_interval = m;
    u16 i;
    u32 j;
    for (i = 0; i < required_length; i++) {
        u32 interval_value = 0;
        u32 start_bit = i * bits_per_interval;

        if (start_bit + bits_per_interval > total_bits) {
            uniform_intervals[i] = 0;
            continue;
        }

        for (j = 0; j < bits_per_interval; j++) {
            interval_value = (interval_value << 1) | pn_gen.sequence[start_bit + j];
        }

        uniform_intervals[i] = (interval_value % N) + 1;
    }
}

// 使用间隔值生成初始候选频点序列
void generate_frequency_sequence(u8* uniform_intervals, u8 N,
                                      u16 seq_length, u8* pn_values) {
    pn_values[0] = (uniform_intervals[0] % N) + 1;
    u16 i;
    for (i = 1; i < seq_length; i++) {
        u32 sum = pn_values[i - 1] + uniform_intervals[i];
        pn_values[i] = ((sum - 1) % N) + 1;
    }
}

// 宽间隔化处理
void wide_interval_with_uniformity(u8* pn_values, u8 N, u8 D, u8 D_R,
                                        u8* recent_freqs_in, u16 seq_length,
                                        u8* freq_sequence, u8* recent_freqs_out) {
    u8 recent_freqs[MAX_D_R] = {0};
    memcpy(recent_freqs, recent_freqs_in, D_R);

    u16* freq_usage_count = (u16*)calloc(N, sizeof(u16));
    u8* all_used_freqs = (u8*)calloc(N, sizeof(u8));

    if (!freq_usage_count || !all_used_freqs) {
        return;
    }
    u16 i;
    u8 j;
    u8 k;
    for (i = 0; i < seq_length; i++) {
        u8 base_candidate = pn_values[i];
        u8 best_candidate = base_candidate;

        u8 min_distances[MAX_N] = {0};
        for (j = 0; j < N; j++) {
            u8 candidate = j + 1;
            min_distances[j] = 255;

            for (k = 0; k < D_R; k++) {
                if (recent_freqs[k] == 0) continue;

                u8 dist = distance_matrix[candidate - 1][recent_freqs[k] - 1];
                if (dist < min_distances[j]) {
                    min_distances[j] = dist;
                }
            }

            if (min_distances[j] == 255) {
                min_distances[j] = 0;
            }
        }

        u8 valid_candidates[MAX_N] = {0};
        u8 valid_count = 0;

        for (j = 0; j < N; j++) {
            if (min_distances[j] >= D) {
                valid_candidates[valid_count++] = j + 1;
            }
        }

        if (valid_count == 0) {
            u8 max_min_dist = 0;
            for (j = 0; j < N; j++) {
                if (min_distances[j] > max_min_dist) {
                    max_min_dist = min_distances[j];
                    valid_count = 0;
                }
                if (min_distances[j] == max_min_dist) {
                    valid_candidates[valid_count++] = j + 1;
                }
            }
        }

        u8 unused_candidates[MAX_N] = {0};
        u8 unused_count = 0;

        for (j = 0; j < valid_count; j++) {
            u8 cand = valid_candidates[j];
            if (!all_used_freqs[cand - 1]) {
                unused_candidates[unused_count++] = cand;
            }
        }

        if (unused_count > 0) {
            u16 min_usage = 0xFFFF;
            u8 candidate_chosen = 0;

            for (j = 0; j < unused_count; j++) {
                u8 cand = unused_candidates[j];
                if (freq_usage_count[cand - 1] < min_usage) {
                    min_usage = freq_usage_count[cand - 1];
                    candidate_chosen = cand;
                }
                else if (freq_usage_count[cand - 1] == min_usage) {
                    u8 dist1 = abs((int)candidate_chosen - (int)base_candidate);
                    u8 dist2 = abs((int)cand - (int)base_candidate);
                    if (dist2 < dist1) {
                        candidate_chosen = cand;
                    }
                }
            }
            best_candidate = candidate_chosen;
        } else {
            u16 min_usage = 0xFFFF;
            u8 candidate_chosen = 0;

            for (j = 0; j < valid_count; j++) {
                u8 cand = valid_candidates[j];
                if (freq_usage_count[cand - 1] < min_usage) {
                    min_usage = freq_usage_count[cand - 1];
                    candidate_chosen = cand;
                }
                else if (freq_usage_count[cand - 1] == min_usage) {
                    u8 dist1 = abs((int)candidate_chosen - (int)base_candidate);
                    u8 dist2 = abs((int)cand - (int)base_candidate);
                    if (dist2 < dist1) {
                        candidate_chosen = cand;
                    }
                }
            }
            best_candidate = candidate_chosen;
        }

        freq_sequence[i] = best_candidate;

        for (k = 0; k < D_R - 1; k++) {
            recent_freqs[k] = recent_freqs[k + 1];
        }
        recent_freqs[D_R - 1] = best_candidate;

        freq_usage_count[best_candidate - 1]++;
        all_used_freqs[best_candidate - 1] = 1;

        u8 all_used = 1;
        for (k = 0; k < N; k++) {
            if (!all_used_freqs[k]) {
                all_used = 0;
                break;
            }
        }

        if (all_used) {
            memset(all_used_freqs, 0, N * sizeof(u8));
        }
    }
//	debug_printf_arr_uchar(1,"recent_freqs",recent_freqs,D_R,10);

    memcpy(recent_freqs_out, recent_freqs, D_R);

    free(freq_usage_count);
    free(all_used_freqs);
}

// 初始化距离矩阵
void init_distance_matrix(u8 N) {
    distance_matrix = (u16(*)[MAX_N])malloc(MAX_N * MAX_N * sizeof(u16));
    if (!distance_matrix) {
        return;
    }
    u8 i,j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            int diff = (int)(i + 1) - (int)(j + 1);
            distance_matrix[i][j] = (u16)abs(diff);
        }
    }
}

// 释放距离矩阵内存
void free_distance_matrix() {
    if (distance_matrix) {
        free(distance_matrix);
        distance_matrix = NULL;
    }
}

// 打印频点分布直方图
void print_fh_histogram(const FHSequence* seq)
{
    if (!seq || !seq->sequence || seq->total_length == 0) {
        printf("无效的序列\n");
        return;
    }

    u8 N = 0;
    for (u32 i = 0; i < seq->total_length; i++) {
        if (seq->sequence[i] > N) {
            N = seq->sequence[i];
        }
    }

    if (N == 0) {
        printf("没有有效的频点数据\n");
        return;
    }

    u32* counts = (u32*)calloc(N, sizeof(u32));
    if (!counts) {
        return;
    }

    for (u32 i = 0; i < seq->total_length; i++) {
        if (seq->sequence[i] > 0 && seq->sequence[i] <= N) {
            counts[seq->sequence[i] - 1]++;
        }
    }

    double expected = (double)seq->total_length / N;

    printf("频点分布直方图 (总长度: %u)\n", seq->total_length);
    printf("频点  出现次数  频率(%%)  偏差(%%)  分布图\n");
    for (u8 i = 0; i < N; i++) {
        double percentage = (counts[i] / (double)seq->total_length) * 100;
        double deviation = (counts[i] - expected) / expected * 100;

        printf("%3d   %6u   %6.2f%%   %6.1f%%   ",
               i + 1, counts[i], percentage, deviation);

        int bar_length = (int)(percentage * 50 / (100.0 / N));
        if (bar_length < 1) bar_length = 1;
        for (int j = 0; j < bar_length; j++) {
            printf("|");
        }
        printf("\n");
    }

    double chi_square = 0;
    for (u8 i = 0; i < N; i++) {
        chi_square += pow(counts[i] - expected, 2) / expected;
    }
    printf("\n均匀性检验 (卡方): %.2f (越小越均匀)\n", chi_square);

    free(counts);
}

// 计算序列自相关性
void calculate_fh_autocorrelation(const FHSequence* seq, int max_lag)
{
    if (!seq || !seq->sequence || seq->total_length == 0) {
        printf("无效的序列\n");
        return;
    }

    if (max_lag < 0 || max_lag > seq->total_length / 2) {
        printf("无效的最大延迟\n");
        return;
    }

    double mean = 0;
    for (u32 i = 0; i < seq->total_length; i++) {
        mean += seq->sequence[i];
    }
    mean /= seq->total_length;

    double variance = 0;
    for (u32 i = 0; i < seq->total_length; i++) {
        variance += pow(seq->sequence[i] - mean, 2);
    }
    variance /= seq->total_length;

    if (variance < 1e-9) {
        printf("序列方差为零，无法计算自相关\n");
        return;
    }

	printf("序列自相关性分析 (总长度: %u)\n", seq->total_length);
    printf("延迟  自相关系数\n");
    for (int lag = 0; lag <= max_lag; lag++) {
        double autocorr = 0;

        u32 valid_length = seq->total_length - lag;
        for (u32 i = 0; i < valid_length; i++) {
            autocorr += (seq->sequence[i] - mean) * (seq->sequence[i + lag] - mean);
        }

        autocorr /= valid_length * variance;

        printf("%2d     %7.4f", lag, autocorr);

        int stars = (int)(fabs(autocorr) * 20);
        printf("   ");
        for (int i = 0; i < stars; i++) {
            printf("*");
        }
        printf("\n");
    }
}


//打印数组32位，                                   使能位，              字符串，                       数组内容，需要打印的32bit的数的数量,打印方式10进制、16进制
void debug_printf_arr_uint( int enable, char *Promt, unsigned int *buf, int len, int jinzhi)
{
	int i;
    if (enable)
    {
    	printf("%s, len:%d\n", Promt, len);
    	if(jinzhi == 10)
    	{
    		for (i = 0; i <  len; i++)
			{
				printf("%d ", *(buf + i));

			}
    	}
    	else if(jinzhi == 16)
    	{
    		for (i = 0; i <  len; i++)
			{
				printf("%#08x ", *(buf + i));

			}
    	}
		printf("\r\n\r\n");
	}
}

//打印数组8位，                                   使能位，              字符串，                       数组内容，需要打印的字节数
void debug_printf_arr_uchar( int enable, char *Promt, uint8_t *buf, int len)
{
	int i;
    if (enable)
    {
		printf("%s, len:%d\n", Promt, len);
		for (i = 0; i <  len; i++)
		{
			printf("%hhu ", *(buf + i));
            if(i%20 == 19)printf("\r\n");
		}
		printf("\n");
	}
}

unsigned int bram_buffer_freqCode[300] = {0};
void get_finally_freq_hop()
{
	printf("init_test_hop\n");

	//  5. 跳频点序列（bram_buffer[4]到bram_buffer[303]）
    u8 N = HOP_SEQ_N;
    u8 D = HOP_SEQ_D;
    u8 D_R = HOP_SEQ_D_R;
    u8 net_id = NET_ID, tx_id = TX_ID, rx_id = RX_ID;
    u16 seq_length_per_tod = SEQ_LENGTH_PER_TOD;
    u16 num_segments = NUM_SEGMENTS;
	FHSequence* seq;
	g_sNode_time_para.slot_number = DEBUG_SLOT_NUMBER;
	g_sNode_time_para.superframe_number = DEBUG_SLOT_SUPER_FRAME_NUMBER;
	while(1)
	{
		g_uwDebug_while_count++;
#if 1
		g_sNode_time_para.slot_number++;
		if(g_sNode_time_para.slot_number % 200 == 0)
		{
			g_sNode_time_para.slot_number = 0;
			g_sNode_time_para.superframe_number++;
			if(g_sNode_time_para.superframe_number == 5)
            {
                g_sNode_time_para.superframe_number = 0;
            }
		}
#endif
	    seq = generate_frequency_hopping_sequence(
        		N, D, D_R, net_id, tx_id, rx_id,
        		seq_length_per_tod, num_segments
    			);
//   	print_fh_histogram(seq);
	    if (seq) {
	        // 填充前100个频点
	        for (int i = 0; i < 300 && i < seq->total_length; i++) {
	            bram_buffer_freqCode[i] = seq->sequence[i];
	        }
//	        printf("%d\r\n",seq->total_length);
	        free_fh_sequence(seq);
	    }
		debug_printf_arr_uint(1,"freqCode",bram_buffer_freqCode,10,10);
		if(g_uwDebug_while_count == DEBUG_WHILE_COUNT)break;
	}

}

#else

sHop_freq_seq_para_t g_sHop_freq_seq_para = {
	HOP_SEQ_N,
	HOP_SEQ_D,
	HOP_SEQ_D_R,
	NET_ID,
	TX_ID,
	RX_ID,
	SEQ_LENGTH_PER_TOD,
	NUM_SEGMENTS
};
unsigned int g_uw_init_calculate_flag = 1;
unsigned int g_uw_init_calculate_count = 0;
#if DEBUG_SWITCH
typedef struct
{
	unsigned int slot_number;
	unsigned int superframe_number;
}node_time_para;
node_time_para g_sNode_time_para;
#else

#if 0
typedef struct
{
	unsigned int slot_number;
	unsigned int superframe_number;
}node_time_para;
node_time_para g_sNode_time_para;
typedef struct
{
	unsigned int slot_number;
	unsigned int superframe_number;
}node_time_para;
node_time_para g_sNode_time_para;
extern node_time_para g_sNode_time_para;
#else
/*在执行文件处定义 node_time_para g_sNode_time_para,但要注意均要由node_time_para的结构声明*/
extern node_time_para new_time;

#endif

#endif


/*距离矩阵*/
static u16 distance_matrix[MAX_N][MAX_N];
unsigned int g_uw_set_tod_slotNumber = 0;
unsigned int g_uw_set_tod_superFrameNumber = 0;
extern SendMsg_t g_SendMsg;
/*主生成函数*/
static FHSequence* generate_frequency_hopping_sequence(sHop_freq_seq_para_t *sHop_freq_seq_para)
{
	uint64_t base_tod;
	static u32 uwDistance_matrix_init_flag = 1;

    if (sHop_freq_seq_para->N < 1 || sHop_freq_seq_para->N > 255)
	{
        return NULL;
    }

    if (sHop_freq_seq_para->D_R > MAX_D_R)
	{
        return NULL;
    }

    if (sHop_freq_seq_para->seq_length_per_tod == 0 || sHop_freq_seq_para->num_segments == 0)
	{
        return NULL;
    }

    if (uwDistance_matrix_init_flag == 1)
	{
		uwDistance_matrix_init_flag = 0;
        init_distance_matrix(sHop_freq_seq_para->N);
    }

	static FHSequence result;
	static u8 pucFHSeq_seq[SEQ_LENGTH_PER_TOD * NUM_SEGMENTS];

    result.segment_length = sHop_freq_seq_para->seq_length_per_tod;
    result.num_segments = sHop_freq_seq_para->num_segments;
    result.total_length = sHop_freq_seq_para->seq_length_per_tod * sHop_freq_seq_para->num_segments;
    result.sequence = pucFHSeq_seq;

    /*XXX:2026-3-13 21:13:15记得找到该变量*/
//	base_tod = g_sNode_time_para.slot_number + g_sNode_time_para.superframe_number * 200;
#if 1
    if(g_SendMsg.chanpara.speed == 0)
    {
		g_uw_init_calculate_flag = 0;
        base_tod = g_uw_set_tod_slotNumber + g_uw_set_tod_superFrameNumber * 200;
    }
    else
    {
        base_tod = new_time.slot_number + new_time.superframe_number * 200 + beidou_rtc *1000;
    }
#else
    base_tod = new_time.slot_number + new_time.superframe_number * 200;
#endif
   
    u8 recent_freqs[MAX_D_R] = {0};
	u8 recent_freqs_out[MAX_D_R] = {0};
	uint64_t tod;
	u8* segment;

    u16 i;
    for (i = 0; i < sHop_freq_seq_para->num_segments; i++)
    {
    	tod = base_tod + i;
        segment = result.sequence + i * sHop_freq_seq_para->seq_length_per_tod;

        generate_segment(sHop_freq_seq_para,tod,recent_freqs,recent_freqs_out,segment);

        if (i == sHop_freq_seq_para->num_segments - 1)
		{
            memcpy(result.recent_freqs, recent_freqs_out, MAX_D_R);
        }
    }
#if DEBUG_SWITCH
//	debug_printf_arr_uchar(1,"recent_freqs_out",result.recent_freqs,MAX_D_R,10);
#endif
    return (&result);
}

/*释放跳频序列结果*/
static void free_fh_sequence(FHSequence* seq)
{
	/*无需free*/
}

#define GENERATE_SEGMENT_M    9
/*生成单段跳频序列*/
static void generate_segment(sHop_freq_seq_para_t *sHop_freq_seq_para,uint64_t tod,u8* recent_freqs_in,u8* recent_freqs_out,u8* output)
{
    u8 m = GENERATE_SEGMENT_M;

    PolyStruct poly_struct = get_primitive_polynomial(m);

    u32 seed = 0;
    u8 init_state[MAX_M];
    generate_seed_and_state(sHop_freq_seq_para, tod, m, &seed, init_state);

    u32 total_bits_needed = sHop_freq_seq_para->seq_length_per_tod * m;
    PNGenerator pn_gen = create_pn_generator(m, poly_struct.poly_vector,
                                            init_state, total_bits_needed);

    static u8 pucUniform_intervals[SEQ_LENGTH_PER_TOD];

    generate_uniform_intervals(sHop_freq_seq_para,pn_gen, m, pucUniform_intervals);

    static u8 pucPn_values[SEQ_LENGTH_PER_TOD];

    generate_frequency_sequence(sHop_freq_seq_para,pucUniform_intervals, pucPn_values);
#if DEBUG_SWITCH
//	debug_printf_arr_uchar(1,"pucUniform_intervals",pucUniform_intervals,SEQ_LENGTH_PER_TOD,10);
//	debug_printf_arr_uchar(1,"pucPn_values",pucPn_values,SEQ_LENGTH_PER_TOD,10);
#endif
    wide_interval_with_uniformity(sHop_freq_seq_para,pucPn_values, recent_freqs_in, recent_freqs_out, output);
}

/*获取本原多项式*/
static PolyStruct get_primitive_polynomial(u8 m)
{
    PolyStruct poly_struct;

    if (m == 9)
	{
		poly_struct.poly_vector[0] = 9;
		poly_struct.poly_vector[1] = 5;
		poly_struct.poly_vector[2] = 0;
    }
    else if (m == 10)
	{
		poly_struct.poly_vector[0] = 10;
		poly_struct.poly_vector[1] = 7;
		poly_struct.poly_vector[2] = 0;
    }
    else if (m == 11)
	{
		poly_struct.poly_vector[0] = 11;
		poly_struct.poly_vector[1] = 9;
		poly_struct.poly_vector[2] = 0;
    }
    else
	{
		poly_struct.poly_vector[0] = 9;
		poly_struct.poly_vector[1] = 5;
		poly_struct.poly_vector[2] = 0;
    }

    return poly_struct;

}


/*生成种子和初始状态*/
static void generate_seed_and_state(sHop_freq_seq_para_t *sHop_freq_seq_para, uint64_t tod_info, u8 m, u32* seed, u8* init_state)
{
    /*处理前提取各部分，避免多次移位*/
    uint64_t hash1 = 0;

    uint64_t temp = (uint64_t)(tod_info & 0xFFFF) * 1103515245ULL;
    hash1 += temp;
    hash1 ^= temp >> 32;


    temp = (uint64_t)((tod_info >> 16) & 0xFFFF) * 1664525ULL;
    hash1 += temp;
    hash1 ^= temp >> 16;


    temp = (uint64_t)((tod_info >> 32) & 0xFFFFFFFF) * 214013ULL;
    hash1 += temp;
    hash1 ^= temp >> 8;


    temp = (uint64_t)(sHop_freq_seq_para->net_id & 0xFF) * 1103515245ULL;
    hash1 += temp;
    hash1 ^= temp >> 16;


    temp = (uint64_t)(sHop_freq_seq_para->tx_id & 0xFF) * 1664525ULL;
    hash1 += temp;
    hash1 ^= temp >> 16;


    temp = (uint64_t)(sHop_freq_seq_para->rx_id & 0xFF) * 214013ULL;
    hash1 += temp;
    hash1 ^= temp >> 16;

    u32 max_seed = (1U << m) - 1;
    *seed = (u32)(hash1 % max_seed) + 1;

    u32 temp_seed_minus_one = *seed - 1;
    u8 all_zero = (temp_seed_minus_one == 0);
	int i;

    for (i = 0; i < m; ++i)
	{
        init_state[i] = (temp_seed_minus_one >> (m - 1 - i)) & 1;
    }

    if (all_zero)
	{
        init_state[m - 1] = 1;
    }
}

/*PN序列生成器*/
static PNGenerator create_pn_generator(u8 m, u8* poly_vector, u8* init_state,u32 total_bits_needed)
{
    static u8 pucPN_gen_seq[SEQ_LENGTH_PER_TOD * GENERATE_SEGMENT_M];
    u8 pucState[GENERATE_SEGMENT_M];
    PNGenerator pn_gen;
    pn_gen.length = total_bits_needed;
    pn_gen.sequence = pucPN_gen_seq;

    memcpy(pucState, init_state, m);

    /*查找反馈抽头 - 只找第一个有效的*/
    u8 feedback_tap = 0;
    u8 feedback_tap_idx = 0;
    u8 use_feedback = 0;
	u32 i,j;
    for (i = 0; i < m; i++)
	{
        u8 poly_val = poly_vector[i];
        if (poly_val != 0 && poly_val != m)
		{
            feedback_tap = poly_val;
            if (feedback_tap > 0 && feedback_tap < m)
			{
                feedback_tap_idx = m - 1 - feedback_tap;
                use_feedback = 1;
            }
            break;
        }
    }

    u8* seq_ptr = pn_gen.sequence;

    switch (m)
	{
        case 9:
		{
            u8* state = pucState;
            for (i = 0; i < total_bits_needed; i++)
			{
                u8 output = state[8];
                seq_ptr[i] = output;

                u8 feedback = output;
                if (use_feedback)
				{
                    feedback ^= state[feedback_tap_idx];
                }

                state[8] = state[7];
                state[7] = state[6];
                state[6] = state[5];
                state[5] = state[4];
                state[4] = state[3];
                state[3] = state[2];
                state[2] = state[1];
                state[1] = state[0];
                state[0] = feedback;
            }
            break;
        }

        case 10:
		{
            u8* state = pucState;
            for (i = 0; i < total_bits_needed; i++)
			{
                u8 output = state[9];
                seq_ptr[i] = output;

                u8 feedback = output;
                if (use_feedback)
				{
                    feedback ^= state[feedback_tap_idx];
                }

                state[9] = state[8];
                state[8] = state[7];
                state[7] = state[6];
                state[6] = state[5];
                state[5] = state[4];
                state[4] = state[3];
                state[3] = state[2];
                state[2] = state[1];
                state[1] = state[0];
                state[0] = feedback;
            }
            break;
        }
        case 11:
		{
            u8* state = pucState;
            for (i = 0; i < total_bits_needed; i++)
			{
                u8 output = state[10];
                seq_ptr[i] = output;

                u8 feedback = output;
                if (use_feedback)
				{
                    feedback ^= state[feedback_tap_idx];
                }

                state[10] = state[9];
                state[9] = state[8];
                state[8] = state[7];
                state[7] = state[6];
                state[6] = state[5];
                state[5] = state[4];
                state[4] = state[3];
                state[3] = state[2];
                state[2] = state[1];
                state[1] = state[0];
                state[0] = feedback;
            }
            break;
        }

        default:
            for (i = 0; i < total_bits_needed; i++)
			{
                pn_gen.sequence[i] = pucState[m - 1];

                u8 feedback = pucState[m - 1];
                if (feedback_tap > 0 && feedback_tap < m)
				{
                    feedback ^= pucState[m - 1 - feedback_tap];
                }

                for (j = m - 1; j > 0; j--)
				{
                    pucState[j] = pucState[j - 1];
                }
                pucState[0] = feedback;
            }
    }

    return pn_gen;
}

/*生成均匀间隔值序列*/
static void generate_uniform_intervals(sHop_freq_seq_para_t *sHop_freq_seq_para,PNGenerator pn_gen,u8 m,u8* uniform_intervals)
{
    /*预计算常用值*/
    u32 total_bits = pn_gen.length;
    u32 bits_per_interval = m;
    u32 max_valid_start = total_bits - bits_per_interval;
    u8* seq = pn_gen.sequence;
    u16 i;
	u32 j;

    for (i = 0; i < sHop_freq_seq_para->seq_length_per_tod; i++)
    {
        u32 start_bit = i * bits_per_interval;

        /*边界检查*/
        if (start_bit > max_valid_start)
        {
            uniform_intervals[i] = 0;
            continue;
        }

        u32 interval_value;

        if (m == 9)
		{
            u32 idx = start_bit;
            interval_value = ((u32)seq[idx] << 8) |
                            ((u32)seq[idx+1] << 7) |
                            ((u32)seq[idx+2] << 6) |
                            ((u32)seq[idx+3] << 5) |
                            ((u32)seq[idx+4] << 4) |
                            ((u32)seq[idx+5] << 3) |
                            ((u32)seq[idx+6] << 2) |
                            ((u32)seq[idx+7] << 1) |
                            seq[idx+8];
        }
        else if (m == 10)
		{
            u32 idx = start_bit;
            interval_value = ((u32)seq[idx] << 9) |
                            ((u32)seq[idx+1] << 8) |
                            ((u32)seq[idx+2] << 7) |
                            ((u32)seq[idx+3] << 6) |
                            ((u32)seq[idx+4] << 5) |
                            ((u32)seq[idx+5] << 4) |
                            ((u32)seq[idx+6] << 3) |
                            ((u32)seq[idx+7] << 2) |
                            ((u32)seq[idx+8] << 1) |
                            seq[idx+9];
        }
        else if (m == 11)
		{
            u32 idx = start_bit;
            interval_value = ((u32)seq[idx] << 10) |
                            ((u32)seq[idx+1] << 9) |
                            ((u32)seq[idx+2] << 8) |
                            ((u32)seq[idx+3] << 7) |
                            ((u32)seq[idx+4] << 6) |
                            ((u32)seq[idx+5] << 5) |
                            ((u32)seq[idx+6] << 4) |
                            ((u32)seq[idx+7] << 3) |
                            ((u32)seq[idx+8] << 2) |
                            ((u32)seq[idx+9] << 1) |
                            seq[idx+10];
        }
        else
		{
            interval_value = 0;
            u32 end_bit = start_bit + bits_per_interval;
            for (j = start_bit; j < end_bit; j++)
			{
                interval_value = (interval_value << 1) | seq[j];
            }
        }

        uniform_intervals[i] = (u8)((interval_value % sHop_freq_seq_para->N) + 1);
    }
}

/*生成初始候选频点序列*/
static void generate_frequency_sequence(sHop_freq_seq_para_t *sHop_freq_seq_para,u8* uniform_intervals,u8* pn_values)
{
    if (sHop_freq_seq_para->seq_length_per_tod == 0) return;

    /*预计算N的值*/
    u8 current = (uniform_intervals[0] % sHop_freq_seq_para->N) + 1;
    pn_values[0] = current;

    u8 N_val = sHop_freq_seq_para->N;
	u16 i;

    for (i = 1; i < sHop_freq_seq_para->seq_length_per_tod; i++)
    {
        u16 sum = current + uniform_intervals[i];

        /*条件判断替代模运算*/
        if (sum > N_val)
		{
            current = (u8)(sum - N_val);
        }
		else
		{
            current = (u8)sum;
        }

        pn_values[i] = current;
    }
}
#if 1
/*宽间隔化处理*/
/*******for_improve_4********/
static void wide_interval_with_uniformity(sHop_freq_seq_para_t *sHop_freq_seq_para,u8* pn_values,u8* recent_freqs_in, u8* recent_freqs_out, u8* freq_sequence)
{

    u8 recent_freqs[MAX_D_R] = {0};
    u8 valid_recent_freqs[MAX_D_R];
    u8 valid_recent_count = 0;
	u16 i;
	u8 j,k;
#if 1
    u16 freq_usage_count[HOP_SEQ_N] = {0};
    u8 freq_used_flag[HOP_SEQ_N] = {0};
#else
    static u16 freq_usage_count[HOP_SEQ_N] = {0};
    static u8 freq_used_flag[HOP_SEQ_N] = {0};
#endif

    u8 used_freq_count = 0;


    for (i = 0; i < sHop_freq_seq_para->seq_length_per_tod; i++)
	{
        u8 base_freq = pn_values[i];
        u8 best_freq = base_freq;

        u8 min_distances[MAX_N];
        u8 max_min_dist = 0;

        for (j = 0; j < sHop_freq_seq_para->N; j++)
		{
            u8 freq = j + 1;
            u8 min_dist = 255;

            /*计算到所有最近频率的最小距离*/
            for (k = 0; k < valid_recent_count; k++)
			{
                u8 dist = distance_matrix[freq - 1][valid_recent_freqs[k] - 1];
                if (dist < min_dist)
				{
                    min_dist = dist;
                    if (min_dist == 0) break;
                }
            }

            min_distances[j] = min_dist;
            if (min_dist > max_min_dist)
			{
                max_min_dist = min_dist;
            }
        }

        u8 best_choice = 0;
        u16 min_usage = 0xFFFF;
        u8 found_valid = 0;
        u8 target_dist = sHop_freq_seq_para->D;

        for (j = 0; j < sHop_freq_seq_para->N; j++)
		{
            if (min_distances[j] >= target_dist)
			{
                u8 freq = j + 1;
                u16 usage = freq_usage_count[freq - 1];
                u8 is_unused = !freq_used_flag[freq - 1];

                if (!found_valid)
				{
                    best_choice = freq;
                    min_usage = usage;
                    found_valid = 1;
                }
				else if (is_unused && !freq_used_flag[best_choice - 1])
				{
                    /*两个都是未使用频率，选择使用次数更少的*/
                    if (usage < min_usage ||
                       (usage == min_usage && abs((int)freq - (int)base_freq) < abs((int)best_choice - (int)base_freq)))
                    {
                        best_choice = freq;
                        min_usage = usage;
                    }
                }
				else if (is_unused)
				{
                    /*当前频率未使用而之前的最优已使用，选择未使用的*/
                    best_choice = freq;
                    min_usage = usage;
                }
				else if (!freq_used_flag[best_choice - 1])
				{
                    /*之前的最优未使用而当前已使用，保持之前的最优*/
                }
				else if (usage < min_usage ||
                          (usage == min_usage && abs((int)freq - (int)base_freq) < abs((int)best_choice - (int)base_freq)))
                {
                    /*两个都已使用，选择使用次数更少的*/
                    best_choice = freq;
                    min_usage = usage;
                }
            }
        }

        if (!found_valid)
		{
            target_dist = max_min_dist;
            for (j = 0; j < sHop_freq_seq_para->N; j++)
			{
                if (min_distances[j] == target_dist)
				{
                    u8 freq = j + 1;
                    u16 usage = freq_usage_count[freq - 1];

                    if (best_choice == 0)
					{
                        best_choice = freq;
                        min_usage = usage;
                    }
					else if (usage < min_usage ||
                              (usage == min_usage && abs((int)freq - (int)base_freq) < abs((int)best_choice - (int)base_freq)))
                    {
                        best_choice = freq;
                        min_usage = usage;
                    }
                }
            }
        }

        best_freq = best_choice;
        freq_sequence[i] = best_freq;

        if (sHop_freq_seq_para->D_R > 1)
		{
            memmove(recent_freqs, recent_freqs + 1, sHop_freq_seq_para->D_R - 1);
        }
        recent_freqs[sHop_freq_seq_para->D_R - 1] = best_freq;

        /*更新有效最近频率列表*/
        if (valid_recent_count < sHop_freq_seq_para->D_R)
		{
            valid_recent_freqs[valid_recent_count++] = best_freq;
        }
		else
		{
            /*移除最旧的频率*/
            u8 removed_freq = recent_freqs[0];
            if (removed_freq != 0)
			{
                memmove(valid_recent_freqs, valid_recent_freqs + 1, valid_recent_count - 1);
                valid_recent_freqs[valid_recent_count - 1] = best_freq;
            }
        }

        freq_usage_count[best_freq - 1]++;

        /*更新使用标记*/
        if (!freq_used_flag[best_freq - 1])
		{
            freq_used_flag[best_freq - 1] = 1;
            used_freq_count++;

            if (used_freq_count == sHop_freq_seq_para->N)
			{
                memset(freq_used_flag, 0, sHop_freq_seq_para->N);
                used_freq_count = 0;
            }
        }
    }

    memcpy(recent_freqs_out, recent_freqs, sHop_freq_seq_para->D_R);
}
#else
typedef  short i16;
static void wide_interval_with_uniformity(sHop_freq_seq_para_t *sHop_freq_seq_para,u8* pn_values, u8* recent_freqs_in,u8* recent_freqs_out, u8* freq_sequence)
{
	i16 diff;
	u32 i;
	u8 j;
	u8 k;
    u8 N = sHop_freq_seq_para->N;
    u8 D = sHop_freq_seq_para->D;
    u8 D_R = sHop_freq_seq_para->D_R;
    u32 seq_length = sHop_freq_seq_para->seq_length_per_tod;

    // 初始化距离矩阵（如果未初始化）
    static u8 distance_initialized = 0;
    if (!distance_initialized)
	{
        for (i = 0; i < N; i++)
		{
            for (j = 0; j < N; j++)
			{
                diff = (i16)(i + 1) - (i16)(j + 1);
                distance_matrix[i][j] = (u16)abs(diff);
            }
        }
        distance_initialized = 1;
    }

    // 复制最近频率
    u8 recent_freqs[MAX_D_R];
    memcpy(recent_freqs, recent_freqs_in, D_R);

    // 频点使用统计
    static u16 freq_usage_count[MAX_N] = {0};
    static u8 all_used_freqs[MAX_N] = {0};

    for (i = 0; i < seq_length; i++)
	{
        u8 base_candidate = pn_values[i];
        u8 best_candidate = base_candidate;

        // 计算每个候选频点的最小距离
        u8 min_distances[MAX_N] = {0};
        u8 valid_candidates[MAX_N] = {0};
        u8 valid_count = 0;

        for (j = 0; j < N; j++)
		{
            u8 candidate = j + 1;
            min_distances[j] = 255;  // 初始化为最大值

            // 检查与最近频率的距离
            for (k = 0; k < D_R; k++)
			{
                if (recent_freqs[k] == 0) continue;

                u8 dist = distance_matrix[candidate - 1][recent_freqs[k] - 1];
                if (dist < min_distances[j])
				{
                    min_distances[j] = dist;
                }
            }

            if (min_distances[j] == 255)
			{
                min_distances[j] = 0;  // 如果没有最近频率，距离为0
            }

            // 满足最小间隔要求的候选
            if (min_distances[j] >= D)
			{
                valid_candidates[valid_count++] = candidate;
            }
        }


        if (valid_count > 0)
		{
            // 首先优先选择未使用过的频点
            u8 unused_candidates[MAX_N];
            u8 unused_count = 0;

            for (j = 0; j < valid_count; j++)
			{
                u8 cand = valid_candidates[j];
                if (!all_used_freqs[cand - 1])
				{
                    unused_candidates[unused_count++] = cand;
                }
            }

            if (unused_count > 0)
			{
                // 从未使用过的频点中选择
                u16 min_usage = 0xFFFF;
                u8 chosen_candidate = unused_candidates[0];

                for (j = 0; j < unused_count; j++)
				{
                    u8 cand = unused_candidates[j];
                    if (freq_usage_count[cand - 1] < min_usage)
					{
                        min_usage = freq_usage_count[cand - 1];
                        chosen_candidate = cand;
                    }
                }

                // 如果多个频点使用次数相同，选择距离base_candidate最近的
                u8 min_distance = 255;
                for (j = 0; j < unused_count; j++)
				{
                    u8 cand = unused_candidates[j];
                    if (freq_usage_count[cand - 1] == min_usage)
					{
                        u8 dist = distance_matrix[cand - 1][base_candidate - 1];
                        if (dist < min_distance)
						{
                            min_distance = dist;
                            chosen_candidate = cand;
                        }
                    }
                }

                best_candidate = chosen_candidate;
            }
			else
			{
                // 所有候选都已使用过，选择使用次数最少的
                u16 min_usage = 0xFFFF;
                u8 chosen_candidate = valid_candidates[0];

                for (j = 0; j < valid_count; j++)
				{
                    u8 cand = valid_candidates[j];
                    if (freq_usage_count[cand - 1] < min_usage)
					{
                        min_usage = freq_usage_count[cand - 1];
                        chosen_candidate = cand;
                    }
                }

                // 如果多个频点使用次数相同，选择距离base_candidate最近的
                u8 min_distance = 255;
                for (j = 0; j < valid_count; j++)
				{
                    u8 cand = valid_candidates[j];
                    if (freq_usage_count[cand - 1] == min_usage)
					{
                        u8 dist = distance_matrix[cand - 1][base_candidate - 1];
                        if (dist < min_distance)
						{
                            min_distance = dist;
                            chosen_candidate = cand;
                        }
                    }
                }

                best_candidate = chosen_candidate;
            }
        }
		else
		{
            // 没有满足条件的候选，选择距离最大的
            u8 max_min_dist = 0;
            for (j = 0; j < N; j++)
			{
                if (min_distances[j] > max_min_dist)
				{
                    max_min_dist = min_distances[j];
                    best_candidate = j + 1;
                }
            }
        }

        // 更新结果
        freq_sequence[i] = best_candidate;

        // 更新最近频率列表（先进先出）
        for (k = 0; k < D_R - 1; k++)
		{
            recent_freqs[k] = recent_freqs[k + 1];
        }
        recent_freqs[D_R - 1] = best_candidate;

        // 更新使用统计
        freq_usage_count[best_candidate - 1]++;

        if (!all_used_freqs[best_candidate - 1])
		{
            all_used_freqs[best_candidate - 1] = 1;

            // 检查是否所有频点都已使用过
            static u8 used_count = 0;
            used_count++;

            if (used_count == N)
			{
                memset(all_used_freqs, 0, sizeof(all_used_freqs));
                used_count = 0;
            }
        }
    }

    // 输出更新后的最近频率
    memcpy(recent_freqs_out, recent_freqs, D_R);
}
#endif
/*初始化距离矩阵*/
static void init_distance_matrix(u8 N)
{
    u8 i,j;
    for (i = 0; i < N; i++)
	{
        for (j = 0; j < N; j++)
		{
            int diff = (int)(i + 1) - (int)(j + 1);
            distance_matrix[i][j] = (u16)abs(diff);
        }
    }
}


/*释放距离矩阵内存*/
static void free_distance_matrix()
{
	/*无需free*/
}

/*打印频点分布直方图*/
static void print_fh_histogram(const FHSequence* seq)
{
	u32 i;
	int j;

    if (!seq || !seq->sequence || seq->total_length == 0)
	{
        printf("无效的序列\n");
        return;
    }

    u8 N = 0;
    for (i = 0; i < seq->total_length; i++)
	{
        if (seq->sequence[i] > N)
		{
            N = seq->sequence[i];
        }
    }

    if (N == 0)
	{
        printf("没有有效的频点数据\n");
        return;
    }

    u32* counts = (u32*)calloc(N, sizeof(u32));
    if (!counts) {
        return;
    }

    for (i = 0; i < seq->total_length; i++)
	{
        if (seq->sequence[i] > 0 && seq->sequence[i] <= N)
		{
            counts[seq->sequence[i] - 1]++;
        }
    }

    double expected = (double)seq->total_length / N;

//    printf("频点分布直方图 (总长度: %u)\n", seq->total_length);
//    printf("频点  出现次数  频率(%%)  偏差(%%)  分布图\n");
    for (i = 0; i < N; i++)
	{
        double percentage = (counts[i] / (double)seq->total_length) * 100;
        double deviation = (counts[i] - expected) / expected * 100;

        printf("%3d   %6u   %6.2f%%   %6.1f%%   ",
               i + 1, counts[i], percentage, deviation);

        int bar_length = (int)(percentage * 50 / (100.0 / N));
        if (bar_length < 1) bar_length = 1;
        for (j = 0; j < bar_length; j++)
		{
            printf("|");
        }
        printf("\n");
    }

    double chi_square = 0;
    for (i = 0; i < N; i++)
	{
        chi_square += pow(counts[i] - expected, 2) / expected;
    }
//    printf("\n均匀性检验 (卡方): %.2f (越小越均匀)\n", chi_square);

    free(counts);
}

/*计算序列自相关性*/
static void calculate_fh_autocorrelation(const FHSequence* seq, int max_lag)
{
	u32 i;
	int lag;
    if (!seq || !seq->sequence || seq->total_length == 0)
	{
//        printf("无效的序列\n");
        return;
    }

    if (max_lag < 0 || max_lag > seq->total_length / 2)
	{
//        printf("无效的最大延迟\n");
        return;
    }

    double mean = 0;
    for (i = 0; i < seq->total_length; i++)
	{
        mean += seq->sequence[i];
    }
    mean /= seq->total_length;

    double variance = 0;
    for (i = 0; i < seq->total_length; i++)
	{
        variance += pow(seq->sequence[i] - mean, 2);
    }
    variance /= seq->total_length;

    if (variance < 1e-9)
	{
//        printf("序列方差为零，无法计算自相关\n");
        return;
    }

//	printf("序列自相关性分析 (总长度: %u)\n", seq->total_length);
//    printf("延迟  自相关系数\n");
    for (lag = 0; lag <= max_lag; lag++)
	{
        double autocorr = 0;

        u32 valid_length = seq->total_length - lag;
        for (i = 0; i < valid_length; i++)
		{
            autocorr += (seq->sequence[i] - mean) * (seq->sequence[i + lag] - mean);
        }

        autocorr /= valid_length * variance;

//        printf("%2d     %7.4f", lag, autocorr);

        int stars = (int)(fabs(autocorr) * 20);
//        printf("   ");
        for (i = 0; i < stars; i++)
		{
//            printf("*");
        }
//        printf("\n");
    }
}
//打印数组8位，使能位，字符串，数组内容，需要打印的字节数
static void debug_printf_arr_uchar( int enable, char *Promt, uint8_t *buf, int len)
{
	int i;
    if (enable)
    {
//		printf("%s, len:%d\n", Promt, len);
		for (i = 0; i <  len; i++)
		{
//			printf("%hhu ", *(buf + i));
            if(i%20 == 19)printf("\r\n");
		}
//		printf("\n");
	}
}

//打印数组32位，使能位，字符串，数组内容，需要打印的32bit的数的数量,打印方式10进制、16进制
static void debug_printf_arr_uint( int enable, char *Promt, unsigned int *buf, int len, int jinzhi)
{
	int i;
    if (enable)
    {
//    	printf("%s, len:%d\n", Promt, len);
    	if(jinzhi == 10)
    	{
    		for (i = 0; i <  len; i++)
			{
//				printf("%d ", *(buf + i));

			}
    	}
    	else if(jinzhi == 16)
    	{
    		for (i = 0; i <  len; i++)
			{
//				printf("%#08x ", *(buf + i));

			}
    	}
//		printf("\r\n\r\n");
	}
}


unsigned int g_puwBram_buffer_freqCode[300] = {0};
unsigned int g_puwBram_buffer_freqCode_init[300] = {0};
unsigned int g_puwBram_buffer_freqCode_count[HOP_SEQ_N] = {0};
extern unsigned int g_uw_dynamic_freq_switch;
void get_finally_freq_hop()
{
	int i;
#if DEBUG_SWITCH
	printf("user_freq_hop\n");

	g_sNode_time_para.slot_number = DEBUG_SLOT_NUMBER;
	g_sNode_time_para.superframe_number = DEBUG_SLOT_SUPER_FRAME_NUMBER;
	while(1)
	{
		g_uwDebug_while_count++;
#if 1
		g_sNode_time_para.slot_number++;
		if(g_sNode_time_para.slot_number % 200 == 0)
		{
			g_sNode_time_para.slot_number = 0;
			g_sNode_time_para.superframe_number++;
			if(g_sNode_time_para.superframe_number == 5)
            {
                g_sNode_time_para.superframe_number = 0;
            }
		}
#endif
		FHSequence*seq = generate_frequency_hopping_sequence(&g_sHop_freq_seq_para);

	    if (seq)
		{
	        for (i = 0;i < seq->total_length; i++)
			{
	        	g_puwBram_buffer_freqCode[i] = seq->sequence[i];
	        }
	    }
//		print_fh_histogram(seq);
		debug_printf_arr_uint(1,"freqCode",bram_buffer_freqCode,10,10);
		if(g_uwDebug_while_count == DEBUG_WHILE_COUNT)break;
	}

#else
		if(g_uw_dynamic_freq_switch == 11)
		{
			g_sHop_freq_seq_para.N = 41;
			g_sHop_freq_seq_para.D = 3;
			g_sHop_freq_seq_para.D_R = 9;
			g_sHop_freq_seq_para.net_id = 0;
			g_sHop_freq_seq_para.tx_id = 100;
			g_sHop_freq_seq_para.rx_id = 101;
			g_sHop_freq_seq_para.seq_length_per_tod = 10;
			g_sHop_freq_seq_para.num_segments		= 1;
		}
		else if(g_uw_dynamic_freq_switch == 13)
		{
			if(g_uw_init_calculate_flag == 1)
			{
				g_sHop_freq_seq_para.N = 41;
				g_sHop_freq_seq_para.D = 9;
				g_sHop_freq_seq_para.D_R = 3;
				g_sHop_freq_seq_para.net_id = 0;
				g_sHop_freq_seq_para.tx_id = 100;
				g_sHop_freq_seq_para.rx_id = 101;
				g_sHop_freq_seq_para.seq_length_per_tod = 10;
				g_sHop_freq_seq_para.num_segments		= 1;	
			}
			else
			{
				g_sHop_freq_seq_para.N = 41;
				g_sHop_freq_seq_para.D = 3;
				g_sHop_freq_seq_para.D_R = 9;
				g_sHop_freq_seq_para.net_id = 0;
				g_sHop_freq_seq_para.tx_id = 100;
				g_sHop_freq_seq_para.rx_id = 101;
				g_sHop_freq_seq_para.seq_length_per_tod = 10;
				g_sHop_freq_seq_para.num_segments		= 1;
			}
		}
		else
		{
			g_sHop_freq_seq_para.N = 81;
			g_sHop_freq_seq_para.D = 3;
			g_sHop_freq_seq_para.D_R = 9;
			g_sHop_freq_seq_para.net_id = 0;
			g_sHop_freq_seq_para.tx_id = 255;
			g_sHop_freq_seq_para.rx_id = 255;
			g_sHop_freq_seq_para.seq_length_per_tod = 10;
			g_sHop_freq_seq_para.num_segments		= 1;
		}
		FHSequence*seq = generate_frequency_hopping_sequence(&g_sHop_freq_seq_para);
		if (seq)
		{
			for (i = 0;i < seq->total_length; i++)
			{
				g_puwBram_buffer_freqCode[i] = seq->sequence[i];
				if(g_uw_dynamic_freq_switch == 11)
				{
					g_puwBram_buffer_freqCode[i] = (g_puwBram_buffer_freqCode[i]*2) % 81;
				}
				else if(g_uw_dynamic_freq_switch == 13)
				{
					g_puwBram_buffer_freqCode[i] = (g_puwBram_buffer_freqCode[i]*2) % 81;
				}
				else
				{
					g_puwBram_buffer_freqCode[i] = (g_puwBram_buffer_freqCode[i]) % 81;
				}

				g_puwBram_buffer_freqCode_count[g_puwBram_buffer_freqCode[i]]++;
			}
		}
#endif
}

#endif

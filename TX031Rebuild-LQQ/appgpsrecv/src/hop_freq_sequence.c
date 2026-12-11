/*
************************Copyright(c)2026 GKRC************************
************************All rights reserved. ************************
fileName:hop_freq_sequence.c、hop_freq_sequence.h
Author:lqq
version:V1.0.2
function:generate frequency hopping sequences. 
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "hop_freq_sequence.h"
#define HOP_SIMULATE
#undef  HOP_SIMULATE
#define MAX_PATTERNS 20000
#ifdef  HOP_SIMULATE
#else
#include "main.h"
extern node_time_para new_time;
#endif
#ifdef HOP_SIMULATE
void write_sync_patterns(const char *filename, int patterns[][4], int count)
{
    FILE *fp;
    int i, j;

    fp = fopen(filename, "w");
    if (fp == NULL)
    {
        return;
    }

    for (i = 0; i < count; i++)
    {
        for (j = 0; j < 4; j++)
        {
            fprintf(fp, "%02d", patterns[i][j]);
            if (j < 3)
            {
                fprintf(fp, " ");
            }
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}

void write_data_seqs(const char *filename,int* data, int rows, int cols)
{
    FILE *fp;
    int i, j;

    fp = fopen(filename, "w");
    if (fp == NULL)
    {
        return;
    }

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            fprintf(fp, "%02u", data[i * cols + j]);
            if (j < cols - 1)
            {
                fprintf(fp, " ");
            }
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}

void write_statistics(const char *filename, int *freq_s1, int *freq_d, int total_hops)
{
    FILE *fp;
    int i, j;
    int min_cnt, min_idx, max_cnt, max_idx;

    fp = fopen(filename, "w");
    if (fp == NULL)
    {
        return;
    }

    min_cnt = freq_d[0];
    max_cnt = freq_d[0];
    min_idx = 0;
    max_idx = 0;

    for (i = 1; i < PARAM_N; i++)
    {
        if (freq_d[i] < min_cnt)
        {
            min_cnt = freq_d[i];
            min_idx = i;
        }
        if (freq_d[i] > max_cnt)
        {
            max_cnt = freq_d[i];
            max_idx = i;
        }
    }

    fprintf(fp, "频点使用: 最低=%d (频点%d), 最高=%d (频点%d)\n",
            min_cnt, min_idx + 1, max_cnt, max_idx + 1);

    for (i = 0; i < PARAM_N; i += 10)
    {
        for (j = i; j < i + 10 && j < PARAM_N; j++)
        {
            fprintf(fp, "%04d", freq_s1[j]);
            if (j < i + 9 && j < PARAM_N - 1)
            {
                fprintf(fp, " ");
            }
        }
        fprintf(fp, "\n");
    }

    for (i = 0; i < PARAM_N; i += 10)
    {
        for (j = i; j < i + 10 && j < PARAM_N; j++)
        {
            fprintf(fp, "%04d", freq_d[j]);
            if (j < i + 9 && j < PARAM_N - 1)
            {
                fprintf(fp, " ");
            }
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}
#endif


/*
    N        总频点数
    D        24最小频率间隔
    L_S1     一级同步头长度
    L_D      数据段长度（必须为偶数）
    N_half   半区大小（保留接口）
*/
sHop_sequence_t g_sHop_sequence = {
    .net_id = PARAM_NET_ID,
    .node_id = PARAM_NODE_ID,
    .tod_sec = PARAM_TOD_SEC,
    .key_int = PARAM_KEY_INT,
    .n = PARAM_N,
    .d = PARAM_D,
    .l_s1 = PARAM_L_S1,
    .l_d = PARAM_L_D,
    .n_half = PARAM_N_HALF,
    .num_data_points = MC_N_SECONDS * (SAMPLES_PER_SEC / MC_MS_STEP)
};


void divide_zones(int n, int l, int *starts, int *ends)
{
    int base, rem, cur, z, sz;

    base = n / l;
    rem = n % l;
    cur = 1;

    for (z = 0; z < l; z++)
    {
        if (z < l - rem)
        {
            sz = base;
        }
        else
        {
            sz = base + 1;
        }
        starts[z] = cur;
        ends[z] = cur + sz - 1;
        cur += sz;
    }

}

int generate_sequence(unsigned int seed, int seq_len, int n, int n_half, int d, int *seq_out)
{
    int l, half, i, z, len;
    unsigned long long state;
    int starts[PARAM_L_D];
    int ends[PARAM_L_D];
    int anchors[PARAM_L_D];
    int base_order[PARAM_L_D];
    int order[PARAM_L_D];
    unsigned long long r, offset, start_idx;

    (void)n_half;
    (void)d;

    l = seq_len;
    if ((l & 1) != 0)
    {
        return RET_FALSE;
    }
    half = l / 2;

    /* 1. 划分子区 */
    divide_zones(n, l, starts, ends);

    /* 2. 初始化 xorshift32 状态 */
    state = seed & 0xFFFFFFFFu;
    if (state == 0)
    {
        state = 1;
    }
    state ^= (state << 13);
    state ^= (state >> 17);
    state ^= (state << 5);

    /* ---- 4. 每个子区内随机选一个锚点 ---- */
    for (z = 0; z < l; z++)
    {
        len = ends[z] - starts[z] + 1;
        state  = (state & 0xFFFFFFFFu);
        state ^= (state << 13);
        state ^= (state >> 17);
        state ^= (state << 5);
        r      = (state >> 16);
        offset = r % len;
        anchors[z] = starts[z] + (int)offset;
    }

    /* ---- 5. 随机起点索引（0 ~ L-1） ---- */
    state  = (state & 0xFFFFFFFFu);
    state ^= (state << 13);
    state ^= (state >> 17);
    state ^= (state << 5);
    r      = (state >> 16);
    start_idx = r % l;

    /* ---- 6.构建基础交替顺序 ---- */
    for (i = 0; i < half; i++)
    {
        base_order[2 * i] = i + 1;
        base_order[2 * i + 1] = half + i + 1;
    }

    /* ---- 7.循环移位 ---- */
    for (i = 0; i < seq_len; i++)
    {
        order[i] = base_order[(start_idx + i) % seq_len] - 1;
    }

    /* ---- 8.输出对应锚点 ---- */
    for (i = 0; i < l; i++)
    {
        seq_out[i] = anchors[order[i]];
    }

    return RET_OK;
}

static int check_min_distance(int *arr, int len, int d)
{
    int i;
    for (i = 0; i < len - 1; i++)
    {
        if (abs(arr[i] - arr[i + 1]) < d)
        {
            return 0;
        }
    }
    return 1;
}

/*粗略检查data端频点均匀性*/
unsigned int g_puw_check_generate_freq_data[PARAM_N] = {0};
/*最终产生的跳频data段*/
unsigned int g_puw_generate_hop_data_new[PARAM_L_D]  = {0};
/*最终产生的一级sync_head*/
int g_pw_generate_hop_sync_new[PARAM_L_S1] = {0};
unsigned int g_puw_generate_hop_data_init[PARAM_L_D]  = {0};
unsigned int g_uw_seed_sync_head 					 =  0 ;

void generate_sync_head_sequence(int *sync_squence,unsigned int sync_seed)
{
    int i,a,k;
    int patterns[MAX_PATTERNS][4];
    int pattern_count = 0;
    int pattern_idx;
#ifdef HOP_SIMULATE
    printf("生成一级同步头等间隔图案库...\n");
#endif
    pattern_count = 0;

    for (a = 1; a <= PARAM_N; a++)
    {
        for (k = 1; k <= PARAM_N; k++)
        {
            int f4 = a + 3 * k;
            if (f4 > PARAM_N)
            {
                break;
            }

            int freqs[4] = {a, a + k, a + 2 * k, f4};
            int low_freqs[2], high_freqs[2];
            int low_count = 0, high_count = 0;
            int li, ui;

            for (i = 0; i < 4; i++)
            {
                if (freqs[i] <= PARAM_N_HALF)
                {
                    low_freqs[low_count++] = freqs[i];
                }
                else
                {
                    high_freqs[high_count++] = freqs[i];
                }
            }

            if (low_count != 2 || high_count != 2)
            {
                continue;
            }

            /* 方向1：下-上-下-上 */
            for (li = 0; li < 2; li++)
            {
                int l1 = low_freqs[li];
                int l2 = low_freqs[1 - li];
                for (ui = 0; ui < 2; ui++)
                {
                    int u1 = high_freqs[ui];
                    int u2 = high_freqs[1 - ui];
                    int seq[4] = {l1, u1, l2, u2};
                    if (check_min_distance(seq, 4, PARAM_D))
                    {
                        if (pattern_count < MAX_PATTERNS)
                        {
                            patterns[pattern_count][0] = seq[0];
                            patterns[pattern_count][1] = seq[1];
                            patterns[pattern_count][2] = seq[2];
                            patterns[pattern_count][3] = seq[3];
                            pattern_count++;
                        }
                    }
                }
            }

            /* 方向2：上-下-上-下 */
            for (ui = 0; ui < 2; ui++)
            {
                int u1 = high_freqs[ui];
                int u2 = high_freqs[1 - ui];
                for (li = 0; li < 2; li++)
                {
                    int l1 = low_freqs[li];
                    int l2 = low_freqs[1 - li];
                    int seq[4] = {u1, l1, u2, l2};
                    if (check_min_distance(seq, 4, PARAM_D))
                    {
                        if (pattern_count < MAX_PATTERNS)
                        {
                            patterns[pattern_count][0] = seq[0];
                            patterns[pattern_count][1] = seq[1];
                            patterns[pattern_count][2] = seq[2];
                            patterns[pattern_count][3] = seq[3];
                            pattern_count++;
                        }
                    }
                }
            }
        }
    }
#ifdef HOP_SIMULATE
    if (pattern_count == 0)
    {
        fprintf(stderr, "错误：未找到满足条件的一级同步头图案\n");
    }
    printf("共有 %d 种等间隔图案\n", pattern_count);
#endif
    pattern_idx = sync_seed % pattern_count;
    for (i = 0; i < 4; i++)
    {
        sync_squence[i] = patterns[pattern_idx][i];
    }
#ifdef HOP_SIMULATE
    printf("所选一级同步头: [%d %d %d %d]\n", sync_squence[0], sync_squence[1], sync_squence[2], sync_squence[3]);
    write_sync_patterns("test_file_comparison_matlab/sync_patterns.txt", patterns, pattern_count);
#endif
}
void generate_data_sequence_total()
{
#ifdef HOP_SIMULATE
    int data_rows, data_cols;
    int data_seqs[MC_N_SECONDS * (SAMPLES_PER_SEC / MC_MS_STEP)][PARAM_L_D];
    int idx, sec, ms;
    int freq_s1[PARAM_N + 1] = {0};
    int freq_d[PARAM_N + 1]  = {0};
    int total_hops;
#endif
    int i,j;
    unsigned int sD, tod_ms;
    int ret;
    int tmp_seq[PARAM_L_D];
#ifdef HOP_SIMULATE
    /* 1.生成一级同步头*/
    int sync_seq[PARAM_L_S1];
    unsigned int seed_sync_head;
    seed_sync_head = (g_sHop_sequence.net_id * 1103 + 12345) & 0xFFFFu;
    generate_sync_head_sequence(sync_seq,seed_sync_head);
#else

#endif
#ifdef HOP_SIMULATE
    /* 2. 蒙特卡洛生成数据段 */
    data_rows = g_sHop_sequence.num_data_points;
    data_cols = g_sHop_sequence.l_d;

    printf("蒙特卡洛仿真：%d 个时隙\n", data_rows);

    idx = 0;
    for (sec = 0; sec < MC_N_SECONDS; sec++)
    {
        int current_tod_sec = PARAM_TOD_SEC + sec;
        for (ms = 0; ms < SAMPLES_PER_SEC; ms += MC_MS_STEP)
        {
            tod_ms = (unsigned int)(current_tod_sec * SAMPLES_PER_SEC + ms);
            sD = (unsigned int)((idx + 1) * 1103           +
                                g_sHop_sequence.node_id * 2017 +
                                g_sHop_sequence.net_id * 3037  +
                                tod_ms * 4073                  +
                                g_sHop_sequence.key_int)       & 0xFFFFu;
            ret = generate_sequence(sD, g_sHop_sequence.l_d, g_sHop_sequence.n,
                                    g_sHop_sequence.n_half, g_sHop_sequence.d, tmp_seq);
            if (ret != RET_OK)
            {
                fprintf(stderr, "generate_sequence error\n");
            }
            for (i = 0; i < g_sHop_sequence.l_d; i++)
            {
                data_seqs[idx][i] = tmp_seq[i];
            }
            idx++;
        }
    }
#else
	/*FIXME:modify by different mode：g_sHop_sequence*/
	tod_ms = new_time.slot_number + new_time.superframe_number * 200 + beidou_rtc *1000;
	sD = (unsigned int)(
							g_sHop_sequence.node_id * 2017 +
							g_sHop_sequence.net_id  * 3037 +
							tod_ms * 4073                  +
							g_sHop_sequence.key_int  )     & 0xFFFFu;
	
	ret = generate_sequence(sD, g_sHop_sequence.l_d, g_sHop_sequence.n,
							g_sHop_sequence.n_half, g_sHop_sequence.d, tmp_seq);
	if (ret != RET_OK)
	{
		fprintf(stderr, "generate_sequence error\n");
	}
	for (i = 0; i < g_sHop_sequence.l_d; i++)
	{
		g_puw_generate_hop_data_new[i] = tmp_seq[i] % g_sHop_sequence.n;
		g_puw_check_generate_freq_data[g_puw_generate_hop_data_new[i]]++;
	}
	
#endif
#ifdef HOP_SIMULATE
    printf("前5个时隙种子值:\n");
    for(i = 0;i < 500;i++)
    {
        tod_ms = (unsigned int)((PARAM_TOD_SEC) * SAMPLES_PER_SEC + i * MC_MS_STEP);
        unsigned int s = (unsigned int)((i + 1) * 1103 +
                                PARAM_NODE_ID * 2017 +
                                PARAM_NET_ID * 3037 +
                                tod_ms * 4073 +
                                PARAM_KEY_INT) & 0xFFFFu;
        printf("时隙%2d:seed = %d\n",i + 1,s);
    }

    write_data_seqs("test_file_comparison_matlab/dataSeqs.txt", (int*)data_seqs, data_rows, data_cols);


    /* 3. 统计分析 */
    printf("\n========== 性能统计 ==========\n");
    /* 统计一级同步头 */
    for (i = 0; i < 4; i++)
    {
        if (sync_seq[i] > 0 && sync_seq[i] <= g_sHop_sequence.n)
        {
            freq_s1[sync_seq[i] - 1]++;
        }
    }

    /* 统计数据段 */
    total_hops = data_rows * data_cols;
    for (i = 0; i < data_rows; i++)
    {
        for (j = 0; j < data_cols; j++)
        {
            int val = data_seqs[i][j];
            if (val > 0 && val <= g_sHop_sequence.n)
            {
                freq_d[val - 1]++;
            }
        }
    }

    write_statistics("test_file_comparison_matlab/statistics.txt", freq_s1, freq_d, total_hops);

    printf("\n========== 仿真完成 ==========\n");
#endif
}
unsigned int g_puw_hop_freq_para[READ_HOP_FREQ_PARA_LEN];
void read_hop_freq_para()
{
	FILE *fp;
	int i;
	fp = fopen("/sd0:1/hop_freq_para.txt","r");
	if(NULL == fp)
	{
		perror("open hop_freq_para file error\r\n");
		return;
	}
	for(i = 0;i < READ_HOP_FREQ_PARA_LEN;i++)
	{
		if(1 != fscanf(fp,"%u",&g_puw_hop_freq_para[i]))
		{
			perror("read hop_freq_para file error\r\n");
		}
	}
	fclose(fp);
	return;
}
/*
	N        频点数目
	D        最小频率间隔
	L_S1             一级同步头长度
	L_D      数据段长度（必须为偶数）
	NET_ID   网号
	NODE_ID  节点号
*/
void hop_freq_sequence_init()
{
	read_hop_freq_para();
	g_sHop_sequence.n 		= g_puw_hop_freq_para[0];
	g_sHop_sequence.d 		= g_puw_hop_freq_para[1];
	g_sHop_sequence.l_s1 	= g_puw_hop_freq_para[2];
	g_sHop_sequence.l_d 	= g_puw_hop_freq_para[3];
	g_sHop_sequence.net_id  = g_puw_hop_freq_para[4];
	g_sHop_sequence.node_id = g_puw_hop_freq_para[5];
	printf("N:%d D:%d L_S1:%d L_D:%d NET_ID:%d NODE_ID:%d\n",g_sHop_sequence.n,g_sHop_sequence.d,g_sHop_sequence.l_s1,\
															g_sHop_sequence.l_d,g_sHop_sequence.net_id,g_sHop_sequence.node_id);
	
    /*FIXME:Invoke in the initialization read file*/
    g_uw_seed_sync_head = (g_sHop_sequence.net_id * 1103 + 12345) & 0xFFFFu;
    generate_sync_head_sequence(g_pw_generate_hop_sync_new,g_uw_seed_sync_head);
    generate_data_sequence_total();
    memcpy(g_puw_generate_hop_data_init,g_puw_generate_hop_data_new,sizeof(g_puw_generate_hop_data_init));
    
}

#ifndef mac_fre_hopping_h
#define mac_fre_hopping_h

// 函数声明


// 跳频序列结构体
typedef struct {
    uint8_t table_id;                 // 跳频表号
    const uint16_t *common_seq;       // 公共跳频序列指针
    uint16_t common_seq_len;          // 公共序列长度
    const uint16_t *data_seq_pool;    // 数传序列池指针
    uint16_t data_pool_len;           // 数传序列池长度
} freq_hopping_seq_t;

#endif /*mac_fre_hopping_h*/

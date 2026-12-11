#include <stdio.h>
#include <stdlib.h>
#include <main.h>


//// 比较函数：
//int compare(const void* a, const void* b)
//{
//
//}
//
//// 查询函数：
//int get_rec_addr(int net_slot_cnt, int my_node_id)
//{
//
//}

// 将这段代码放在您需要使用 round 的地方
double my_round(double x) 
{
    return (int)(x + (x >= 0.0 ? 0.5 : -0.5));
}

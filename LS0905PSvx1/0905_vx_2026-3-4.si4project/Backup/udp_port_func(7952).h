#ifndef _UDP_PORT_FUNC_H
#define _UDP_PORT_FUNC_H
#include <stdio.h>
#include <stdLib.h>
#include <string.h>
#include <semLib.h>
#include <taskLib.h>
#include <sockLib.h>
#include <msgQLib.h>
#include <in.h>
#define UDP_MSG_Q_NUM 512
#define UDP_MSG_Q_LEN 1024
#define UDP_PORT_NUM  10000	
#define UDP_PC_PORT_NUM  10010
#define UDP_MAX_RECV_MSG_NUM 64

/*TODO:在此处定义一个total struct(enum、struct、pointer)作为全局协议标志位,其他文件extern结构后,将对应的标志和参数进行修改*/


/*外部接口:
 * udp_Task_Init()在初始化时调用
 * udp_data_send_to_pc_task();传入要发送的数据地址和长度
 * g_puw_analysis_udp_data;char数组包含解析出PC端的数据(接收后颠倒大小端)
 * */
void udp_Task_Init(void);
void udp_data_send_to_pc_task(unsigned char *send_msg_q_buf,unsigned char msgQLen);
unsigned int big_2_small_byte_swap(u32 uw_big_bytes_data);
extern unsigned char g_puw_analysis_udp_data[UDP_MAX_RECV_MSG_NUM];
#endif

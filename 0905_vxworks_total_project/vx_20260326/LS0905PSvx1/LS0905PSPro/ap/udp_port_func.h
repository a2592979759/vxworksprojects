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
#define UDP_MSG_Q_LEN 4096
#define UDP_SRC_PORT_NUM  10012	
#define UDP_DST_PORT_NUM  10000	
#define UDP_PC_PORT_NUM  10010
#define UDP_PC_IPERF_RECV_PORT_NUM  10011
#define UDP_MAX_RECV_MSG_NUM 64
#define IPERF_MAX_RECV_MSG_NUM 4096
#define UDP_PC_IP_ADDR    	"192.168.0.2"

#define UDP_HEAD_55   0x55
#define UDP_HEAD_AA   0xAA

#define UDP_TAIL_55   0x55
#define UDP_TAIL_AA   0xAA

enum recv_udp_type{
	ePc_type = 0,
	eIperf_type = 1,
	eUndefine_type = 2
};
enum ap_get_cmd_flag{
	eAp_cmd_null = 0,
	eGet_form_pc_ap_cmd = 1,
	eGet_form_iperf_ap_cmd = 2,
};

enum udp_send_finish_flag{
	eUdp_send_unfinished = 0,
	eUdp_send_finished = 1
};

enum send_to_ap_cmd_flag{
	eSend_to_ap_cmd_flag_allow = 0,
	eSend_to_ap_cmd_flag_pause = 1
};

enum recv_from_ap_cmd{
	eNode_id_set_frame = 0x60,
	
	eUndefine_recv_frame = 0x99,
};

enum send_to_ap_cmd{
	eNode_state_report_frame = 0x10,
	eNode_id_set_ack_frame = 0x61,
	
	eUndefine_send_frame = 0x99,
	
};

/*XXX:在此处定义一个total struct(enum、struct、pointer)作为全局协议标志位,其他文件extern结构后,将对应的标志和参数进行修改*/
typedef struct udp_and_iperf{
	unsigned char puc_recv_pc_data[UDP_MAX_RECV_MSG_NUM];
	unsigned char puc_recv_iperf_data[IPERF_MAX_RECV_MSG_NUM];
	unsigned char puc_send_iperf_data[IPERF_MAX_RECV_MSG_NUM];
	unsigned int  uw_recv_udp_len;
	unsigned int  uw_send_udp_len;
	enum recv_udp_type  eRecv_udp_type;
	enum ap_get_cmd_flag  eAp_get_cmd_flag;
	enum recv_from_ap_cmd eRecv_from_ap_cmd;
	enum send_to_ap_cmd   eSend_to_ap_cmd;	
	enum udp_send_finish_flag eSend_finish_flag;
	unsigned int uw_ap_port_num;
	enum send_to_ap_cmd_flag eSend_to_ap_cmd_flag;
	unsigned int uw_recv_msg_valid_count;
	unsigned int uw_recv_msg_valid_last_count;
}sUdp_and_iperf_t;

/*外部接口:
 * udp_Task_Init()在初始化时调用
 * udp_data_send_to_pc_task();传入要发送的数据地址和长度
 * g_puw_analysis_udp_data;char数组包含解析出PC端的数据(接收后颠倒大小端)
 * */
void udp_Task_Init(void);
void udp_data_send_to_pc_task(unsigned char *send_msg_q_buf,unsigned int msgQLen);
unsigned int big_2_small_byte_swap(u32 uw_big_bytes_data);

#endif

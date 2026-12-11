/*
************************Copyright(c)2025 GKRC************************
************************All rights reserved. ************************
fileName:udp_port_func.c、udp_port_func.h
Author:zrs、lqq
version:V1.0.2
function:UDP function interface design. 
*/

/*
****************************注意事项*********************************
1、适用于vxworks和reworks开发环境下的UDP通信,其余系统理论支持但未实际验证.
2、在入口函数处udp_Task_Init后,仅对udp_data_analysis_task,进行功能解析和回包即可.
3、若有实时检测状态上报的功能需求,需要协调一个新task来进行msgQSend(udp_msg_data_send,puc_udp_recv_data,msgQLen,NO_WAIT ,MSG_PRI_NORMAL).
4、若有其他更复杂的功能需求请联系author进行功能定制.
*/

/*
************************软件版本修改日志*****************************
1、链路自环程序的编写,将iperf数据能够接收并且发送到iperf接收端.
2、将iperf处理功能和之前的功能合并.
3、定义同一的g_sUdp_and_iperf结构，将零散的标志位汇总,降低程序耦合性.
4、优化发送和接收的任务调度,执行逻辑.
5、接收端收完之后需要将g_sUdp_and_iperf.eSend_to_ap_cmd_flag = eSend_to_ap_cmd_flag_allowed;
6、此处还存在首次端口发送错位问题,怀疑是ePc_type 的初始值的问题,0
7、修改为eIperf_type且eSend_to_ap_cmd_flag_pause,在发送时收到eIperf_type同时将其置为eSend_to_ap_cmd_flag_allow(//)
8、XXX:先强制转为iperf端口
9、初步判断存在误判pc包?第一包会固定往那个端口发送,加个全局钥匙or通过帧内容来进行pc包和iperf包的区别(帧头尾or crc)
10、先将可把eIperf_type修改为pc的位置给注释,再wireshark观察是否误判
11、加强发送和接收的判断标识
12、find一次连续上报,直到进行iperf function Test
13、增加src和dst端口的bind,规避iperf接收端回复的ack包
*/

#include "main.h"
#include "udp_port_func.h"
#include "ap_getcmd.h"
MSG_Q_ID udp_msg_data_recv, udp_msg_data_send;
SEM_ID semMatAck;

#if 0
unsigned int g_uw_pc_port = UDP_PC_PORT_NUM;
unsigned char g_puc_analysis_udp_data[UDP_MAX_RECV_MSG_NUM] = {0};
unsigned char g_puc_send_to_pc_data[UDP_MAX_RECV_MSG_NUM] = {0};
unsigned char *g_puc_recv_from_pc_data_malloc = NULL;
unsigned char *g_puc_send_to_pc_data_malloc = NULL;
unsigned int recv_from_pc_data_malloc_error_flag = 0;
unsigned int send_to_pc_data_malloc_error_flag = 0;
unsigned int g_uw_recv_send_flag = 0;
unsigned int g_uw_recv_send_length = 0;
unsigned int g_uw_pc_iperf_port_flag = 0;
#endif
u32 g_u32UdpSend = 0;
u32 g_u32UdpRecv = 0;
sUdp_and_iperf_t g_sUdp_and_iperf;
void udp_sock_task(void);
void udp_data_recv_task(int sockfd);
void udp_data_send_task(int sockfd);
void udp_data_analysis_task(void);
void test_printf_udp_recv_data(unsigned char  *printf_data,unsigned char printf_len);
extern void recv_iperf_data_form_ap();
extern unsigned int g_uw_my_send_ip_flag;
void udp_Task_Init(void)
{
	int ret;
	g_sUdp_and_iperf.eRecv_udp_type = eIperf_type;
	g_sUdp_and_iperf.eSend_to_ap_cmd_flag = eSend_to_ap_cmd_flag_pause;
	ret = taskSpawn("udp_sock_task",120,0,0x100000,(FUNCPTR)udp_sock_task,0,0,0,0,0,0,0,0,0,0);
	if (ret == TASK_ID_ERROR) 
	{
		logMsg("udpSockTask error\n", 1, 2, 3, 4, 5, 6);
		return;
	}	
}

unsigned short udp_crc16_info(char *buf,int msgLen)
{
	unsigned char i;
	unsigned short crc = 0;           
	while (msgLen--)
	{
		crc ^= (unsigned short)(*buf++) << 8; 
		for (i = 0; i < 8; ++i)
		{
			if (crc & 0x8000)
				crc = (crc << 1) ^ 0x8005;
			else
				crc <<= 1;
		}
	}
	return crc;
}
int udp_dst_sock_fd;
int udp_src_sock_fd;
void udp_sock_task(void)
{
	int ret;
	struct sockaddr_in udp_dst_sock_addr;
	struct sockaddr_in udp_src_sock_addr;
	
	udp_msg_data_recv = msgQCreate(UDP_MSG_Q_NUM, UDP_MSG_Q_LEN, MSG_Q_FIFO);
	udp_msg_data_send = msgQCreate(UDP_MSG_Q_NUM, UDP_MSG_Q_LEN, MSG_Q_FIFO);
	
	//semMatAck = semBCreate(SEM_Q_FIFO, SEM_EMPTY);
	udp_dst_sock_fd = socket(AF_INET,SOCK_DGRAM,0);
	memset(&udp_dst_sock_addr,0,sizeof(udp_dst_sock_addr));
	udp_dst_sock_addr.sin_family = AF_INET;
	udp_dst_sock_addr.sin_port   = htons(UDP_DST_PORT_NUM);
	udp_dst_sock_addr.sin_addr.s_addr = INADDR_ANY;
	ret = bind(udp_dst_sock_fd, (struct sockaddr*)&udp_dst_sock_addr,sizeof(udp_dst_sock_addr));
	if(ret < 0)
	{
		printf("%s %d error\r\n",__FILE__,__LINE__);
		return;
	}
	udp_src_sock_fd = socket(AF_INET,SOCK_DGRAM,0);
	memset(&udp_src_sock_addr,0,sizeof(udp_src_sock_addr));
	udp_src_sock_addr.sin_family = AF_INET;
	udp_src_sock_addr.sin_port   = htons(UDP_SRC_PORT_NUM);
	udp_src_sock_addr.sin_addr.s_addr = INADDR_ANY;
	ret = bind(udp_src_sock_fd, (struct sockaddr*)&udp_src_sock_addr,sizeof(udp_src_sock_addr));
	if(ret < 0)
	{
		printf("%s %d error\r\n",__FILE__,__LINE__);
		return;
	}
	taskSpawn("udp_data_recv_task",120,0,0x100000,(FUNCPTR)udp_data_recv_task,udp_dst_sock_fd,0,0,0,0,0,0,0,0,0);
	taskSpawn("udp_data_send_task",125,0,0x100000,(FUNCPTR)udp_data_send_task,udp_src_sock_fd,0,0,0,0,0,0,0,0,0);
	taskSpawn("udp_data_analysis_task",120,0,0x100000,(FUNCPTR)udp_data_analysis_task,udp_dst_sock_fd,0,0,0,0,0,0,0,0,0);
	
	while(1)
	{
		taskDelay(sysClkRateGet()*1000);
	}
}
unsigned int g_uw_test_test1 = 0;
unsigned int g_uw_test_test2 = 0;
unsigned int g_uw_test_test3 = 0;
void udp_data_recv_task(int sockfd)
{
	int i;
	unsigned char *pcBuf;
	char pc_ip_addr[] = "192.168.0.0";
	struct sockaddr_in formAddr;
	int len = sizeof(formAddr);
	int msgLen;
	pcBuf = malloc(UDP_MSG_Q_LEN);
	
	while(1)
	{
		msgLen = recvfrom(sockfd, pcBuf, UDP_MSG_Q_LEN, 0, (struct sockaddr*)&formAddr, &len);
		pc_ip_addr[10] = '0' + g_uw_my_send_ip_flag;
		if(formAddr.sin_addr.s_addr == inet_addr(pc_ip_addr))
		{
			g_sUdp_and_iperf.uw_recv_msg_valid_count++;
			g_uw_test_test1++;
			if(msgLen < 4)
			{
				printf("recv udp data too few\r\n");
			}
			else
			{
#if 1
				if(pcBuf[0] == UDP_HEAD_AA && pcBuf[1] == UDP_HEAD_55 && pcBuf[msgLen-2] == UDP_TAIL_55 && pcBuf[msgLen-1] == UDP_TAIL_AA)
				{
					g_sUdp_and_iperf.eRecv_udp_type = ePc_type;
				}
				else
				{
					g_sUdp_and_iperf.eRecv_udp_type = eIperf_type;
				}
#else
				if(pcBuf[0] == UDP_HEAD_AA && pcBuf[1] == UDP_HEAD_55)
				{
					for(i = 2;i < msgLen - 1;i++)
					{
						if(pcBuf[i] == UDP_TAIL_55 && pcBuf[i + 1] == UDP_TAIL_AA)
						{
							g_sUdp_and_iperf.eRecv_udp_type = ePc_type;
						}
						else
						{
							g_sUdp_and_iperf.eRecv_udp_type = eIperf_type;
						}
					}
				}
				else
				{
					g_sUdp_and_iperf.eRecv_udp_type = eIperf_type;
				}		
#endif
			}
			if(g_sUdp_and_iperf.eRecv_udp_type == ePc_type)
			{
				msgQSend(udp_msg_data_recv,(pcBuf + 2),(msgLen - 4),NO_WAIT ,MSG_PRI_NORMAL);
			}
			else if(g_sUdp_and_iperf.eRecv_udp_type == eIperf_type)
			{
				msgQSend(udp_msg_data_recv,pcBuf,msgLen,NO_WAIT ,MSG_PRI_NORMAL);
			}
			g_u32UdpRecv++;
		}
		else
		{
#if 0
			g_sUdp_and_iperf.uw_recv_msg_valid_count++;
			g_uw_test_test1++;
			if(formAddr.sin_port == UDP_PC_PORT_NUM) 
			{
				g_sUdp_and_iperf.eRecv_udp_type = ePc_type;
			}
			else
			{
				g_sUdp_and_iperf.eRecv_udp_type = eIperf_type;
			}
			msgQSend(udp_msg_data_recv,pcBuf,msgLen,NO_WAIT ,MSG_PRI_NORMAL);
#else
			;
#endif
		}
	}
}

void udp_data_send_task(int sockfd)
{
	int i;
	char *pcBuf;
	char pc_ip_addr[] = "192.168.0.0";
	struct sockaddr_in toAddr;
	int len = sizeof(toAddr);
	int msgLen;
	pcBuf = malloc(UDP_MSG_Q_LEN);
	toAddr.sin_family = AF_INET;
	while(1)
	{
		msgLen = msgQReceive(udp_msg_data_send,pcBuf,UDP_MSG_Q_LEN,WAIT_FOREVER);
		if(g_sUdp_and_iperf.eSend_to_ap_cmd_flag == eSend_to_ap_cmd_flag_allow)
		{
			g_sUdp_and_iperf.uw_ap_port_num = UDP_PC_PORT_NUM;
		}
		if(g_sUdp_and_iperf.eRecv_udp_type == ePc_type)
		{
			g_sUdp_and_iperf.uw_ap_port_num = UDP_PC_PORT_NUM;
			g_sUdp_and_iperf.eRecv_udp_type = eUndefine_type;
		}
		else if(g_sUdp_and_iperf.eRecv_udp_type == eIperf_type)
		{
			g_sUdp_and_iperf.uw_ap_port_num = UDP_PC_IPERF_RECV_PORT_NUM;
			g_sUdp_and_iperf.eRecv_udp_type = eUndefine_type;
//			g_sUdp_and_iperf.eSend_to_ap_cmd_flag = eSend_to_ap_cmd_flag_allow;
		}
#if 1
		if(pcBuf[0] == UDP_HEAD_AA && pcBuf[1] == UDP_HEAD_55 && pcBuf[msgLen-2] == UDP_TAIL_55 && pcBuf[msgLen-1] == UDP_TAIL_AA)
		{
			g_sUdp_and_iperf.uw_ap_port_num = UDP_PC_PORT_NUM;
		}
		else
		{
			g_sUdp_and_iperf.uw_ap_port_num = UDP_PC_IPERF_RECV_PORT_NUM;
		}
#else
		if(pcBuf[0] == UDP_HEAD_AA && pcBuf[1] == UDP_HEAD_55)
		{
			for(i = 2;i < msgLen - 1;i++)
			{
				if(pcBuf[i] == UDP_TAIL_55 && pcBuf[i + 1] == UDP_TAIL_AA)
				{
					g_sUdp_and_iperf.uw_ap_port_num = UDP_PC_PORT_NUM;
				}
				else
				{
					g_sUdp_and_iperf.uw_ap_port_num = UDP_PC_IPERF_RECV_PORT_NUM;
				}
			}
		}
		else
		{
			g_sUdp_and_iperf.uw_ap_port_num = UDP_PC_IPERF_RECV_PORT_NUM;
		}		
#endif
//		g_sUdp_and_iperf.uw_ap_port_num = UDP_PC_IPERF_RECV_PORT_NUM;
		toAddr.sin_port = htons(g_sUdp_and_iperf.uw_ap_port_num);
		pc_ip_addr[10] = '0' + g_uw_my_send_ip_flag;
//		toAddr.sin_addr.s_addr = inet_addr(UDP_PC_IP_ADDR);
		toAddr.sin_addr.s_addr = inet_addr(pc_ip_addr);
		sendto(sockfd, pcBuf, msgLen, 0, (struct sockaddr*)&toAddr, len);
		g_u32UdpSend++;
	}
}

#ifdef test_function
unsigned char g_puc_test_udp_send_data1[6] = {0x11,0x22,0x33,0x44,0x55,0x66};
unsigned char g_puc_test_udp_send_data2[6] = {0x77,0x88,0x99,0xAA,0xBB,0xCC};
#endif

void udp_data_analysis_task(void)
{
	int msgQLen;
	unsigned char *pcBuf;
	unsigned char  puc_udp_recv_data[UDP_MAX_RECV_MSG_NUM];
	unsigned char  uc_udp_frame_head = 0;
	unsigned char  uc_udp_frame_length = 0;
	unsigned short us_udp_crc1 = 0;
	unsigned short us_udp_crc2 = 0;
	pcBuf = (unsigned char *)malloc(UDP_MSG_Q_LEN);
	while(1)
	{
		/*XXX:网络字节序传输为大端,PS默认为小端*/
		msgQLen = msgQReceive(udp_msg_data_recv,pcBuf,UDP_MSG_Q_LEN,WAIT_FOREVER);
		g_sUdp_and_iperf.uw_recv_udp_len = msgQLen;
				
		if(g_sUdp_and_iperf.eRecv_udp_type == ePc_type)
		{
			g_sUdp_and_iperf.eSend_to_ap_cmd_flag = eSend_to_ap_cmd_flag_allow;
			memcpy(g_sUdp_and_iperf.puc_recv_pc_data,pcBuf,g_sUdp_and_iperf.uw_recv_udp_len);
			g_sUdp_and_iperf.eRecv_from_ap_cmd = g_sUdp_and_iperf.puc_recv_pc_data[0];
			g_sUdp_and_iperf.eAp_get_cmd_flag = eGet_form_pc_ap_cmd;
		}
		else if(g_sUdp_and_iperf.eRecv_udp_type == eIperf_type)
		{
			g_sUdp_and_iperf.eSend_to_ap_cmd_flag = eSend_to_ap_cmd_flag_pause;
			memcpy(g_sUdp_and_iperf.puc_recv_iperf_data,pcBuf,g_sUdp_and_iperf.uw_recv_udp_len);
			g_sUdp_and_iperf.eAp_get_cmd_flag = eGet_form_iperf_ap_cmd;
			if(g_sUdp_and_iperf.uw_recv_msg_valid_last_count == g_sUdp_and_iperf.uw_recv_msg_valid_count)
			{
//				g_sUdp_and_iperf.eSend_to_ap_cmd_flag = eSend_to_ap_cmd_flag_allow;
			}
			if(g_uw_test_test1 == g_uw_test_test2)
			{
				g_uw_test_test3 = 1;
			}
			
			recv_iperf_data_form_ap();
			g_sUdp_and_iperf.uw_recv_msg_valid_last_count = g_sUdp_and_iperf.uw_recv_msg_valid_count;
			g_uw_test_test2 = g_uw_test_test1;
		}
		else
		{
			;
		}
	}
}

void udp_data_send_to_pc_task(unsigned char *send_msg_q_buf,unsigned int msgQLen)
{
	msgQSend(udp_msg_data_send,send_msg_q_buf,msgQLen,NO_WAIT ,MSG_PRI_NORMAL);
}

void test_printf_udp_recv_data(unsigned char  *printf_data,unsigned char printf_len)
{
	int i = 0;
	for(i = 0;i < printf_len;i++)
	{
		printf("udp_recv_data[%d]%x\r\n",i,printf_data[i]);
	}
}

unsigned int big_2_small_byte_swap(u32 uw_big_bytes_data)
{
    unsigned int uw_small_bytes_data;
    uw_small_bytes_data  =  (uw_big_bytes_data << 24) & 0xFF000000;
    uw_small_bytes_data |= (uw_big_bytes_data << 8) & 0x00FF0000;
    uw_small_bytes_data |= (uw_big_bytes_data >> 8) & 0x0000FF00;
    uw_small_bytes_data |= (uw_big_bytes_data >> 24) & 0x000000FF;
    return uw_small_bytes_data;
}


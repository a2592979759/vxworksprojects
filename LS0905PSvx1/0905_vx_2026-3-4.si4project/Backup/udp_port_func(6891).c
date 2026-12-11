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
1、.......


*/
#include "main.h"
#include "udp_port_func.h"

MSG_Q_ID udp_msg_data_recv, udp_msg_data_send;
SEM_ID semMatAck;

unsigned char g_puc_udp_pc_ip[20] = "192.168.0.2";
unsigned int g_uw_pc_port = UDP_PC_PORT_NUM;
unsigned char g_puc_analysis_udp_data[UDP_MAX_RECV_MSG_NUM] = {0};


void udp_sock_task(void);
void udp_data_recv_task(int sockfd);
void udp_data_send_task(int sockfd);
void udp_data_analysis_task(void);
void test_printf_udp_recv_data(unsigned char  *printf_data,unsigned char printf_len);

void udp_Task_Init(void)
{
	int ret;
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

void udp_sock_task(void)
{
	int ret;
	struct sockaddr_in udp_sock_addr;
	int udp_sock_fd;
	
	udp_msg_data_recv = msgQCreate(UDP_MSG_Q_NUM, UDP_MSG_Q_LEN, MSG_Q_FIFO);
	udp_msg_data_send = msgQCreate(UDP_MSG_Q_NUM, UDP_MSG_Q_LEN, MSG_Q_FIFO);
	
	//semMatAck = semBCreate(SEM_Q_FIFO, SEM_EMPTY);
	udp_sock_fd = socket(AF_INET,SOCK_DGRAM,0);
	memset(&udp_sock_addr,0,sizeof(udp_sock_addr));
	udp_sock_addr.sin_family = AF_INET;
	udp_sock_addr.sin_port   = htons(UDP_PORT_NUM);
	udp_sock_addr.sin_addr.s_addr = INADDR_ANY;
	ret = bind(udp_sock_fd, (struct sockaddr*)&udp_sock_addr,sizeof(udp_sock_addr));
	if(ret < 0)
	{
		printf("%s %d error\r\n",__FILE__,__LINE__);
		return;
	}
	taskSpawn("udp_data_recv_task",150,0,0x100000,(FUNCPTR)udp_data_recv_task,udp_sock_fd,0,0,0,0,0,0,0,0,0);
	taskSpawn("udp_data_send_task",150,0,0x100000,(FUNCPTR)udp_data_send_task,udp_sock_fd,0,0,0,0,0,0,0,0,0);
	taskSpawn("udp_data_analysis_task",150,0,0x100000,(FUNCPTR)udp_data_analysis_task,udp_sock_fd,0,0,0,0,0,0,0,0,0);
	
	while(1)
	{
		taskDelay(sysClkRateGet()*1000);
	}
}

void udp_data_recv_task(int sockfd)
{
	char *buf;
	struct sockaddr_in formAddr;
	int len = sizeof(formAddr);
	int msgLen;
	buf = malloc(UDP_MSG_Q_LEN);
	
	while(1)
	{
		msgLen = recvfrom(sockfd, buf, UDP_MSG_Q_LEN, 0, (struct sockaddr*)&formAddr, &len);
		if(formAddr.sin_addr.s_addr == inet_addr(g_puc_udp_pc_ip))
		{
			msgQSend(udp_msg_data_recv,buf,msgLen,NO_WAIT ,MSG_PRI_NORMAL);
		}
		else
			;
	}
}

void udp_data_send_task(int sockfd)
{
	char *buf;
	struct sockaddr_in toAddr;
	int len = sizeof(toAddr);
	int msgLen;
	buf = malloc(UDP_MSG_Q_LEN);
	toAddr.sin_family = AF_INET;
	while(1)
	{
		msgLen = msgQReceive(udp_msg_data_send,buf,UDP_MSG_Q_LEN,WAIT_FOREVER);
		toAddr.sin_port = htons(g_uw_pc_port);
		toAddr.sin_addr.s_addr = inet_addr(g_puc_udp_pc_ip);
		sendto(sockfd, buf, msgLen, 0, (struct sockaddr*)&toAddr, len);
	}
}

#ifdef test_function
unsigned char g_puc_test_udp_send_data1[6] = {0x11,0x22,0x33,0x44,0x55,0x66};
unsigned char g_puc_test_udp_send_data2[6] = {0x77,0x88,0x99,0xAA,0xBB,0xCC};
#endif
void udp_data_analysis_task(void)
{
	int msgQLen;
	unsigned char  puc_udp_recv_data[UDP_MAX_RECV_MSG_NUM];
	unsigned char  uc_udp_frame_head = 0;
	unsigned char  uc_udp_frame_length = 0;
	unsigned short us_udp_crc1 = 0;
	unsigned short us_udp_crc2 = 0;
	
	while(1)
	{
		/*XXX:网络字节序传输为大端,PS默认为小端*/
		msgQLen = msgQReceive(udp_msg_data_recv,puc_udp_recv_data,UDP_MSG_Q_LEN,WAIT_FOREVER);
		memcpy(g_puc_analysis_udp_data,puc_udp_recv_data,msgQLen);
		ap_get_cmd = 1;
//		uc_udp_frame_head = puc_udp_recv_data[0];
//		uc_udp_frame_length = puc_udp_recv_data[1];
//		
//		if(us_udp_crc1 != us_udp_crc2)
//		{
//			printf("udp crc error!\n");
//			continue ;
//		}
		
//		switch(uc_udp_frame_head)
//		{
//			case 0xAA:
//				memcpy(g_puc_analysis_udp_data,puc_udp_recv_data,msgQLen);
//#ifdef test_function
//				test_printf_udp_recv_data(g_puc_analysis_udp_data,msgQLen);
//				udp_data_send_to_pc_task(g_puc_test_udp_send_data1,msgQLen);
//#endif
//			break;
//			default:
//				printf("udp frame head error\r\n");
//			break;
//		}
	}
}


void udp_data_send_to_pc_task(unsigned char *send_msg_q_buf,unsigned char msgQLen)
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

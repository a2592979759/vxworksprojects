#include "udpFunction.h"


MSG_Q_ID xUdp_sock_recv_queue, xUdp_sock_send_queue;				//网口数据接收/发送队列
MSG_Q_ID xUdp_proc_recv_queue, xUdp_proc_send_queue;				//解析数据接收/发送队列

unsigned char g_pucUdp_ip_addr[20] = "192.168.0.100";
unsigned int  g_uwUdp_port         = 10010;

void vUdp_recv_task(int sockfd)
{
	char *cUdp_temp_buf;
	struct sockaddr_in formAddr;
	int iForm_addr_len = sizeof(formAddr);
	int iRecv_msg_length;
	cUdp_temp_buf = malloc(UDP_MSG_LEN);
	
	
	while(1)
	{
		iRecv_msg_length = recvfrom(sockfd, cUdp_temp_buf, UDP_MSG_LEN, 0, (struct sockaddr*)&formAddr, &iForm_addr_len);
//		logMsg("%x %x \n\r",formAddr.sin_addr.s_addr,formAddr.sin_port,0,0,0,0);
		if(formAddr.sin_addr.s_addr == inet_addr(g_pucUdp_ip_addr))  
		{
			if(formAddr.sin_port == htons(10010))
			{
				g_uwUdp_port = 10010;
				msgQSend(xUdp_sock_recv_queue,cUdp_temp_buf,iRecv_msg_length,NO_WAIT ,MSG_PRI_NORMAL);
			}
			if(formAddr.sin_port == htons(10011))
			{
				g_uwUdp_port = 10011;
				msgQSend(xUdp_sock_recv_queue,cUdp_temp_buf,iRecv_msg_length,NO_WAIT ,MSG_PRI_NORMAL);
			}
		}
		else
			;
	}
}
void vUdp_send_task(int sockfd)
{
	char *cUdp_temp_buf;
	struct sockaddr_in toAddr;
	int iTo_addr_len = sizeof(toAddr);
	int iRecv_msg_length;
	cUdp_temp_buf = malloc(UDP_MSG_LEN);
	toAddr.sin_family = AF_INET;
	while(1)
	{
		iRecv_msg_length = msgQReceive(xUdp_sock_send_queue,cUdp_temp_buf,UDP_MSG_LEN,WAIT_FOREVER);
//		iRecv_msg_length = msgQReceive(xUdp_sock_recv_queue,cUdp_temp_buf,UDP_MSG_LEN,WAIT_FOREVER);
		toAddr.sin_port = htons(g_uwUdp_port);
		toAddr.sin_addr.s_addr = inet_addr(g_pucUdp_ip_addr);
		sendto(sockfd, cUdp_temp_buf, iRecv_msg_length, 0, (struct sockaddr*)&toAddr, iRecv_msg_length);
	}
}


void vUdp_data_parsing_task(void)
{
	int iRecv_msg_length;
	unsigned char pucUdp_recv_frame[1024];
	unsigned char ucFrame_head = 0;
	unsigned char ucFrame_length = 0;
	unsigned short usUdp_recv_crc = 0;
	unsigned short usUdp_calculate_crc = 0;
	
	while(1)
	{
		
		iRecv_msg_length = msgQReceive(xUdp_sock_recv_queue,pucUdp_recv_frame,UDP_MSG_LEN,WAIT_FOREVER);
		ucFrame_head = pucUdp_recv_frame[0];
		ucFrame_length = pucUdp_recv_frame[1];
		usUdp_recv_crc = (pucUdp_recv_frame[ucFrame_length + 2] << 8) | pucUdp_recv_frame[ucFrame_length + 3];
		usUdp_calculate_crc = crc16_info(pucUdp_recv_frame,ucFrame_length + 2);
		
		if(usUdp_recv_crc != usUdp_calculate_crc)
		{
			printf("udp crc error !!!\r\n");
			continue ;
		}

		switch(ucFrame_head)
		{
		case 0xAA:
				msgQSend(xUdp_sock_send_queue,pucUdp_recv_frame,iRecv_msg_length,NO_WAIT ,MSG_PRI_NORMAL);		//ack原包返回

		
				break;
		default:
			printf("cmd error\r\n");
		}
	
	}
}


void vUdp_sock_task(void)
{
	int    ret;
	struct sockaddr_in sUdp_sock_addr;
	int    iUdp_sock_fd;
	
	xUdp_sock_recv_queue = msgQCreate(UDP_MSG_NUM, UDP_MSG_LEN, MSG_Q_FIFO);
	xUdp_sock_send_queue = msgQCreate(UDP_MSG_NUM, UDP_MSG_LEN, MSG_Q_FIFO);
	xUdp_proc_recv_queue = msgQCreate(UDP_MSG_NUM, UDP_MSG_LEN, MSG_Q_FIFO);
	xUdp_proc_send_queue = msgQCreate(UDP_MSG_NUM, UDP_MSG_LEN, MSG_Q_FIFO);
	
	
	iUdp_sock_fd = socket(AF_INET,SOCK_DGRAM,0);
	memset(&sUdp_sock_addr,0,sizeof(sUdp_sock_addr));
	sUdp_sock_addr.sin_family = AF_INET;
	sUdp_sock_addr.sin_port   = htons(10000);
	sUdp_sock_addr.sin_addr.s_addr = INADDR_ANY;
	ret = bind(iUdp_sock_fd, (struct sockaddr*)&sUdp_sock_addr,sizeof(sUdp_sock_addr));
	if(ret < 0)
	{
		printf("%s %d error\r\n",__FILE__,__LINE__);
		return;
	}
	
	taskSpawn("Udp_recv_task",150,0,0x100000,(FUNCPTR)vUdp_recv_task,iUdp_sock_fd,0,0,0,0,0,0,0,0,0);
	taskSpawn("Udp_send_task",150,0,0x100000,(FUNCPTR)vUdp_send_task,iUdp_sock_fd,0,0,0,0,0,0,0,0,0);
	taskSpawn("Udp_data_parsing_task",150,0,0x100000,(FUNCPTR)vUdp_data_parsing_task,iUdp_sock_fd,0,0,0,0,0,0,0,0,0);

	while(1)
	{
		taskDelay(sysClkRateGet()*1000);
	}
}

void vUdp_task_init(void)
{
	int ret;

	ret = taskSpawn("udp_sock_task",120,0,0x100000,(FUNCPTR)vUdp_sock_task,0,0,0,0,0,0,0,0,0,0);
	if (ret == TASK_ID_ERROR) 
	{
		logMsg("udp_sock_task error\n", 1, 2, 3, 4, 5, 6);
		return;
	}	
}

#include "server.h"



char o_local_ip_addr_1[16] = "192.168.10.102";	//本地IP地址1
char o_local_ip_addr_2[16] = "192.168.10.103";	//本地IP地址2
int o_port1_sockfd = -1;					//TCP通道1套接字
int o_port2_sockfd = -1;					//TCP通道2套接字
int o_port3_sockfd = -1;					//TCP通道3套接字
int o_port4_sockfd = -1;					//TCP通道4套接字
int o_port1_accept_sockfd = -1;				//TCP通道1连接套接字
int o_port2_accept_sockfd = -1;				//TCP通道2连接套接字
int o_port3_accept_sockfd = -1;				//TCP通道3连接套接字
int o_port4_accept_sockfd = -1;				//TCP通道4连接套接字



/*
 *监听端口1
 */
void tcpServerProt1Task(void)
{
	char recv_buff[65536] = {0};
	int ret = 0;
	int recv_len = 0;
	char log_data[1024] = {0};
	
	o_port1_sockfd = tcpCreatSocket();
	if(0 > o_port1_sockfd)
	{
		testLogPrint("socket_1创建失败！",1);
	}
	
	ret = tcpBindAndListen(o_port1_sockfd, (char *)o_local_ip_addr_1, LOCAL_PROT_1, 1);
	if(0 > ret)
	{
		testLogPrint("bind_and_listen_1失败！",1);
		tcpClose(o_port1_sockfd);
	}
	myDelay(1);
	memset(log_data,0,1024);
	sprintf(log_data,"服务端ip=%s，端口=%d",o_local_ip_addr_1,LOCAL_PROT_1);
	testLogPrint(log_data,1);
	
	while(1)
	{
		o_port1_accept_sockfd = -1;
		if(0 > (o_port1_accept_sockfd = tcpServerAccept(o_port1_sockfd)))
		{
			continue;
		}
		else
		{
//			o_device_status.ethernet3_link = 0x01;
			memset(log_data,0,1024);
			sprintf(log_data,"%d端口，客户端连接成功！new_sockfd = %d",LOCAL_PROT_1, o_port1_accept_sockfd);
			testLogPrint(log_data,1);
			
			while(1)
			{
				recv_len = tcpRecv(o_port1_accept_sockfd, recv_buff, sizeof(recv_buff));
				if(0 > recv_len)
				{
//					o_device_status.ethernet3_link = 0x00;
					memset(log_data,0,1024);
					sprintf(log_data,"%d端口，接收客户端消息失败(new_sockfd=%d)",LOCAL_PROT_1,o_port1_accept_sockfd);
					testLogPrint(log_data,1);
					tcpClose(o_port1_accept_sockfd);
					break;
				}
				else if(0 == recv_len)
				{
//					o_device_status.ethernet3_link = 0x00;
					memset(log_data,0,1024);
					sprintf(log_data,"%d端口，客户端断开连接(new_sockfd=%d)",LOCAL_PROT_1,o_port1_accept_sockfd);
					testLogPrint(log_data,1);
					tcpClose(o_port1_accept_sockfd);
					break;
				}
				else
				{
				}
			}
		}
	}
	tcpClose(o_port1_sockfd);
}

/*
 *监听端口2
 */
void tcpServerProt2Task(void)
{
	char recv_buff[65536] = {0};
	int ret = 0;
	int recv_len = 0;
	unsigned char crc1 = 0;
	unsigned char crc2 = 0;
	unsigned short recv_head = 0;
	unsigned char recv_type = 0;
	char log_data[1024] = {0};
	
	o_port2_sockfd = tcpCreatSocket();
	if(0 > o_port2_sockfd)
	{
		testLogPrint("socket_2创建失败！",1);
	}
	
	ret = tcpBindAndListen(o_port2_sockfd, (char *)o_local_ip_addr_1, LOCAL_PROT_2, 1);
	if(0 > ret)
	{
		testLogPrint("bind_and_listen_2失败！",1);
		tcpClose(o_port2_sockfd);
	}
	myDelay(1);
	memset(log_data,0,1024);
	sprintf(log_data,"服务端ip=%s，端口=%d",o_local_ip_addr_1,LOCAL_PROT_2);
	testLogPrint(log_data,1);
	
	while(1)
	{
		if(0 > (o_port2_accept_sockfd = tcpServerAccept(o_port2_sockfd)))
		{
			continue;
		}
		else
		{
			memset(log_data,0,1024);
			sprintf(log_data,"%d端口，客户端连接成功！new_sockfd = %d",LOCAL_PROT_2, o_port2_accept_sockfd);
			testLogPrint(log_data,1);
			
			while(1)
			{
				recv_len = tcpRecv(o_port2_accept_sockfd, recv_buff, sizeof(recv_buff));
				if(0 > recv_len)
				{
					memset(log_data,0,1024);
					sprintf(log_data,"%d端口，接收客户端消息失败(new_sockfd=%d)",LOCAL_PROT_2,o_port2_accept_sockfd);
					testLogPrint(log_data,1);
					tcpClose(o_port2_accept_sockfd);
					break;
				}
				else if(0 == recv_len)
				{
					memset(log_data,0,1024);
					sprintf(log_data,"%d端口，客户端断开连接(new_sockfd=%d)",LOCAL_PROT_2,o_port2_accept_sockfd);
					testLogPrint(log_data,1);
					tcpClose(o_port2_accept_sockfd);
					o_port2_accept_sockfd = -1;
					break;
				}
				else
				{
					crc1 = recv_buff[recv_len - 1];
					crc2 = crc8_check((unsigned char *)recv_buff,recv_len - 1);
					if(crc1 == crc2)
					{
						memcpy(&recv_head,recv_buff,2);
						memcpy(&recv_type,recv_buff + 2,1);
						
						if((recv_head == 0xBDBD) && (recv_type == 0x02))
						{
							msgQSend(hostDataRecvMsgQ, (recv_buff + 5), 5, NO_WAIT, MSG_PRI_NORMAL);
						}else
						{
							printf("tcp_prot2 recv error\n");
						}
					}else
					{
						printf("tcp_prot2 crc error\n");
					}
				}
			}
		}
	}
	tcpClose(o_port2_sockfd);
}

/*
 *监听端口3
 */
void tcpServerProt3Task(void)
{
	char recv_buff[65536] = {0};
	int ret = 0;
	int recv_len = 0;
	char log_data[1024] = {0};
	
	o_port3_sockfd = tcpCreatSocket();
	if(0 > o_port3_sockfd)
	{
		testLogPrint("socket_1创建失败！",1);
	}
	
	ret = tcpBindAndListen(o_port3_sockfd, (char *)o_local_ip_addr_1, LOCAL_PROT_3, 1);
	if(0 > ret)
	{
		testLogPrint("bind_and_listen_1失败！",1);
		tcpClose(o_port3_sockfd);
	}
	myDelay(1);
	memset(log_data,0,1024);
	sprintf(log_data,"服务端ip=%s，端口=%d",o_local_ip_addr_1,LOCAL_PROT_3);
	testLogPrint(log_data,1);
	
	while(1)
	{
		if(0 > (o_port3_accept_sockfd = tcpServerAccept(o_port3_sockfd)))
		{
			continue;
		}
		else
		{
			memset(log_data,0,1024);
			sprintf(log_data,"%d端口，客户端连接成功！new_sockfd = %d",LOCAL_PROT_3, o_port3_accept_sockfd);
			testLogPrint(log_data,1);
			
			while(1)
			{
				recv_len = tcpRecv(o_port3_accept_sockfd, recv_buff, sizeof(recv_buff));
				if(0 > recv_len)
				{
					memset(log_data,0,1024);
					sprintf(log_data,"%d端口，接收客户端消息失败(new_sockfd=%d)",LOCAL_PROT_3,o_port3_accept_sockfd);
					testLogPrint(log_data,1);
					continue;
				}
				else if(0 == recv_len)
				{
					memset(log_data,0,1024);
					sprintf(log_data,"%d端口，客户端断开连接(new_sockfd=%d)",LOCAL_PROT_3,o_port3_accept_sockfd);
					testLogPrint(log_data,1);
					tcpClose(o_port3_accept_sockfd);
					o_port3_accept_sockfd = -1;
					break;
				}
				else
				{
				}
			}
		}
	}
	tcpClose(o_port3_sockfd);
}

/*
 *监听端口4
 */
void tcpServerProt4Task(void)
{
	char recv_buff[65536] = {0};
	struct device_status soc1_device_status;
	int ret = 0;
	int recv_len = 0;
	char log_data[1024] = {0};
	
	o_port4_sockfd = tcpCreatSocket();
	if(0 > o_port4_sockfd)
	{
		testLogPrint("socket创建失败！",1);
	}
	
	ret = tcpBindAndListen(o_port4_sockfd, (char *)o_local_ip_addr_1, LOCAL_PROT_4, 1);
	if(0 > ret)
	{
		testLogPrint("bind_and_listen失败！",1);
		tcpClose(o_port4_sockfd);
	}
	myDelay(1);
	memset(log_data,0,1024);
	sprintf(log_data,"服务端ip=%s，端口=%d",o_local_ip_addr_1,LOCAL_PROT_4);
	testLogPrint(log_data,1);
	
	while(1)
	{
		if(0 > (o_port4_accept_sockfd = tcpServerAccept(o_port4_sockfd)))
		{
			continue;
		}
		else
		{
			o_device_status.ethernet2_link = 0x01;
			memset(log_data,0,1024);
			sprintf(log_data,"%d端口，客户端连接成功！new_sockfd = %d",LOCAL_PROT_4, o_port4_accept_sockfd);
			testLogPrint(log_data,1);
			
			while(1)
			{
				recv_len = tcpRecv(o_port4_accept_sockfd, recv_buff, sizeof(recv_buff));
				if(0 > recv_len)
				{
					o_device_status.ethernet2_link = 0x00;
					memset(log_data,0,1024);
					sprintf(log_data,"%d端口，接收客户端消息失败(new_sockfd=%d)",LOCAL_PROT_4,o_port4_accept_sockfd);
					testLogPrint(log_data,1);
					continue;
				}
				else if(0 == recv_len)
				{
					o_device_status.ethernet2_link = 0x00;
					memset(log_data,0,1024);
					sprintf(log_data,"%d端口，客户端断开连接(new_sockfd=%d)",LOCAL_PROT_4,o_port4_accept_sockfd);
					testLogPrint(log_data,1);
					tcpClose(o_port4_accept_sockfd);
					o_port4_accept_sockfd = -1;
					break;
				}
				else
				{
					memcpy(&o_save_time_format,recv_buff,sizeof(struct time_format));
					memcpy(&soc1_device_status,recv_buff + sizeof(struct time_format),sizeof(struct device_status));
					o_device_status.ethernet1_link = soc1_device_status.ethernet1_link;
					o_device_status.soc1_memory_footprint = soc1_device_status.soc1_memory_footprint;
					o_device_status.soc1_cpu_footprint = soc1_device_status.soc1_cpu_footprint;
					o_device_status.soc1_disk_footprint = soc1_device_status.soc1_disk_footprint;
				}
			}
		}
	}
	tcpClose(o_port4_sockfd);
}

/*
 *设备状态上报函数
 */
void sendDeviceStatus(void)
{
	unsigned char send_buff[1024] = {0};
	unsigned char crc = 0;
	short len = 0;
	
	send_buff[0] = 0xAD;
	send_buff[1] = 0xAD;
	send_buff[2] = 0x00;
	
	len = sizeof(struct device_status);
	memcpy(send_buff + 3,&len,2);
	memcpy(send_buff + 5,&o_device_status,len);
	
	crc = crc8_check(send_buff,len + 5);
	memcpy(send_buff + len + 5,&crc,1);
	
	if(o_port1_accept_sockfd != -1)
	{
		tcpSend(o_port1_accept_sockfd, send_buff, (len + 6));
	}else
	{
//		printf("上位机端口未连接！\n");
	}
}

/*
 *状态上报任务
 */
void sendStatusTask(void)
{
	while(1)
	{
		myDelay(2);
		sendDeviceStatus();
	}
}

/*
 *创建四个服务端任务
 */
void serverStartListen(void)
{
	int ret;
	pthread_t pthread_1;
	pthread_t pthread_2;
//	pthread_t pthread_3;
	pthread_t pthread_4;
	pthread_t pthread_5;
	
	getLocalIP("gem0",o_local_ip_addr_1);
//	getLocalIP("gem1",o_local_ip_addr_2);

	ret = taskConcurrency((char *)"SerProt1",&pthread_1,(void *)tcpServerProt1Task);
	if (ret == TASK_ID_ERROR)
	{
		printf("tcpServerProt1Task error\n");
	}
	ret = taskConcurrency((char *)"SerProt2",&pthread_2,(void *)tcpServerProt2Task);
	if (ret == TASK_ID_ERROR)
	{
		printf("tcpServerProt2Task error\n");
	}
//	ret = taskConcurrency((char *)"SerProt3",&pthread_3,(void *)tcpServerProt3Task);
//	if (ret == TASK_ID_ERROR)
//	{
//		printf("tcpServerProt3Task error\n");
//	}
	ret = taskConcurrency((char *)"SerProt4",&pthread_4,(void *)tcpServerProt4Task);
	if (ret == TASK_ID_ERROR)
	{
		printf("tcpServerProt4Task error\n");
	}
	ret = taskConcurrency((char *)"sendStatus",&pthread_5,(void *)sendStatusTask);
	if (ret == TASK_ID_ERROR)
	{
		printf("sendStatusTask error\n");
	}
}







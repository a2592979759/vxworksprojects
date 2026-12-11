#include "client.h"



char o_local_ip_addr[16] = "192.168.10.102";	//本地IP地址1
int o_sockfd = -1;//远程连接套接字



/*
 *客户端接收任务
 */
void tcpClientRecvTask(void)
{
	char recv_buf[1024] = {0};
	int recv_bytes = 0;
	
	while(1)
	{
		memset(recv_buf, 0, sizeof(recv_buf));
		recv_bytes = tcpRecv(o_sockfd, recv_buf, sizeof(recv_buf));//阻塞等待接收数据
		if(0 > recv_bytes)
		{
			printf("网口2连接异常\n");
			o_device_status.ethernet2_link = 0x00;
		}
		else if(0 == recv_bytes)
		{
			printf("网口2连接错误\n");
			o_device_status.ethernet2_link = 0x00;
		}
		else
		{
			printf("%s\n",recv_buf);
		}
	}
}

/*
 *客户端发送函数
 */
void tcpClientSend(char *data_buf)
{
	if(0 > tcpSend(o_sockfd, data_buf, strlen(data_buf)))
	{
		printf("数据发送错误\n");
	}
	else
	{
	}
}

/*
 *创建客户端收发任务
 */
void clientRecvSend(void)
{
	int ret;
	pthread_t pthread;
	
	getLocalIP("eth0",o_local_ip_addr);
	
	o_sockfd = tcpCreatSocket();
	if(0 > o_sockfd)
	{
		printf("socket创建失败\n");
	}
	if(0 > tcpBindAndListen(o_sockfd,o_local_ip_addr,LOCAL_PROT_1,0))//绑定本机ip和端口
	{
		printf("绑定ip端口失败\n");
	}
	while(1)
	{
		if(0 > tcpClientConnect(o_sockfd,DISTANT_IP,DISTANT_PROT))//与服务端建立连接
		{
			myDelay(1);
		}else
		{
			printf("网口2连接成功\n");
			o_device_status.ethernet2_link = 0x01;
			break;
		}
	}

	ret = taskConcurrency((char *)"CliRecv",&pthread,(void *)tcpClientRecvTask);
	if (ret == TASK_ID_ERROR)
	{
		printf("tcpClientRecvTask error\n");
	}
}


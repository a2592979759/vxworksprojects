#include "socket.h"



/*
 * 获取本地IP地址
 */
void getLocalIP(char *eth,char *local_ip_addr)
{
	register int fd;
	struct ifreq ifr;
	char log_data[1024] = {0};

	fd = socket(AF_INET,SOCK_DGRAM,0);
	strcpy(ifr.ifr_name,eth);
	ioctl(fd,SIOCGIFADDR,&ifr);
	strcpy(local_ip_addr,inet_ntoa(((struct sockaddr_in *)&ifr.ifr_addr)->sin_addr));
	close(fd);
	memset(log_data,0,1024);
	sprintf(log_data,"%s local_ip_addr:%s",eth,local_ip_addr);
	testLogPrint(log_data,1);
}

/*
 *创建socket通信
 */
int tcpCreatSocket(void)
{
	int sockfd = 0;
	
	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if(0 > sockfd)
	{
		perror("socket");
		return -1;
	}
	
	int b_reuseaddr = 1;//设置套接字可在服务端主动关闭又重新启动后能立马连接，不必等待
	if(0 > setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, (const char*)&b_reuseaddr, sizeof(int)))
	{
		perror("setsockopt SO_REUSEADDR");
	}

	int n_send_buf = 8*1024;//设置发送缓存区大小
	if(0 > setsockopt(sockfd, SOL_SOCKET, SO_SNDBUF, (const char*)&n_send_buf, sizeof(n_send_buf)))
	{
		perror("setsockopt SO_SNDBUF");
	}
	int n_recv_buf = 1*1024*1024;//设置接收缓存区大小
	if(0 > setsockopt(sockfd, SOL_SOCKET, SO_RCVBUF, (const char*)&n_recv_buf, sizeof(n_recv_buf)))
	{
		perror("setsockopt SO_RCVBUF");
	}
	
	return sockfd;
}

/*
 *绑定ip端口并监听
 */
int tcpBindAndListen(int sockfd, char *ip, int port, int max_listen_num)
{
	unsigned int ip_addr = 0;
	struct sockaddr_in local_addr = {0};
	
	local_addr.sin_family = AF_INET;
	local_addr.sin_port = htons(port);
	inet_pton(AF_INET, ip, &ip_addr);
	local_addr.sin_addr.s_addr = ip_addr;
	
	if(0 > bind(sockfd, (struct sockaddr *)&local_addr, sizeof(local_addr)))
	{
		perror("bind");
		return -1;
	}
	
	if(max_listen_num > 0)//限制连接设备数量
	{
		if(0 > listen(sockfd, max_listen_num))
		{
			perror("listen");
			return -1;
		}
	}
	
	return 0;
}

/*
 *tcp等待客户端连接
 */
int tcpServerAccept(int sockfd)
{
	int new_sockfd = 0;
	
	struct sockaddr_in remote_addr = {0};
	socklen_t sock_len = 0;
	
	new_sockfd = accept(sockfd, (struct sockaddr *)&remote_addr, &sock_len);
	if(0 > new_sockfd)
	{
		perror("accept");
		return -1;
	}
	
	return new_sockfd;
}

/*
 *客户端建立连接
 */
int tcpClientConnect(int sockfd, char *ip, int port)
{
	unsigned int ip_addr = 0;
	struct sockaddr_in server_addr = {0};
	
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(port);
	inet_pton(AF_INET, ip, &ip_addr);
	server_addr.sin_addr.s_addr = ip_addr;
	
	if(0 > connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)))
	{
		perror("connect");
		return -1;
	}
	
	return 0;
}

/*
 *tcp发送消息
 */
int tcpSend(int sockfd, void *send_buf, int len)
{
	int send_bytes = 0;
	if(0 > (send_bytes = send(sockfd, send_buf, len, MSG_DONTWAIT)))
	{
		perror("send");
		return -1;
	}
	
	return send_bytes;
}

/*
 *tcp接收消息
 */
int tcpRecv(int sockfd, void *recv_buf, int len)
{
	int recv_bytes = 0;
	
	if(0 > (recv_bytes = recv(sockfd, recv_buf, len, 0)))
	{
		perror("recv");
		return -1;
	}
	
	return recv_bytes;
}

/*
 *tcp关闭sockfd通信句柄
 */
void tcpClose(int sockfd)
{
	if(sockfd > 0)
	{
		close(sockfd);
	}
}

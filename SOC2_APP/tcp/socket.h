#ifndef _SOCKET_H_
#define _SOCKET_H_



#include "../globals.h"
#include "server.h"
#include "client.h"



/*
 * 获取本地IP地址
 */
void getLocalIP(char *eth,char *local_ip_addr);

/*
 *创建socket通信
 */
int tcpCreatSocket(void);

/*
 *绑定ip端口并监听
 */
int tcpBindAndListen(int sockfd, char *ip, int port, int max_listen_num);

/*
 *tcp等待客户端连接
 */
int tcpServerAccept(int sockfd);

/*
 *客户端建立连接
 */
int tcpClientConnect(int sockfd, char *server_ip, int server_port);

/*
 *tcp发送消息
 */
int tcpSend(int sockfd, void *send_buf, int len);

/*
 *tcp接收消息
 */
int tcpRecv(int sockfd, void *recv_buf, int len);

/*
 *tcp关闭sockfd通信句柄
 */
void tcpClose(int sockfd);



#endif //SOCKET_H_

#ifndef _CLIENT_H_
#define _CLIENT_H_



#include "socket.h"



#define DISTANT_IP "192.168.10.101"		//远端连接ip
#define DISTANT_PROT 8888				//远端连接端口



/*
 *客户端接收任务
 */
void tcpClientRecvTask(void);

/*
 *客户端发送函数
 */
void tcpClientSend(char *data_buf);

/*
 *创建客户端收发任务
 */
void clientRecvSend(void);



#endif //CLIENT_H_

#ifndef _SERVER_H_
#define _SERVER_H_



#include "socket.h"



#define LOCAL_PROT_1 10001						//本地设置端口1
#define LOCAL_PROT_2 10002						//本地设置端口2
#define LOCAL_PROT_3 10003						//本地设置端口3
#define LOCAL_PROT_4 10004						//本地设置端口4



extern char o_local_ip_addr_1[16];
extern char o_local_ip_addr_2[16];
extern int o_port1_sockfd;
extern int o_port2_sockfd;
extern int o_port3_sockfd;
extern int o_port4_sockfd;
extern int o_port1_accept_sockfd;
extern int o_port2_accept_sockfd;
extern int o_port3_accept_sockfd;
extern int o_port4_accept_sockfd;



/*
 *监听端口1
 */
void tcpServerProt1Task(void);

/*
 *监听端口2
 */
void tcpServerProt2Task(void);

/*
 *监听端口3
 */
void tcpServerProt3Task(void);

/*
 *监听端口4
 */
void tcpServerProt4Task(void);

/*
 *设备状态上报函数
 */
void sendDeviceStatus(void);

/*
 *状态上报任务
 */
void sendStatusTask(void);

/*
 *创建四个服务端任务
 */
void serverStartListen(void);



#endif //_SERVER_H_

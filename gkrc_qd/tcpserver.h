#ifndef __TCP_SERVER_H__
#define __TCP_SERVER_H__

#include <vxWorks.h>     
#include <sockLib.h>     
#include <inetLib.h>  
#include <hostlib.h>
#include <math.h>    
#include "stdioLib.h"     
#include "strLib.h"     
#include "ioLib.h"     
#include "fioLib.h" 


#undef OK
#undef ERROR
#define OK  	0
#define ERROR  -1
#define PORT        8005                /* 服务器端口号 */    

struct tcp {
    int   	num;        		/* 编号 */
    int   	sfd;        		/* 服务器描述符 */
    int   	cfd;        		/* 客户端描述符 */
    short   sport;     	    	/* 端口号 */
    short   fconnect;  	    	/*连接标识，1表示已连接 */
};

/**
 * @ 创建socket套接字
 * @ 成功返回描述符，失败返回ERROR
 */
int create_socket(void);

/**
 * @ 绑定端口号
 * @ sfd:描述符        sport:端口号
 * @ 成功返回OK，失败返回ERROR
 */
int bind_port(int sfd, unsigned short sport);

/**
 * @ 监听客户端
 * @ sfd:描述符        cli_num:允许接入客户端个数
 */
void listen_client(int sfd, unsigned short cli_num);

/**
 * @ 接入客户端连接
 * @ sfd:服务器描述符
 * @ 成功返回客户端描述符
 */
int accept_client(int sfd);

/**
 * @ 接收数据
 * @ sfd:描述符        buf:数据      len:长度
 * @ 成功返回数据长度，失败返回ERROR
 */
int recv_data(struct tcp tcp, signed char *buf, unsigned int len);

/**
 * @ 发送数据
 * @ sfd:描述符        buf:数据      len:长度
 * @ 成功返回OK，失败返回ERROR
 */
int send_data(int cfd, signed char *buf, unsigned int len);

/**
 * @ 关闭tcp服务器
 * @ sfd:服务器描述符
 */
void close_tcp_server(int sfd);

/**
 * @ 关闭tcp客户端
 * @ cfd：客户端描述符
 */
void close_tcp_client(int cfd);

/**
 * @ 创建对象
 * @ p_tcp:类        num：编号      sport:端口号
 */
int new_tcp(struct tcp *p_tcp, int num, unsigned short sport);

#endif

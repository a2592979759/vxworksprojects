#ifndef _XVC_SERVER_H_
#define _XVC_SERVER_H_



#include "stdint.h"



typedef struct
{
	uint32_t length_offset;
	uint32_t tms_offset;
	uint32_t tdi_offset;
	uint32_t tdo_offset;
	uint32_t ctrl_offset;
}jtag_t;

#define XVC_PORT1 3000          // 监听端口1
#define XVC_PORT2 2543          // 监听端口2
#define MAX_CLIENT 5      // 最大支持客户端数
#define BUF_SIZE 1024      // 数据缓冲区大小
#define MAX_FD 65535       // 最大文件描述符值（可根据实际调整）

void xvcServerInit();
void xvcServerTask1();
void xvcServerTask2();
int handle_dataV1(int fd,volatile jtag_t* ptr);



#endif //_XVC_SERVER_H_

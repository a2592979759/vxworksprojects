#include "uart.h"



void uartTest(unsigned int dev)
{
	unsigned char send_data[1024] = {0};
	unsigned char recv_data[1024] = {0};
	unsigned int recv_count = 0;
	unsigned int temp = 0;
	unsigned int time = 2000000;
	unsigned int error_num = 0;
	unsigned int addr_offset = 0;
	char log_data[1024] = {0};
	
	switch(dev)
	{
	case 0: addr_offset = UART_ADDR_OFFSET_0;
		break ;
	case 1: addr_offset = UART_ADDR_OFFSET_1;
		break ;
	case 2: addr_offset = UART_ADDR_OFFSET_2;
		break ;
	case 3: addr_offset = UART_ADDR_OFFSET_3;
		break ;
	case 4: addr_offset = UART_ADDR_OFFSET_4;
		break ;
	case 5: addr_offset = UART_ADDR_OFFSET_5;
		break ;
	case 6: addr_offset = UART_ADDR_OFFSET_6;
		break ;
	default : testLogPrint("uart choose error !",1);
	return ;
	}
	
	for(int i = 0; i < 1024; i++)
	{
		send_data[i] = i;
	}

	/*初始化串口*/
	XUartLite_Initialize(addr_offset);
	if( XUartLite_SelfTest(addr_offset) != 0 )
	{
		memset(log_data,0,1024);
		sprintf(log_data,"XUartLite_SelfTest_%d error !",dev);
		testLogPrint(log_data,1);
		return ;
	}
	
	/*发送数据*/
	for(int i = 0; i < 1 ; i++)
	{
//		myDelay(0.1);
		XUartLite_Send(send_data + i*16,16,addr_offset);//sizeof(send_data)/sizeof(send_data[0])
	}
	
	/*接收数据*/
	while(time)
	{
		temp = XUartLite_Recv(recv_data + recv_count,16-recv_count,addr_offset);
		recv_count = recv_count + temp;
		/*实际收到的字节数*/
		if( recv_count == 16)
		{
			break;
		}
		time--;
	}
	
	for(int i = 0; i < 16; i++)
	{
		if(send_data[i] != recv_data[i])
		{
			error_num++;
//			printf("data%d error: %d\n",i,recv_data[i]);
		}
	}
	
	if(error_num > 0)
	{
		memset(log_data,0,1024);
		sprintf(log_data,"error_num:%d\n recv_count:%d\n uart%d test error!",error_num,recv_count,dev);
		testLogPrint(log_data,1);
	}else
	{
		memset(log_data,0,1024);
		sprintf(log_data,"uart%d test ok!",dev);
		testLogPrint(log_data,1);
	}
}


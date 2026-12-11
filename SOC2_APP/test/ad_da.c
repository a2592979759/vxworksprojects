#include "ad_da.h"



/*
 * ADC数据测试
 */
void testAdcData(void)
{
	int main_FPGA;
	int slave_FPGA;
	int test_number = o_test_number;
	int test_type;
	int test_content;

	main_FPGA = 4;
	slave_FPGA = 0;
	test_type = 0x04;
	test_content = 0x00;
	testLogPrint("ADC通道一测试开始",1);
	testCommandSend(main_FPGA,slave_FPGA,test_number,test_type,test_content);
	/*
	 * 等待接收返回处理
	 */
//	recvAdcDacData();
}

/*
 * ADC/DAC位宽测试
 */
void testAdcDacBit(void)
{
	int main_FPGA;
	int slave_FPGA;
	int test_number = o_test_number;
	int test_type;
	int test_content;
	char log_data[1024] = {0};

	main_FPGA = 0;
	slave_FPGA = 0;
	test_type = 0x04;
	test_content = 0x01;
	memset(log_data,0,1024);
	sprintf(log_data,"%s 位宽测试开始,测试次数：%d",o_test_type_name[test_type-1],test_number);
	testLogPrint(log_data,1);
	testCommandSend(main_FPGA,slave_FPGA,test_number,test_type,test_content);
	/*
	 * 等待接收返回处理
	 */
//	recvAdcDacBit();
}

/*
 * ADC数据测试结果接收处理函数
 */
void recvAdcData(void)
{
	unsigned int recv_data[16400] = {0};
	unsigned char send_buff[1100] = {0};
	unsigned char send_end[16] = "stop";
	short len = 1024;
	
	semTakeTestData();
	
	for(int i = 0; i < 16384; i++)
	{
		recv_data[i] = bramRead(READ_ADC_TEST_DATA + i);
	}
	for(int i = 0; i < 16; i++)
	{
		printf("recv_data:%u\n",recv_data[i]);
	}
	
	for(int i = 0; i < 64; i++)
	{
		memcpy(send_buff, recv_data + i * 256, len);
		
		if(i == 63)
		{
			memcpy(send_buff + len, send_end, 4);
			testLogPrint("ADC通道一测试结束",1);
		}
		
		if(o_port2_accept_sockfd != -1)
		{
			tcpSend(o_port2_accept_sockfd, send_buff, (len + 6));
			myDelay(0.01);
		}else
		{
	//		printf("上位机端口未连接！\n");
		}
	}
}

/*
 * ADC/DAC位宽测试结果接收处理函数
 */
void recvAdcDacBit(void)
{
	unsigned int recv_select = 0;
	unsigned int recv_data = 0;
	char log_data[1024] = {0};
	
	semTakeTestData();
	
	recv_select = bramRead(READ_PL_TEST_RESULT + 86);
	
	if(recv_select & 4)
	{
		recv_data = recv_select & 0x0000FF00;
		recv_data = recv_data >> 8;
		memset(log_data,0,1024);
		sprintf(log_data,"信噪比为：%d",recv_data);
		testLogPrint(log_data,1);
	}else
	{
		testLogPrint("ADC位宽测试异常！",1);
	}
}


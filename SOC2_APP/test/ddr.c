#include "ddr.h"



/*
 * DDR测试
 */
void testDdr(void)
{
	int main_FPGA;
	int slave_FPGA;
	int test_number = o_test_number;
	int test_type;
	int test_content;
	char log_data[1024] = {0};

	main_FPGA = 0;
	slave_FPGA = 0;
	test_type = 0x02;
	test_content = 0x00;
	memset(log_data,0,1024);
	sprintf(log_data,"%s 测试开始,测试次数：%d,开始地址：%x,数据长度：%d",o_test_type_name[test_type-1],test_number,o_test_start_addr,o_test_data_len);
	testLogPrint(log_data,1);
	testCommandSend(main_FPGA,slave_FPGA,test_number,test_type,test_content);
	/*
	 * 等待接收返回处理
	 */
//	recvDdrData();
}

/*
 * DDR测试结果接收处理函数
 */
void recvDdrData(void)
{
	int recv_select = 0;
	int recv_data = 0;
	char log_data[1024] = {0};
	
	semTakeTestData();
	
	recv_select = bramRead(READ_PL_TEST_RESULT + 96);
	
	for(int i = 0; i < 7; i++)
	{
		if((1 << (6 - i)) & recv_select)
		{
			recv_data = bramRead(READ_PL_TEST_RESULT + 89 + i);
			if(i == 1)
			{
				memset(log_data,0,1024);
				sprintf(log_data,"SOC1 PS DDR 正确次数：%d",recv_data);
				testLogPrint(log_data,1);
			}else
			{
				if(i == 0)
				{
					memset(log_data,0,1024);
					sprintf(log_data,"%s 正确次数：%d",o_test_fpga_name[i],recv_data);
					testLogPrint(log_data,1);
				}else
				{
					memset(log_data,0,1024);
					sprintf(log_data,"%s 正确次数：%d",o_test_fpga_name[i - 1],recv_data);
					testLogPrint(log_data,1);
				}
			}
		}else
		{
			if(i == 1)
			{
				memset(log_data,0,1024);
				sprintf(log_data,"SOC1 PS DDR 链路异常");
				testLogPrint(log_data,1);
			}else
			{
				if(i == 0)
				{
					memset(log_data,0,1024);
					sprintf(log_data,"%s 链路异常",o_test_fpga_name[i]);
					testLogPrint(log_data,1);
				}else
				{
					memset(log_data,0,1024);
					sprintf(log_data,"%s 链路异常",o_test_fpga_name[i - 1]);
					testLogPrint(log_data,1);
				}
			}
		}
	}
}

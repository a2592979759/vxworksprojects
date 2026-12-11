#include "sfp.h"



/*
 * 光模块测试
 */
void testSfp(void)
{
	int main_FPGA;
	int slave_FPGA;
	int test_number = o_test_number;
	int test_type;
	int test_content;
	char log_data[1024] = {0};

	main_FPGA = 0;
	slave_FPGA = 0;
	test_type = 0x03;
	test_content = 0x00;
	memset(log_data,0,1024);
	sprintf(log_data,"%s 测试开始,测试次数：%d",o_test_type_name[test_type-1],test_number);
	testLogPrint(log_data,1);
	testCommandSend(main_FPGA,slave_FPGA,test_number,test_type,test_content);
	/*
	 * 等待接收返回处理
	 */
//	recvSfpData();
}

/*
 * SFP测试结果接收处理函数
 */
void recvSfpData(void)
{
	int recv_select = 0;
	int recv_data = 0;
	int recv_sleep = 0;
	float sfp_sleep = 0;
	char log_data[1024] = {0};
	
	semTakeTestData();
	
	recv_select = bramRead(READ_PL_TEST_RESULT + 83);
	
	for(int i = 0; i < 5; i++)
	{
		if((1 << (4 - i)) & recv_select)
		{
			recv_data = bramRead(READ_PL_TEST_RESULT + 78 + i);
			recv_sleep = bramRead(READ_PL_TEST_RESULT + 197 + i);
			sfp_sleep = (1024 * 64) / (5 * (float)recv_sleep);
			memset(log_data,0,1024);
			switch(i)
			{
			case 0:
				sprintf(log_data,"SOC1光模块1  正确次数：%d  通信速率：%.1f",recv_data,sfp_sleep);
				break ;
			case 1:
				sprintf(log_data,"SOC1光模块2  正确次数：%d  通信速率：%.1f",recv_data,sfp_sleep);
				break ;
			case 2:
				sprintf(log_data,"SOC2光模块  正确次数：%d  通信速率：%.1f",recv_data,sfp_sleep);
				break ;
			case 3:
				sprintf(log_data,"FPGA1光模块  正确次数：%d  通信速率：%.1f",recv_data,sfp_sleep);
				break ;
			case 4:
				sprintf(log_data,"FPGA2光模块  正确次数：%d  通信速率：%.1f",recv_data,sfp_sleep);
				break ;
			}
			testLogPrint(log_data,1);
		}else
		{
			switch(i)
			{
			case 0:
				testLogPrint("SOC1光模块1  链路异常",1);
				break ;
			case 1:
				testLogPrint("SOC1光模块2  链路异常",1);
				break ;
			case 2:
				testLogPrint("SOC2光模块  链路异常",1);
				break ;
			case 3:
				testLogPrint("FPGA1光模块  链路异常",1);
				break ;
			case 4:
				testLogPrint("FPGA2光模块  链路异常\n",1);
				break ;
			}
		}
	}
}

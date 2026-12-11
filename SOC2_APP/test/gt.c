#include "gt.h"



/*
 * 先进行SOC2的所有GT链路的测试
 */
void testSOC2GT(void)
{
	int main_FPGA;
	int slave_FPGA;
	int test_number = o_test_number;
	int test_type;
	int test_content;
	char log_data[1024] = {0};
	
	main_FPGA = 0x02;
	test_type = 0x01;
	test_content = 0x00;
	slave_FPGA = 0;
	
	memset(log_data,0,1024);
	sprintf(log_data,"%s %s 测试开始,测试次数：%d",o_test_fpga_name[main_FPGA-1],o_test_type_name[test_type-1],test_number);
	testLogPrint(log_data,1);
	testCommandSend(main_FPGA,slave_FPGA,test_number,test_type,test_content);
	/*
	 * 等待接收返回处理
	 */
//	recvGTData(main_FPGA);
}

/*
 * 进行其他GT链路的测试
 */
void testAllGT(void)
{
	int main_FPGA;
	int slave_FPGA;
	int test_number = o_test_number;
	int test_type;
	int test_content;
	char log_data[1024] = {0};
	
	test_type = 0x01;
	test_content = 0x00;
	slave_FPGA = 0;
	for(int i = 1; i <= 6; i++)
	{
		main_FPGA = i;
		if(i == 2)
		{
			continue ;
		}
		memset(log_data,0,1024);
		sprintf(log_data,"%s %s 测试开始,测试次数：%d",o_test_fpga_name[main_FPGA-1],o_test_type_name[test_type-1],test_number);
		testLogPrint(log_data,1);
		testCommandSend(main_FPGA,slave_FPGA,test_number,test_type,test_content);
		/*
		 * 等待接收返回处理
		 */
//		recvGTData(main_FPGA);
	}
}

/*
 * GT测试结果接收处理函数
 */
void recvGTData(int main_FPGA)
{
	int recv_select = 0;
	int recv_data = 0;
	int recv_sleep = 0;
	float gt_sleep = 0;
	int slave_FPGA;
	char log_data[1024] = {0};
	
	semTakeTestData();
	
	recv_select = bramRead(READ_PL_TEST_RESULT + main_FPGA * 13 - 8);
	
	for(int i = 0; i < 5; i++)
	{
		if((i + 1) < main_FPGA)
		{
			slave_FPGA = (i + 1);
		}else
		{
			slave_FPGA = (i + 2);
		}
		if(slave_FPGA == 2)
		{
			continue;
		}
		if((1 << (4 - i)) & recv_select)
		{
			recv_data = bramRead(READ_PL_TEST_RESULT + i + (main_FPGA - 1) * 13);
			recv_sleep = bramRead(READ_PL_TEST_RESULT + i + (main_FPGA - 1) * 13 + 6);
			gt_sleep = (1024 * 64) / (5 * (float)recv_sleep);
			memset(log_data,0,1024);
			sprintf(log_data,"%s-->%s 正确次数：%d  通信速率：%.1f",o_test_fpga_name[main_FPGA-1],
					o_test_fpga_name[slave_FPGA-1],recv_data,gt_sleep);
			testLogPrint(log_data,1);
		}else
		{
			memset(log_data,0,1024);
			sprintf(log_data,"%s-->%s 链路异常",o_test_fpga_name[main_FPGA-1],o_test_fpga_name[slave_FPGA-1]);
			testLogPrint(log_data,1);
		}
	}
}



#include "lvds.h"



/*
 * LVDS测试
 */
void testLvds(void)
{
	int main_FPGA;
	int slave_FPGA;
	int test_number = o_test_number;
	int test_type;
	int test_content;
	char log_data[1024] = {0};

	test_type = 0x06;
	test_content = 0x00;
	slave_FPGA = 0;
	for(int i = 1; i <= 6; i++)
	{
		main_FPGA = i;
		memset(log_data,0,1024);
		sprintf(log_data,"%s %s 测试开始,测试次数：%d",o_test_fpga_name[main_FPGA-1],o_test_type_name[test_type-1],test_number);
		testLogPrint(log_data,1);
		testCommandSend(main_FPGA,slave_FPGA,test_number,test_type,test_content);
		/*
		 * 等待接收返回处理
		 */
//		recvLvdsData(main_FPGA);
	}
}

/*
 * LVDS测试结果接收处理函数
 */
void recvLvdsData(int main_FPGA)
{
	int recv_select = 0;
	int recv_data = 0;
	int slave_FPGA;
	char log_data[1024] = {0};
	
	semTakeTestData();
	
	recv_select = bramRead(READ_PL_TEST_RESULT + 147 + main_FPGA * 8 - 3);
	
	for(int i = 0; i < 5; i++)
	{
		if((i + 1) < main_FPGA)
		{
			slave_FPGA = (i + 1);
		}else
		{
			slave_FPGA = (i + 2);
		}
		if((1 << (4 - i)) & recv_select)
		{
			recv_data = bramRead(READ_PL_TEST_RESULT + 147 + i + (main_FPGA - 1) * 8);
			memset(log_data,0,1024);
			sprintf(log_data,"%s-->%s 正确次数：%d",o_test_fpga_name[main_FPGA-1],o_test_fpga_name[slave_FPGA-1],recv_data);
			testLogPrint(log_data,1);
		}else
		{
			memset(log_data,0,1024);
			sprintf(log_data,"%s-->%s 链路异常",o_test_fpga_name[main_FPGA-1],o_test_fpga_name[slave_FPGA-1]);
			testLogPrint(log_data,1);
		}
	}
}

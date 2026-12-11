#include "flash.h"



void flashTest(void)
{
	int i = 0;
	int error_num = 0;
	int test_addr = 16*1024*1024;
	int test_size = 32;
	char write_data[1024] = {0};
	char read_data[1024] = {0};
	char log_data[1024] = {0};
	
	for(i = 0; i < test_size; i++)
	{
		write_data[i] = i + 1;
	}
	
	sysFlashSet(write_data, test_size, test_addr);
	myDelay(1);
	sysFlashGet(read_data, test_size, test_addr);
	
	for(i = 0; i < test_size; i++)
	{
		if(write_data[i] != read_data[i])
		{
			error_num++;
//			printf("data%d error: %d\n",i,read_data[i]);
		}
	}
	
	if(error_num > 0)
	{
		memset(log_data,0,1024);
		sprintf(log_data,"flash test error!  error_num:%d",error_num);
		testLogPrint(log_data,1);
	}else
	{
		testLogPrint("flash test ok!",1);
	}
}

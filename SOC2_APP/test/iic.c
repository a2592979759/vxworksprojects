#include "iic.h"



void testIicEeprom(void)
{
	int i = 0;
	int error_num = 0;
	int test_addr = 0x0;
	int test_size = 16;
	unsigned char write_data[1024] = {0};
	unsigned char read_data[1024] = {0};
	char log_data[1024] = {0};
	
	for(i = 0; i < test_size; i++)
	{
		write_data[i] = i + 1;
	}
	
	EepromWriteByte(test_addr, write_data, test_size);
	myDelay(1);
	EepromReadByte(test_addr, read_data, test_size);
	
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
		sprintf(log_data,"eeprom test error!  error_num:%d",error_num);
		testLogPrint(log_data,1);
	}else
	{
		testLogPrint("eeprom test ok!",1);
	}
}

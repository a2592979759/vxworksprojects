#include "mac.h"



/*
 * 测试指令发送函数，将测试指令打包写入bram
 */
void testCommandSend(unsigned int main_FPGA,unsigned int slave_FPGA,unsigned int test_number,unsigned int test_type,unsigned int test_content)
{
	struct send_test_command send_command;
	unsigned int send_data[16] = {0};
	send_command.head = 0xAAFF0000;
	send_command.main_FPGA = main_FPGA;
	send_command.slave_FPGA = slave_FPGA;
	send_command.test_number = test_number;
	send_command.test_type = test_type;
	send_command.test_content = test_content;
	send_command.start_addr = o_test_start_addr;
	send_command.data_len = o_test_data_len;
	
	memcpy(send_data,&send_command,sizeof(struct send_test_command));
	
	for(unsigned int i = 0; i < 4; i++)
	{
		bramWrite(WRITE_PL_COMMAND + i,send_data[i]);
//		printf("send_data%d:%x\n",i,send_data[i]);
	}

	/*
	 * 等待接收返回处理
	 */
	
	switch(test_type)
	{
	case 1:
		recvGTData(main_FPGA);
		break;
	case 2:
		recvDdrData();
		break;
	case 3:
		recvSfpData();
		break;
	case 4:
		if(test_content == 0)
		{
			recvAdcData();
		}else
		{
			recvAdcData();
		}
		break;
	case 5:
		recvGpioData(main_FPGA);
		break;
	case 6:
		recvLvdsData(main_FPGA);
		break;
    default:
        break;
	}
}

/*
 * 测试结果接收函数
 */
void testDataRecv(void)
{
	int recv_data = 0;
	
	semTakeTestData();
	
	recv_data = bramRead(0);
}

/*
 * 全部按顺序测试一次
 */
void allTestCommand(void)
{
	testLogPrint("本次整体测试开始!",1);
	/*
	 * 先进行SOC2的GT链路的测试
	 */
	testSOC2GT();
	
	/*
	 * 进行其他GT链路的测试
	 */
	testAllGT();
	
	/*
	 * DDR测试
	 */
	testDdr();
	
	/*
	 * 光模块测试
	 */
	testSfp();
	
	/*
	 * GPIO测试
	 */
	testGpio();
	
	/*
	 * LVDS测试
	 */
	testLvds();
	
	/*
	 * flash测试
	 */
	flashTest();
	
	myDelay(2);
	testLogPrint("本次整体测试结束!",1);
}

/*
 * 读取PL上报状态任务
 */
void readStatusTask(void)
{
	unsigned int recv_data[256] = {0};
	char log_data[1024] = {0};
	
	while(1)
	{
		myDelay(2);
		for(int i = 0; i < (sizeof(struct recv_status_data) / 4); i++)
		{
			recv_data[i] = bramRead(READ_PL_STATE + i);
		}
		memcpy(&o_status_data,recv_data,sizeof(struct recv_status_data));
		o_device_status.power_detection = (float)o_status_data.core_power * 0.01;
		o_device_status.current_detection = (float)o_status_data.core_current * 1.25 * 0.001;
		o_device_status.voltage_detection = (float)o_status_data.core_voltage * 1.25 * 0.001;
		o_device_status.cavity_temp_detection = (float)o_status_data.cavity_temp / 16 * 503.975 / 4096 - 273.15;
		o_device_status.soc2_dac_temp = o_status_data.soc2_dac_temp & 0xFF;
		o_device_status.soc2_ldo_temp = o_status_data.soc2_ldo_temp & 0xFF;
		o_device_status.fpga1_temp = (float)o_status_data.fpga1_temp / 16 * 503.975 / 4096 - 273.15;
		o_device_status.fpga2_temp = (float)o_status_data.fpga2_temp / 16 * 503.975 / 4096 - 273.15;
		o_device_status.fpga3_temp = (float)o_status_data.fpga3_temp * 503.975 / 4096 - 273.15;
		o_device_status.fpga4_temp = (float)o_status_data.fpga4_temp * 503.975 / 4096 - 273.15;
		o_device_status.soc1_temp = (float)o_status_data.soc1_temp / 16 * 503.975 / 4096 - 273.15;
		o_device_status.soc2_temp = (float)o_status_data.soc2_temp / 16 * 503.975 / 4096 - 273.15;
		o_device_status.ADC_temp = (float)o_status_data.ADC_temp / 16 * 503.975 / 4096 - 273.15;
		o_device_status.DAC_temp = (float)o_status_data.DAC_temp / 16 * 503.975 / 4096 - 273.15;
		o_device_status.ADC_link = o_status_data.ADC_link;
		o_device_status.DAC_link = o_status_data.DAC_link;
		o_device_status.SFP1_link = o_status_data.sfp_status.soc1_sfp1_link;
		o_device_status.SFP2_link = o_status_data.sfp_status.soc1_sfp2_link;
		o_device_status.SFP3_link = o_status_data.sfp_status.soc2_sfp_link;
		o_device_status.SFP4_link = o_status_data.sfp_status.fpga1_sfp_link;
		o_device_status.SFP5_link = o_status_data.sfp_status.fpga2_sfp_link;
		
		if(o_device_status.ethernet2_link != 0x01)
		{
			continue;
		}
		
		testLogPrint("#############################################",o_test_status_print);
		testLogPrint("##################周期状态##################",o_test_status_print);
		testLogPrint("#############################################",o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"soc1 system mem usage : %d%%",o_device_status.soc1_memory_footprint);
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"soc1 system disk usage : %d%%",o_device_status.soc1_disk_footprint);
		testLogPrint(log_data,o_test_status_print);
		memUtilization();
		diskUtilization();
		
		memset(log_data,0,1024);
		sprintf(log_data,"F1光模块电压:%.2f V",((float)(o_status_data.f1_sfp_voltage & 0xFFFF) * 0.001));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"F1光模块温度:%d ℃",((o_status_data.f1_sfp_temp & 0xFF00) >> 8));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"F2光模块电压:%.2f V",((float)(o_status_data.f1_sfp_voltage & 0xFFFF) * 0.001));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"F2光模块温度:%d ℃",((o_status_data.f2_sfp_temp & 0xFF00) >> 8));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"级联光模块电压:%.2f V",((float)(o_status_data.cascade_sfp_voltage & 0xFFFF) * 0.001 * 0.1));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"级联光模块温度:%d ℃",((o_status_data.cascade_sfp_temp & 0xFF00) >> 8));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"预留光模块电压:%.2f V",((float)(o_status_data.res_sfp_voltage & 0xFFFF) * 0.001 * 0.1));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"预留光模块温度:%d ℃",((o_status_data.res_sfp_temp & 0xFF00) >> 8));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"业务光模块电压:%.2f V",((float)(o_status_data.service_sfp_voltage & 0xFFFF) * 0.001 * 0.1));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"业务光模块温度:%d ℃",((o_status_data.service_sfp_temp & 0xFF00) >> 8));
		testLogPrint(log_data,o_test_status_print);

		memset(log_data,0,1024);
		sprintf(log_data,"f1 1.8v 电压:%.2f V",((float)o_status_data.f1_1_8v / 4096 * 3));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"s1 1.0v 电压:%.2f V",((float)o_status_data.s1_1_0v / 4096 * 2));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"3.3v 电压:%.2f V",((float)o_status_data.v3_3 / 4096 * 5.3));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"f1 1.5v 电压:%.2f V",((float)o_status_data.f1_1_5v / 4096 * 2));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"f4 1.0v 电压:%.2f V",((float)o_status_data.f4_1_0v / 4096 * 2));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"soc 1.2v 电压:%.2f V",((float)o_status_data.s_1_2v / 4096 * 2));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"f1 1.0v 电压:%.2f V",((float)o_status_data.f1_1_0v / 4096 * 2));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"f1 gt 1.8v 电压:%.2f V",((float)o_status_data.f1_gt_1_0v / 4096 * 2));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"da 1.0v 电压:%.2f V",((float)o_status_data.da_1_0v / 4096 * 2));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"zj 1.3v 电压:%.2f V",((float)o_status_data.zj_1_3v / 4096 * 2));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"ad 1.9v 电压:%.2f V",((float)o_status_data.ad_1_9v / 4096 * 2));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"sz 5v 电压:%.2f V",((float)o_status_data.sz_5v / 4096 * 6.6));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"zj 3.5v 电压:%.2f V",((float)o_status_data.zj_3_5v / 4096 * 5.3));
		testLogPrint(log_data,o_test_status_print);

		memset(log_data,0,1024);
		sprintf(log_data,"temp_4650_a温度:%d ℃",((float)o_status_data.temp_4650_a * (-500) * 2 + 325));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"temp_4650_b温度:%d ℃",((float)o_status_data.temp_4650_b * (-500) * 2 + 325));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"temp_4650_c温度:%d ℃",((float)o_status_data.temp_4650_c * (-500) * 2 + 325));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"temp_4650_d温度:%d ℃",((float)o_status_data.temp_4650_d * (-500) * 2 + 325));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"temp_4650_a温度:%d ℃",((float)o_status_data.temp_4644_a * (-500) * 2 + 325));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"temp_4644_b温度:%d ℃",((float)o_status_data.temp_4644_b * (-500) * 2 + 325));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"temp_4644_c温度:%d ℃",((float)o_status_data.temp_4644_c * (-500) * 2 + 325));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"temp_4644_d温度:%d ℃",((float)o_status_data.temp_4644_d * (-500) * 2 + 325));
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"temp_4644_e温度:%d ℃",((float)o_status_data.temp_4644_e * (-500) * 2 + 325));
		testLogPrint(log_data,o_test_status_print);
		testLogPrint("#############################################\n",o_test_status_print);
	}
}

/*
 * 读取PL上报状态
 */
void getPLStatus(void)
{
	int ret;
	pthread_t pthread;
	
	sys_int_init();
	int_config((unsigned int)61, semGiveTestData, 0x03, (unsigned char)120,1);
	ret = intConnect(INUM_TO_IVEC(IVEC_TO_INUM(61)), semGiveTestData, 0);
	if(ret == ERROR)
	{
		logMsg("interrupt handler cannot be built\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	ret = intEnable(IVEC_TO_INUM(61));
	if(ret == ERROR)
	{
		logMsg("interrupt intEnable error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	
	ret = taskConcurrency((char *)"PLStatus",&pthread,(void *)readStatusTask);
	if (ret == TASK_ID_ERROR)
	{
		printf("readStatusTask error\n");
	}
	ret = taskConcurrency((char *)"hostDataRecv",&pthread,(void *)hostDataRecvTask);
	if (ret == TASK_ID_ERROR)
	{
		printf("hostDataRecvTask error\n");
	}
}

/*
 * 接收上位机阈值设置数据函数
 */
void hostDataRecvTask(void)
{
	unsigned char type = 0;
	unsigned int val = 0;
	char recv_data[16] = {0};
	
	while(1)
	{
		msgQReceive(hostDataRecvMsgQ, recv_data, 1024, WAIT_FOREVER);

		memcpy(&type,recv_data,1);
		memcpy(&val,recv_data + 1,4);
		
//		printf("type:%d val:%d\n",type,val);
		
		switch(type)
		{
		case 0:o_threshold_data.fpga1_temp_threshold = (float)val/10;
			break ;
		case 1:o_threshold_data.fpga2_temp_threshold = (float)val/10;
			break ;
		case 2:o_threshold_data.fpga3_temp_threshold = (float)val/10;
			break ;
		case 3:o_threshold_data.fpga4_temp_threshold = (float)val/10;
			break ;
		case 4:o_threshold_data.soc1_temp_threshold = (float)val/10;
			break ;
		case 5:o_threshold_data.soc2_temp_threshold = (float)val/10;
			break ;
		case 6:o_threshold_data.ADC_temp_threshold = (float)val/10;
			break ;
		case 7:o_threshold_data.DAC_temp_threshold = (float)val/10;
			break ;
		case 8:o_threshold_data.cavity_temp_threshold = (float)val/10;
			break ;
		case 9:o_threshold_data.soc1_memory_footprint_threshold = val;
			break ;
		case 10:o_threshold_data.soc1_cpu_footprint_threshold = val;
			break ;
		case 11:o_threshold_data.soc1_disk_footprint_threshold = val;
			break ;
		case 12:o_threshold_data.soc2_memory_footprint_threshold = val;
			break ;
		case 13:o_threshold_data.soc2_cpu_footprint_threshold = val;
			break ;
		case 14:o_threshold_data.soc2_disk_footprint_threshold = val;
			break ;
		case 15:o_threshold_data.fan1_speed_threshold = val;
			break ;
		case 16:o_threshold_data.fan2_speed_threshold = val;
			break ;
		case 17:o_threshold_data.fan3_speed_threshold = val;
			break ;
		case 18:o_threshold_data.fan4_speed_threshold = val;
			break ;
		case 19:o_threshold_data.soc2_dac_temp_threshold = (float)val/10;
			break ;
		case 20:o_threshold_data.soc2_ldo_temp_threshold = (float)val/10;
			break ;
		case 21:testAdcData();
			break ;
		}
	}
}

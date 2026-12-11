#include "globals.h"



struct device_status o_device_status;		//保存统计各个状态（上位机用）
struct recv_status_data o_status_data;		//保存统计各个状态（PL上报）
struct threshold_set o_threshold_data;		//保存设置的阈值数据
unsigned int o_test_number = 10;			//测试次数
unsigned int o_test_start_addr = 0;			//测试地址
unsigned int o_test_data_len = 1024;		//测试长度
char o_test_fpga_name[6][16] = {"SOC1","SOC2","FPGA1","FPGA2","FPGA3","FPGA4"};
char o_test_type_name[6][16] = {"GTH/GT","DDR","SFP","ADC/DAC","GPIO","LVDS"};
char o_status_type[3][16] = {"OK","ABNORMAL","ERROR"};
int o_cpu_utilization_get = 0;				//CPU占用获取
int o_mem_utilization_get = 0;				//内存占用获取
int o_disk_utilization_get = 0;				//硬盘占用获取
int o_test_status_print = 0;				//部分测试状态打印输出
struct time_format o_save_time_format;		//保存时间信息



void getVersion(void)
{
	getAppVersion();
	getFPGAVersion("/mmc0:0/TX064_S2_TOP.bit");
}



int main()
{
	testLogPrint("SOC2_APP START !!!",1);
	myDelay(1);
	pl_config_bit("/mmc0:0/TX064_S2_TOP.bit");//加载Z7bit
	initializeSysyem();//初始化系统配置
	getVersion();//获取软件版本信息
	serverStartListen();//创建TCP服务端
	getPLStatus();//读取PL状态上报
	cpuUtilization();//CPU占用率计算
	
//	allTestCommand();//顺序测试
    
    while(1)
    {
    	myDelay(5);
    }
	return 0;
}

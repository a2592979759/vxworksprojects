#ifndef _GLOBALS_H_
#define _GLOBALS_H_



#include <stdio.h>
#include <types.h>
#include <string.h>
#include <semLib.h>
#include <net/if.h>
#include <spyLib.h>
#include <usrLib.h>
#include <intLib.h>
#include <logLib.h>
#include <msgQLib.h>
#include <taskLib.h>
#include <vxWorks.h>
#include <arpa/inet.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <private/spyLibP.h>
#include <base/b_pthread_t.h>
#include <drv/mem/flashDev.h>
#include <drv/timer/timerDev.h>

#include "tcp/socket.h"
#include "test/ad_da.h"
#include "test/flash.h"
#include "test/uart.h"
#include "test/lvds.h"
#include "test/gpio.h"
#include "emio_gpio.h"
#include "test/iic.h"
#include "test/ddr.h"
#include "test/sfp.h"
#include "test/soc.h"
#include "uartlite.h"
#include "test/gt.h"
#include "testlog.h"
#include "version.h"
#include "system.h"
#include "bram.h"
#include "mac.h"
#include "crc.h"



extern struct device_status o_device_status;
extern struct recv_status_data o_status_data;
extern struct threshold_set o_threshold_data;
extern unsigned int o_test_number;
extern unsigned int o_test_start_addr;
extern unsigned int o_test_data_len;
extern char o_test_fpga_name[6][16];
extern char o_test_type_name[6][16];
extern char o_status_type[3][16];
extern int o_cpu_utilization_get;
extern int o_mem_utilization_get;
extern int o_disk_utilization_get;
extern int o_test_status_print;
extern struct time_format o_save_time_format;



struct device_status{
    float power_detection;                      //功率检测
    float current_detection;                    //电流检测
    float voltage_detection;                    //电压检测
    float cavity_temp_detection;                //腔体温度 -> 电源温度
	float soc2_dac_temp;						//soc2 dac周围温度
	float soc2_ldo_temp;						//soc2 ldo周围温度
    float fpga1_temp;                           //FPGA1温度
    float fpga2_temp;                           //FPGA2温度
    float fpga3_temp;                           //FPGA3温度
    float fpga4_temp;                           //FPGA4温度
    float soc1_temp;                            //SOC1温度
    float soc2_temp;                            //SOC2温度
    float ADC_temp;                             //ADC温度
    float DAC_temp;                             //DAC温度
    unsigned char soc1_memory_footprint;        //SOC1内存占用率
    unsigned char soc1_cpu_footprint;           //SOC1CPU占用率
    unsigned char soc1_disk_footprint;          //SOC1磁盘占用率
    unsigned char soc2_memory_footprint;        //SOC2内存占用率
    unsigned char soc2_cpu_footprint;           //SOC2CPU占用率
    unsigned char soc2_disk_footprint;          //SOC2磁盘占用率
    unsigned char fan1_speed;                   //风扇1转速
    unsigned char fan2_speed;                   //风扇2转速
    unsigned char fan3_speed;                   //风扇3转速
    unsigned char fan4_speed;                   //风扇4转速
    char ADC_link;                              //ADC连接状态
    char DAC_link;                              //DAC连接状态
    char SFP1_link;                             //光模块1连接状态
    char SFP2_link;                             //光模块2连接状态
    char SFP3_link;                             //光模块3连接状态
    char SFP4_link;                             //光模块4连接状态
    char SFP5_link;                             //光模块5连接状态
    char ethernet1_link;                        //网口1连接状态
    char ethernet2_link;                        //网口2连接状态
    char ethernet3_link;                        //网口3连接状态
};//设备状态数据

struct alarm_data{
    unsigned char type;     			//报警类型
    unsigned char state;    			//报警状态，低于阈值为0x00，高于阈值为0x01，失效状态为0x00，正常状态为0x01
    unsigned char value;    			//报警数值
};//设备报警数据

struct send_test_command{
	unsigned int head;					//数据头
	unsigned int test_content	:4;		//测试内容
	unsigned int test_type		:4;		//测试类型
	unsigned int test_number	:16;	//测试次数
	unsigned int slave_FPGA		:4;		//从FPGA
	unsigned int main_FPGA		:4;		//主FPGA
	unsigned int start_addr;			//起始地址
	unsigned int data_len;				//数据长度
};//PS下发测试指令

struct gt_link_status{
	unsigned int res			:22;
	unsigned int link_5			:2;
	unsigned int link_4			:2;
	unsigned int link_3			:2;
	unsigned int link_2			:2;
	unsigned int link_1			:2;
};//GTH/GT链接状态

struct sfp_link_status{
	unsigned int res			:22;
	unsigned int fpga2_sfp_link	:2;
	unsigned int fpga1_sfp_link	:2;
	unsigned int soc2_sfp_link	:2;
	unsigned int soc1_sfp2_link	:2;
	unsigned int soc1_sfp1_link	:2;
};//光模块链接状态

struct adc_dac_config_status{
	unsigned int res_2			:12;
	unsigned int dac_mode		:2;
	unsigned int dac_status		:2;
	unsigned int res_1			:12;
	unsigned int adc_mode		:2;
	unsigned int adc_status		:2;
};//ADC/DAC配置状态

struct recv_status_data{
	struct gt_link_status soc1_gt_status;
	struct gt_link_status soc2_gt_status;
	struct gt_link_status fpga1_gt_status;
	struct gt_link_status fpga2_gt_status;
	struct gt_link_status fpga3_gt_status;
	struct gt_link_status fpga4_gt_status;
	struct sfp_link_status sfp_status;
	struct adc_dac_config_status adc_dac_status;
	unsigned int soc1_temp;						//soc1芯片温度
	unsigned int soc2_temp;						//soc2芯片温度
	unsigned int fpga1_temp;					//fpga1芯片温度
	unsigned int fpga2_temp;					//fpga2芯片温度
	unsigned int fpga3_temp;					//fpga3芯片温度
	unsigned int fpga4_temp;					//fpga4芯片温度
	unsigned int cavity_temp;					//腔体温度
	unsigned int ADC_temp;						//ADC温度
	unsigned int DAC_temp;						//DAC温度
	unsigned int ADC_link;						//ADC link状态
	unsigned int DAC_link;						//DAC link状态
	unsigned int soc1_sfp1_link;				//soc1光模块1 link状态
	unsigned int soc1_sfp2_link;				//soc1光模块2 link状态
	unsigned int soc2_sfp_link;					//soc2光模块1 link状态
	unsigned int fpga1_sfp_link;				//fpga1光模块 link状态
	unsigned int fpga2_sfp_link;				//fpga2光模块 link状态
	unsigned int core_power;					//核心功率数据
	unsigned int core_current;					//核心电流数据
	unsigned int core_voltage;					//核心电压数据
	unsigned int soc2_dac_temp;					//soc2 dac周围温度
	unsigned int soc2_ldo_temp;					//soc2 ldo周围温度
	unsigned int f1_sfp_voltage;				//F1光模块电压
	unsigned int f1_sfp_temp;					//F1光模块温度
	unsigned int f1_sfp_reg;					//F1光模块寄存器
	unsigned int f2_sfp_voltage;				//F2光模块电压
	unsigned int f2_sfp_temp;					//F2光模块温度
	unsigned int f2_sfp_reg;					//F2光模块寄存器
	unsigned int cascade_sfp_voltage;			//级联光模块电压
	unsigned int cascade_sfp_temp;				//级联光模块温度
	unsigned int cascade_sfp_alarm;				//级联光模块Alarm
	unsigned int cascade_sfp_warning;			//级联光模块Warning
	unsigned int res_sfp_voltage;				//预留光模块电压
	unsigned int res_sfp_temp;					//预留光模块温度
	unsigned int res_sfp_alarm;					//预留光模块Alarm
	unsigned int res_sfp_warning;				//预留光模块Warning
	unsigned int service_sfp_voltage;			//业务光模块电压
	unsigned int service_sfp_temp;				//业务光模块温度
	unsigned int service_sfp_alarm;				//业务光模块Alarm
	unsigned int service_sfp_warning;			//业务光模块Warning
	unsigned int status_indicator_1;			//pl状态指示1
	unsigned int status_indicator_2;			//pl状态指示2
	unsigned int f1_1_8v;
	unsigned int s1_1_0v;
	unsigned int v3_3;
	unsigned int f1_1_5v;
	unsigned int f4_1_0v;
	unsigned int s_1_2v;
	unsigned int f1_1_0v;
	unsigned int f1_gt_1_0v;
	unsigned int temp_4644_c;
	unsigned int temp_4650_a;
	unsigned int da_1_0v;
	unsigned int zj_1_3v;
	unsigned int temp_4650_c;
	unsigned int temp_4650_d;
	unsigned int temp_4644_b;
	unsigned int temp_4644_d;
	unsigned int ad_1_9v;
	unsigned int sz_5v;
	unsigned int zj_3_5v;
	unsigned int temp_4650_b;
	unsigned int temp_4644_a;
	unsigned int temp_4644_e;
};//PL上报状态信息



struct threshold_set{
	float soc2_dac_temp_threshold;				//soc2 dac温度阈值
	float soc2_ldo_temp_threshold;				//soc2 ldo温度阈值
	float fpga1_temp_threshold;					//fpga1温度阈值
	float fpga2_temp_threshold;					//fpga2温度阈值
	float fpga3_temp_threshold;					//fpga3温度阈值
	float fpga4_temp_threshold;					//fpga4温度阈值
	float soc1_temp_threshold;					//soc1温度阈值
	float soc2_temp_threshold;					//soc2温度阈值
	float ADC_temp_threshold;					//ADC温度阈值
	float DAC_temp_threshold;					//DAC温度阈值
	float cavity_temp_threshold;				//腔体温度阈值
	int soc1_memory_footprint_threshold;		//soc1内存占用阈值
	int soc1_cpu_footprint_threshold;			//soc1cpu占用阈值
	int soc1_disk_footprint_threshold;			//soc1硬盘占用阈值
	int soc2_memory_footprint_threshold;		//soc2内存占用阈值
	int soc2_cpu_footprint_threshold;			//soc2cpu占用阈值
	int soc2_disk_footprint_threshold;			//soc2硬盘占用阈值
	int fan1_speed_threshold;					//风扇1转速阈值
	int fan2_speed_threshold;					//风扇2转速阈值
	int fan3_speed_threshold;					//风扇3转速阈值
	int fan4_speed_threshold;					//风扇4转速阈值
};//阈值设置

struct time_format{
	unsigned char sec;		//秒
	unsigned char min;		//分
	unsigned char hr;		//时
	unsigned char day;		//星期
	unsigned char date;		//日
	unsigned char mon;		//月
	unsigned char year;		//年
	unsigned char res;		//预留
};//时间格式



#endif // _GLOBALS_H_

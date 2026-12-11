#include "soc.h"



/*
 * CPU占用率计算函数
 */
void cpuUtilization(void)
{
	spyLibInit(100);
	spyCommon(5,100,(FUNCPTR)spyCallback);
}

/*
 * CPU占用率回调函数
 */
void spyCallback(const char *fmt, ...)
{
	char buffer[256];
	va_list args;
	char log_data[1024] = {0};
	
	va_start(args,fmt);
	vsprintf(buffer,fmt,args);//将数据储存到buffer
	va_end(args);
	
	if((strstr(buffer,"TOTAL") != NULL) && (strstr(buffer,"%") != NULL))//判断本次数据内是否含有TOTAL和%，有则是需要的数据
	{
		int idle_percent;
		sscanf(buffer,"TOTAL %d%%",&idle_percent);//将里面的数单独读取出来
		int cpu_usage = 100 - idle_percent;
		
		if(o_cpu_utilization_get > 0)
		{
			o_cpu_utilization_get--;
			memset(log_data,0,1024);
			sprintf(log_data,"soc2 system cpu usage : %d%%",cpu_usage);
			testLogPrint(log_data,1);
		}
		o_device_status.soc2_cpu_footprint = cpu_usage;
	}
}

/*
 * 内存占用率计算函数
 */
void memUtilization(void)
{
	MEM_PART_STATS stats;
	char log_data[1024] = {0};
	
	memInfoGet(&stats);//获取内存信息保存到结构体中
//	printf("%d\n",stats.numBytesAlloc);
//	printf("%d\n",stats.numBytesFree);
	int mem_usage = (stats.numBytesAlloc * 100)/(stats.numBytesAlloc + stats.numBytesFree);//计算已使用容量，（已使用*100）/（已使用+未分配）%
	
	if(mem_usage == 0 && stats.numBytesAlloc > 0)
	{
		mem_usage = 1;
	}

//	if(o_mem_utilization_get > 0)
//	{
//		o_mem_utilization_get--;
		memset(log_data,0,1024);
		sprintf(log_data,"soc2 system mem usage : %d%%",mem_usage);
		testLogPrint(log_data,o_test_status_print);
//	}
	o_device_status.soc2_memory_footprint = mem_usage;
}

/*
 * 磁盘占用率计算函数
 */
void diskUtilization(void)
{
	unsigned long long size;
	struct statfs disk_buff;
	char log_data[1024] = {0};
	
	statfs("/mmc0:0",&disk_buff);//获取磁盘信息
	
	unsigned long long total_blocks = disk_buff.f_blocks;
	unsigned long long free_blocks = disk_buff.f_bfree;
	
	int disk_usage = ((total_blocks - free_blocks) * 100)/total_blocks;
	size = total_blocks * disk_buff.f_bsize;
	
	if(disk_usage == 0 && (total_blocks - free_blocks) > 0)
	{
		disk_usage = 1;
	}
	
//	if(o_disk_utilization_get > 0)
//	{
//		o_disk_utilization_get--;
		memset(log_data,0,1024);
		sprintf(log_data,"soc2 system disk size : %lld%",size);
		testLogPrint(log_data,o_test_status_print);
		memset(log_data,0,1024);
		sprintf(log_data,"soc2 system disk usage : %d%%",disk_usage);
		testLogPrint(log_data,o_test_status_print);
//	}
	o_device_status.soc2_disk_footprint = disk_usage;
}

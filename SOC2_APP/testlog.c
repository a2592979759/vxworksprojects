#include "testlog.h"



/*
 * 创建并将字符串输出到日志文件
 */
void testLogPrint(const char *write_data, int dev)
{
	FILE *fp;
	FILE *fp_temporary;
	int i;
	int file_size;//文件大小
	const int file_size_max = 16777216;//文件最大大小
	const int file_size_reserve = 8388608;//文件保留大小
	char write_buf[2048] = {0};
	unsigned char reserve_buf[8192] = {0};
	char log_file_name[256] = {0};
	char temporary_log_file_name[256] = {0};
	
	memset(write_buf,0,2048);
	
	sprintf(write_buf,"20%d/%d/%d %d:%d:%d# %s",o_save_time_format.year,o_save_time_format.mon,o_save_time_format.date,o_save_time_format.hr,o_save_time_format.min,o_save_time_format.sec,write_data);
	sprintf(log_file_name,"/mmc0:0/log/log_20%d_%d_%d.txt",o_save_time_format.year,o_save_time_format.mon,o_save_time_format.date);
	sprintf(temporary_log_file_name,"/mmc0:0/log/temporary_log_20%d_%d_%d.txt",o_save_time_format.year,o_save_time_format.mon,o_save_time_format.date);
	
	semTake(semPrintMutualExclusion, WAIT_FOREVER);
	
	if(dev == 1)
	{
		printf("%s\n",write_buf);
	}
	
	fp = fopen(log_file_name,"a+");//追加写入，无文件则创建
	if(fp == NULL)
	{
		printf("日志文件打开失败\n");
		semGive(semPrintMutualExclusion);
		return;
	}
	fprintf(fp,"%s\n",write_buf);
	fclose(fp);
	
//	myDelay(1);
	
	/*
	 * 检查文件实际大小是否超出最大大小，若超出则删除保留大小前面的所有数据
	 */
	fp = fopen(log_file_name,"r+");//读打开日志文件
	if(fp == NULL)
	{
		printf("日志文件打开失败\n");
		semGive(semPrintMutualExclusion);
		return;
	}
	fseek(fp,0,SEEK_END);//光标移动到文件末尾
	file_size = ftell(fp);
	if(file_size > file_size_max)
	{
		fp_temporary = fopen(TEMPORARY_LOGFILENAME,"w+");//写打开临时日志文件
		if(fp == NULL)
		{
			printf("临时日志文件打开失败\n");
			semGive(semPrintMutualExclusion);
			return;
		}
		fseek(fp,file_size - file_size_reserve,SEEK_SET);//光标移动到要删除的数据后，要保留的数据前
		for(i = 0; i < file_size_reserve ; i += 4096)
		{
			if((file_size_reserve - i) > 4096)
			{
				fread(reserve_buf,1,4096,fp);
				fwrite(reserve_buf,1,4096,fp_temporary);
			}else
			{
				fread(reserve_buf,1,(file_size_reserve - i),fp);
				fwrite(reserve_buf,1,(file_size_reserve - i),fp_temporary);
			}
		}
		if(remove(log_file_name) != 0)//删除原文件
		{
			printf("删除原文件失败\n");
		}
		if(rename(TEMPORARY_LOGFILENAME,log_file_name) != 0)//用临时日志文件替代原文件
		{
			printf("重命名文件失败\n");
		}
		fclose(fp_temporary);
	}
	fclose(fp);
	semGive(semPrintMutualExclusion);
}

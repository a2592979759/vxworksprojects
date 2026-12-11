#include "version.h"



/*
 *获取PS——APP的时间信息
 */
void getAppVersion(void)
{
	int i;
	char compile_data[20];
	char compile_time[20];
	char str_month[4];
	const char *months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug","Sep", "Oct", "Nov", "Dec"};
	int year,month_dec,day,hour,minutes,seconds;
	char log_data[1024] = {0};

	sprintf(compile_data,"%s",__DATE__);//获取文件日期
	sprintf(compile_time,"%s",__TIME__);//获取文件时间

	sscanf(compile_data,"%s %d %d",str_month,&day,&year);//将日期按格式分解单独保存到每一个变量
	sscanf(compile_time,"%d:%d:%d",&hour,&minutes,&seconds);//将时间按格式分解单独保存到每一个变量

  	for (i = 0; i < 12; i++)
  	{
    	if (!strcmp(str_month, months[i]))//将月份信息从字符串转换成数字保存
    	{
    		month_dec = i + 1;
     	 	break;
    	}
  	}

  	memset(log_data,0,1024);
	sprintf(log_data,"APP version: %d.%02d.%02d  %02d:%02d:%02d",year,month_dec,day,hour,minutes,seconds);
	testLogPrint(log_data,1);
}

/*
 *获取FPGA的时间信息
 */
void getFPGAVersion(const char *file_path)
{
  	FILE *fp = NULL;
	char *data = NULL;
	char *time = NULL;
	int deviation = 0;
	int year,month,day,hour,minutes,seconds;
	char log_data[1024] = {0};

	data = (char *)malloc(128);

	fp = fopen(file_path, "rb");
	fread(data, 128, 1, fp);

	for(deviation = 0;deviation < 128; deviation++)//定位时间数据所在位置
	{
		if((*(data + deviation) == 0x00) && (*(data + deviation + 1) == 0x63) && (*(data + deviation + 2) == 0x00) && (*(data + deviation + 3) == 0x0B))
		{
			break;
		}
	}
	if(deviation == 128)
	{
		printf("z7file error\n");
		return ;
	}

	time = data + (deviation + 3);
	sscanf(time,"%04d/%02d/%02d",&year,&month,&day);//将日期按格式提取单独保存到每一个变量

	time = time + 14;
	sscanf(time,"%02d:%02d:%02d",&hour,&minutes,&seconds);//将时间按格式提取单独保存到每一个变量


  	memset(log_data,0,1024);
	sprintf(log_data,"%s version: %d.%02d.%02d  %02d:%02d:%02d",file_path,year,month,day,hour,minutes,seconds);
	testLogPrint(log_data,1);

  	data = NULL;
  	time = NULL;
  	free(data);
  	fclose(fp);
}

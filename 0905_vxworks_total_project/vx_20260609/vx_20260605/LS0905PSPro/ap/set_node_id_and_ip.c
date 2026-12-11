/*
************************Copyright(c)2025 GKRC************************
************************All rights reserved. ************************
fileName:read_set_ipaddr.c、read_set_ipaddr.h
Author:zrs、lqq
version:V1.0.1
function:read node id and set ipaddr. 
*/
/*
****************************注意事项*********************************
1、适用于vxworks和reworks开发环境,其余系统理论支持但未实际验证.
2、确保文件路径为/tffs0/,此处不用宏定义为安全性考虑.
3、确保node_id.coe在文件系统中,且格式遵守标准格式.
4、在初始化阶段调用read_and_set_ipaddr()即可.
5、若有其他更复杂的功能需求请联系author进行功能定制.

*/
/*
************************软件版本修改日志*****************************
1、添加全局节点id以便于在节点参数初始化时,直接配置节点id
2、添加work_mode的参数切换
3、添加g_uw_my_send_ip_flag,便于控制发往哪个pc ip
4、便于IP和id对应，有利于依据自身id计算出自己的ip以及计算出pc ip,使其呈规律性,不至于混乱不堪。
*/
#include "set_node_id_and_ip.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
unsigned int g_uw_my_node_id = 0;
unsigned int g_uw_my_send_ip_flag = 0;
unsigned int g_uw_dynamic_freq_switch = 0;
extern unsigned int g_uw_set_tod_slotNumber;
extern unsigned int g_uw_set_tod_superFrameNumber;
extern unsigned int g_uw_work_mode;
extern unsigned int g_uw_freq_code_set[10];
extern unsigned int g_uw_set_freq_test_flag;
extern unsigned int g_uw_freq_fixed;
#ifdef test_function
void ifconfig(char *pc_buf)
{
    return;
}
extern int  ifconfig (char *);
#endif
unsigned int g_puw_node_id[NODEIDLEN] = {0};

//下发发射功率校正因子

sPower_correction_t g_sPower_correction;
void sendPowerCorrectionFile(const char *filename)
{
	int readCnt = 0;
	int i;
	unsigned int value;
	unsigned int buftemp[MAX_CURRECTION_NUM];
	FILE *file = fopen(filename, "r");
	if(file == NULL)
	{	
		printf("open %s failed.\r\n", filename);
		return;
	}
	while(readCnt < MAX_CURRECTION_NUM)
	{
		if(fscanf(file, "%u", &value) == 1)
		{
			buftemp[readCnt ++] = value;
		}
		else
		{
			if(feof(file))				//检查文件是否结束
			{
				break;
			}
			fscanf(file, "%*[^\n]");	//跳过当前行无效字符
		}
	}
	fclose(file);
	
	g_sPower_correction.power_correction_buf[0] = 1;
	g_sPower_correction.power_correction_actual_len = readCnt;
	memcpy(&g_sPower_correction.power_correction_buf[1],buftemp,sizeof(unsigned int) * g_sPower_correction.power_correction_actual_len);	

}

void read_node_id()
{
	FILE *fp;
	int i;
	fp = fopen("/tffs0/node_id.coe","r");
	if(NULL == fp)
	{
		perror("open node_id file error\r\n");
		return;
	}
	for(i = 0;i < NODEIDLEN;i++)
	{
		if(1 != fscanf(fp,"%u",&g_puw_node_id[i]))
		{
			perror("read node_id file error\r\n");
		}

	}
	fclose(fp);
	return;
}
unsigned int g_puw_freq_test[2] = {0};

void read_freq_test()
{
	FILE *fp;
	int i;
	fp = fopen("/tffs0/test_freq.txt","r");
	if(NULL == fp)
	{
		perror("open test_freq file error\r\n");
		return;
	}
	for(i = 0;i < 2;i++)
	{
		if(1 != fscanf(fp,"%u",&g_puw_freq_test[i]))
		{
			perror("read test_freq file error\r\n");
		}

	}
	fclose(fp);
	return;
}
void ip_addr_modify(char* ipaddr,unsigned char ipaddrlen,char *macaddr,unsigned char macaddrlen,unsigned int id)
{
    if(id < 1 || id > 200)
    {
        printf("id error\r\n");
        return;
    }
    unsigned int uw_ip_last = 0 + id;
    unsigned char mac_high  = uw_ip_last / 100;
    unsigned char mac_low   = uw_ip_last % 100;
    snprintf(ipaddr,ipaddrlen,"gem0 192.168.0.%u",uw_ip_last);
    if(mac_low < 10)
    {
        snprintf(macaddr,macaddrlen,"gem0 lladdr 01:02:03:04:0%d:0%d",mac_high,mac_low);
    }
    else
    {
        snprintf(macaddr,macaddrlen,"gem0 lladdr 01:02:03:04:0%d:%d",mac_high,mac_low);
    }
}
void read_and_set_ipaddr()
{
	unsigned int uw_node_id = 0;
    char pc_ipaddr[IPADDRLEN] = "gem0 192.168.0.000";
    char pc_lladdr[MACADDRLEN] = "gem0 lladdr 01:02:03:04:00:00";
    unsigned char pc_ipaddr_len = sizeof(pc_ipaddr);
    unsigned char pc_lladdr_len = sizeof(pc_lladdr);
#ifdef test_function
    printf("%s\r\n",pc_ipaddr);
    printf("%s\r\n",pc_lladdr);
    for(uw_node_id = 1;uw_node_id <= 200;uw_node_id++)
    {
        ip_addr_modify(pc_ipaddr,pc_ipaddr_len,pc_lladdr,pc_lladdr_len,uw_node_id);
        printf("%s\r\n",pc_ipaddr);
        printf("%s\r\n",pc_lladdr);
    }
#endif
    read_node_id();
    read_freq_test();
    sendPowerCorrectionFile(POWER_CORRECTION_PATH);
    uw_node_id = g_puw_node_id[0];
    g_uw_my_node_id = uw_node_id;
    g_uw_work_mode  = g_puw_node_id[1];
    g_uw_my_send_ip_flag = (g_uw_my_node_id % 100) + 1;
    g_uw_my_send_ip_flag = g_uw_my_send_ip_flag % 10;
    g_uw_dynamic_freq_switch = g_puw_node_id[2];
    g_uw_set_tod_slotNumber = g_puw_node_id[3];
    g_uw_set_tod_superFrameNumber = g_puw_node_id[4];
    g_uw_set_freq_test_flag = g_puw_freq_test[0];
    g_uw_freq_fixed			= g_puw_freq_test[1];
    memcpy(g_uw_freq_code_set,&g_puw_node_id[5],sizeof(g_uw_freq_code_set));
    printf("node_id:%d\r\n",uw_node_id);
    printf("node_work_mode:%d\r\n",g_uw_work_mode);
    printf("pc IP addr:192.168.0.%u\r\n",g_uw_my_send_ip_flag);
    printf("hop calculate dynamic switch:%d\r\n",g_uw_dynamic_freq_switch);
    printf("g_uw_set_tod_slotNumber:%d\r\n",g_uw_set_tod_slotNumber);
    printf("g_uw_set_tod_superFrameNumber:%d\r\n",g_uw_set_tod_superFrameNumber);
	printf("power_correction_data:%d\r\n ", g_sPower_correction.power_correction_buf[10]);
	printf("g_uw_freq_code_set[9]:%d\r\n ", g_uw_freq_code_set[9]);	
	printf("g_uw_set_freq_test_flag:%d g_uw_freq_fixed:%d\r\n ",g_uw_set_freq_test_flag,g_uw_freq_fixed);	
    ip_addr_modify(pc_ipaddr,pc_ipaddr_len,pc_lladdr,pc_lladdr_len,uw_node_id);
    ifconfig(pc_ipaddr);
    ifconfig(pc_lladdr);
}

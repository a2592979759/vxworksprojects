#include "spectrum_detection.h"
/*0:invalid 1:recv_msg 2:spectrum_detection*/
unsigned int g_uw_recv_msg_state = 0;
sSpectrum_detection_t g_sSpectrum_detection;
sSpectrum_detection_r_s_cnt_t g_sSpectrum_detection_r_s_cnt;
#ifdef CHN_STATUS_CHECK
inline unsigned int get_chn_interference_status(unsigned int chn_freq_code_n)
{
	if((chn_freq_code_n <= 0) && (chn_freq_code_n > 3400))
	{
		printf("get_chn_interference_status para error!\n");
	}
	
	/*The interference of the n frequency code is disturbed*/
	return (g_sSpectrum_detection.chn_interference_status[(chn_freq_code_n / 32)] >> (chn_freq_code_n % 32));
	/*the channel interference power value is obtained*/
	/*g_sSpectrum_detection.chn_interference_power_val[chn_freq_code_n]*/
}
#endif
/*XXX:how does the time gap be processed*/
void write_spectrum_status(const char* path)
{
	int i;
	char tmp_buf[STATUS_WRITE_LEN * 12] = {0};
	char *ptr = tmp_buf;
	for(i = 0;i < STATUS_WRITE_LEN;i++)
	{
		ptr += sprintf(ptr,"%u\n",g_sSpectrum_detection.chn_interference_status[i]);
	}
	FILE *fp = fopen(path,"wb");
	if(fp)
	{
		fwrite(tmp_buf,1,ptr - tmp_buf,fp);
		fclose(fp);
	}
	return ;
}

unsigned int g_uw_write_spectrum_file = 0;
#ifdef CHN_STATUS_CHECK
unsigned int g_uw_check_spectrum_write_file = 0;
#endif
void write_spectrum_power(const char* path)
{
	int i;
	char tmp_buf[POWER_WRITE_LEN * 12] = {0};
	char *ptr = tmp_buf;
	for(i = 0;i < POWER_WRITE_LEN;i++)
	{
		ptr += sprintf(ptr,"%u\n",g_sSpectrum_detection.chn_interference_power_val[i]);
	}
	FILE *fp = fopen(path,"wb");
	if(fp)
	{
		fwrite(tmp_buf,1,ptr - tmp_buf,fp);
		fclose(fp);
	}
	return ;
}
/* freq_code[i] = (freq_disturb_detection(freq_code) << 31) | freq_code[i] */
unsigned int freq_disturb_detection(unsigned int freq_code)
{
	int i;
	unsigned int ret = 0;
	unsigned int disturb_number = 0;
	unsigned int actual_freq_code_index;
	if(freq_code > 80 || freq_code < 0)
	{
		printf("error input freq_code\n");
		ret = 2;
	}
	actual_freq_code_index = (unsigned int)ACTUAL_FREQ_CODE_INDEX(freq_code);
	for(i = (actual_freq_code_index - FREQ_CODE_FRONT_INDEX);i < (actual_freq_code_index + FREQ_CODE_BACK_INDEX);i++)
	{
		if(((g_sSpectrum_detection.chn_interference_status[(i / 32)] >> (i % 32)) & 0x01) == 1)
		{
			disturb_number++;
			/*54.6875%: 0.546875*128 = 70 50%:64   ȡ68*/
			if(disturb_number > FREQ_CODE_DISTURB_NUM)
			{
				ret = 1;
				break;
			}
		}
	}
	return ret;
}

#ifdef CHN_STATUS_CHECK
void check_write_spectrum_status(const char* path)
{
	int i,j;
	char tmp_buf[CHN_INTERFERENCE_STATUS_LENGTH * 12] = {0};
	char *ptr = tmp_buf;
	for(i = 0;i < CHN_INTERFERENCE_STATUS_LENGTH;i++)
	{
		ptr += sprintf(ptr,"%u\n",g_sSpectrum_detection.chn_interference_status_check[i]);
	}

	FILE *fp = fopen(path,"wb");
	if(fp)
	{
		fwrite(tmp_buf,1,ptr - tmp_buf,fp);
		fclose(fp);
	}
	return ;
}
#endif
unsigned int g_uw_spectrum_power_switch = 0;
void spectrum_detection_task()
{
	while(1)
	{
		if(g_uw_write_spectrum_file == 1)
		{
			write_spectrum_status(CHN_STATUS_PATH);
			if(g_uw_spectrum_power_switch == 1)
			{
				write_spectrum_power(CHN_POWER_PATH);
				g_uw_spectrum_power_switch = 0;
			}
			g_uw_write_spectrum_file = 0;
		}
#ifdef CHN_STATUS_CHECK
		if(g_uw_check_spectrum_write_file == 1)
		{
			check_write_spectrum_status(CHN_CHECK_STATUS_PATH);
			g_uw_check_spectrum_write_file = 0;
		}
#endif
		taskDelay(5);
	}
}
void spectrum_detection_task_init()
{
	taskSpawn("spectrum_detection_task", 115, 0, 0x40000, (FUNCPTR)spectrum_detection_task, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

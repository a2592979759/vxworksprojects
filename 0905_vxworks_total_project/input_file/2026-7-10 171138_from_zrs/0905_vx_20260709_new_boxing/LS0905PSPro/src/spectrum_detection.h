#ifndef _SPECTRUM_DETECTION_H_
#define _SPECTRUM_DETECTION_H_
#include <stdio.h>
#define CHN_STATUS_PATH			"/tffs0/test_file/chn_status.txt"
#define CHN_POWER_PATH			"/tffs0/test_file/chn_power_val.txt"
#define CHN_CHECK_STATUS_PATH	"/tffs0/test_file/chn_check_status.txt"
#define CHN_STATUS_CHECK		
#undef  CHN_STATUS_CHECK
#define COMPULSION_SET_VAL
#undef  COMPULSION_SET_VAL
#define STATUS_WRITE_LEN   		107
#define POWER_WRITE_LEN   		3400
#define FREQ_CODE_250K_RATE_NUM				10
#define FREQ_CODE_OTHER_RATE_NUM			100

#define PL2PS_RECVMSG_STATE_SYM			(0x44000080)       							 /*receiving message or spectrum information flag*/
#define SPECTRUM_DETECTION_BASE_ADDR	(0x44000084)								 /*the spectrum detects the base site*/

#define CHN_INTERFERENCE_STATUS_OFFSET		(0)										 /*the channel interference state is reported to the offset address*/
#define CHN_INTERFERENCE_STATUS_LENGTH		(STATUS_WRITE_LEN)						 /*the channel interference state reports a total of 105 32bits*/

#define CHN_INTERFERENCE_POWER_VAL_OFFSET   (256 * 4)				   				 /*the channel interference power value is reported to the offset address*/
#define CHN_INTERFERENCE_POWER_VAL_LENGTH   (POWER_WRITE_LEN)   				     /*the channel interference power value is reported to account for 3440 32bit*/

/*FFT:[3.5875,4.0125)GHz total_chn_num:3400*/
#define CHANNEL_BASE_VALUE  			(3587500000)
#define SIGNAL_CHANNEL_WIDTH  			(125000)

#define FREQ_CODE_BASE_VALUE						(3600000000)	
#define FREQ_CODE_INTERVAL							(5000000)	
/*INDEX < 3400*/
#define CHN_FREQ_CODE_INDEX(INDEX)				(CHANNEL_BASE_VALUE + (INDEX) * SIGNAL_CHANNEL_WIDTH)

/*i[0,80] 3400 chn*/
#define ACTUAL_FREQ_CODE_INDEX(FREQ_CODE)			(((FREQ_CODE_BASE_VALUE + (FREQ_CODE) * FREQ_CODE_INTERVAL) - CHANNEL_BASE_VALUE) / SIGNAL_CHANNEL_WIDTH)
#define FREQ_CODE_CHECK_NUM							(64)
#define FREQ_CODE_FRONT_INDEX						(FREQ_CODE_CHECK_NUM)
#define FREQ_CODE_BACK_INDEX						(FREQ_CODE_CHECK_NUM)
#define FREQ_CODE_DISTURB_NUM						(24)
#define CHN_INTERFERENCE_STATUS_CHECK_CNT			(16)
typedef struct sSpectrum_detection{
	unsigned int chn_interference_status[CHN_INTERFERENCE_STATUS_LENGTH];
	unsigned int chn_interference_power_val[CHN_INTERFERENCE_POWER_VAL_LENGTH];
	unsigned int freq_code_250k_rate[FREQ_CODE_250K_RATE_NUM];
	unsigned int freq_code_other_rate[FREQ_CODE_OTHER_RATE_NUM];
#ifdef CHN_STATUS_CHECK
	unsigned int chn_interference_status_check[CHN_INTERFERENCE_STATUS_LENGTH];
	unsigned int chn_interference_status_check_cnt;
#endif
	unsigned int spectrum_detection_lock;
}sSpectrum_detection_t;
typedef struct sSpectrum_detection_r_s_cnt{
	unsigned int spectrum_detection_r_cnt;
	unsigned int spectrum_detection_s_cnt;
	unsigned int r_s_equal_cnt;
}sSpectrum_detection_r_s_cnt_t;
extern sSpectrum_detection_r_s_cnt_t g_sSpectrum_detection_r_s_cnt;
extern sSpectrum_detection_t g_sSpectrum_detection;
extern 	unsigned int g_uw_freq_disturb_count;
extern unsigned int g_uw_spectrum_power_switch;
#ifdef CHN_STATUS_CHECK
extern unsigned int g_uw_check_spectrum_write_file;
#endif
void spectrum_detection_task_init();
unsigned int freq_disturb_detection(unsigned int freq_code);
#endif

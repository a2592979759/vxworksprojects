/*
 * ap_getcmd.h
 *
 *  Created on: 2023年9月13日
 *      Author: Renee1
 */

#ifndef SRC_AP_GETCMD_H_
#define SRC_AP_GETCMD_H_
#include "string.h"
#include "stdlib.h"
#include "stdint.h"


void ap_getParams();
void rec_to_ap();
void send_to_ap();


// AP层参数下发
typedef struct {
	unsigned char quit_net;            // 全局更新标志位
} AP_para_downlink;

typedef struct {
	unsigned char cmd_flag;
	unsigned char cmd_length;
	unsigned char redundance;
	unsigned char cmd_type;         // shifou
	unsigned char data_length;
	unsigned char cmd_data;
	unsigned char crc;

} recv_ap_str;



#endif /* SRC_AP_GETCMD_H_ */

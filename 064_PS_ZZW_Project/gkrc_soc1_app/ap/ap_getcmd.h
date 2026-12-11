/*
 * ap_getcmd.h
 *
 *  Created on: 2023Äê9ÔÂ13ÈÕ
 *      Author: Renee1
 */

#ifndef SRC_AP_GETCMD_H_
#define SRC_AP_GETCMD_H_
#include "string.h"
#include "stdlib.h"



void ap_getParams();
void ap_get_cmd();
u16 getCRC16(u8 *buf, u32 len);


#endif /* SRC_AP_GETCMD_H_ */

/*
 * ap_reportcmd.h
 *
 *  Created on: 2023年9月13日
 *      Author: Renee1
 */

#ifndef SRC_AP_REPORTCMD_H_
#define SRC_AP_REPORTCMD_H_

void reportParams(u8 flag);

//天线状态信息结构体
typedef struct {

    u32 wire_header;         // 帧长度
    u32 header_12;     // 帧序列号
    u32 soft_data;		//软件版本
    u32 compony_ID;		//厂商
    u32 product_ID;		//产品id
    u32 header_21;
    u32 chip32_state;
    u32 header_3c1;
    u32 chip_tem1;	//高24分3
    u32 header_3c2;
    u32 chip_tem2;	//高24分3
    u32 header_3c3;
    u32 chip_tem3;	//高24分3
    u32 header_3c4;
    u32 chip_tem4;	//高24分3

} send_ap_str;

#endif /* SRC_AP_REPORTCMD_H_ */

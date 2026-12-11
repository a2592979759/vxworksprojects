/*
 * hm_downlink.h
 *
 *  Created on: 2023年11月27日
 *      Author: Renee1
 */

#ifndef HM_DOWNLINK_H_
#define HM_DOWNLINK_H_

#include <hm_IAR_route.h>

#include "commen.h"
#include "main.h"

#define gps_address 0x42001028U
#define reserve_address 0x4200102CU

//#define PARA_frame_address 0x42001024U
//#define RTT_address 0x42001120U
#define RTT_address 0x420012A0U

void hm_downlink();
void hm_voice_down();

int MAC_Hello_RxCCData();
int MAC_Helloback_RxCCData();
int MAC_INTRASYNC_RxCCData();
int MAC_INTRAINFORSYNC_RxCCData();
int MAC_STATECONFIRM_RxCCData();
int MAC_STATECONFBACK_RxCCData();
void MAC_ND_RxCCData();
void MAC_NET_CTRL_RxCCData(int index,const NET_Control_Frame* frame);
int MAC_FIXEDDATAFRAME_RxCCData();
int MAC_BEACONFRAME_RxCCData();
int MAC_DATACTRLFRAME_RxCCData();
int MAC_CHCONFRAME_RxCCData();
void MAC_Delayedentry_RxCCData();
void MAC_Delayedjoin_RxCCData();
extern s32 RRM_MsgProcMain(u16 u16MsgType,u8 u8PchType,void *pvInMsg);
extern void WNU_IpDataReq(u8      *pu8Buffer,u16 u16Len,u8 u8Datatype);
extern RTT_node_time_para RTT_time;

























void hm_rec_control_para();
void hm_extract_parameters(u32 PLctps);

void rec_macframe();
void rec_appara();
void Temperature_para();
void Location_para();
void V7_control();



//天线状态信息结构体
typedef struct {

    u32 wire_header;         // 帧头
    u32 header_12;     // 帧序列号
    u32 soft_data;		//软件版本
    u32 compony_ID;		//厂商
    u32 product_ID;		//产品id
    u32 header_21;
    u32 chip32_state;	//通信状态
    u32 header_3c1;
    u32 chip_tem1;	//高24分3
    u32 header_3c2;
    u32 chip_tem2;	//高24分3
    u32 header_3c3;
    u32 chip_tem3;	//高24分3
    u32 header_3c4;
    u32 chip_tem4;	//高24分3

} Wire_State_Infor;

typedef struct {

    u16 LON_h;         // 纬度
    u16 LON_m0;
    u8 LON_fuhao0;
    u16 LON_m1;
    u16 LON_m2;
    u8 LON_m3;
    u8 LON_fuhao1;
    u8 LON_biaoshi;
    //12
} BD_LON_Infor;

typedef struct {

    u8 LAT_h0;         // 经度
    u16 LAT_h1;
    u16 LAT_m0;
    u8 LAT_fuhao0;
    u16 LON_m1;
    u16 LON_m2;
    u8 LON_m3;
    u8 LON_fuhao1;
    u8 LON_biaoshi;
//13
} BD_LAT_Infor;

typedef struct {

    u32 HIGH_h;         // 高度
//4
} BD_HIGH_Infor;

typedef struct {

	u8 BD_LON[12];
	u8 BD_LAT[13];
	u8 BD_HIGH[4];
//	BD_LON_Infor BD_lon;
//	BD_LAT_Infor BD_LAT;
//	BD_HIGH_Infor BD_High;

} BD_State_Infor;

typedef struct {

	u32 V7_load_info;

} V7_State_Infor;

//天线状态信息结构体
typedef struct {

    u32 wire_header;         // 帧头
    u32 header_12;     // 帧序列号
    u32 soft_data;		//软件版本
    u32 compony_ID;		//厂商
    u32 product_ID;		//产品id
    u32 header_21;
    u32 chip32_state;	//通信状态

} Wire_State_Infor_Local;

typedef struct {

	u32 header_3c1;
	u32 chip_tem1;	//高24分3
	u32 header_3c2;
	u32 chip_tem2;	//高24分3
	u32 header_3c3;
	u32 chip_tem3;	//高24分3
	u32 header_3c4;
	u32 chip_tem4;	//高24分3

} Wire_time_Infor;

typedef struct {

	Wire_time_Infor wire_time[8];

} Wire_Time_Infor_All;

typedef struct {

	u8 wire_num;
	u8 chip_num;
	u8 chip_temp;
	u8 front_temp1;
	u8 front_temp2;

} ap_wire_para;



#endif /* HM_DOWNLINK_H_ */

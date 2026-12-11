/*
 * hm_downlink.c
 *
 *  Created on: 2023年11月27日
 *      Author: Renee1
 */
#include "hm_downlink.h"
#include "xparameters.h"
#include "string.h"
#include "stdlib.h"
#include "hm_uplink.h"
#include "xil_io.h"
#include "main.h"

Wire_State_Infor wire_state;
BD_State_Infor BD_state;
Wire_State_Infor_Local wire1_information;
Wire_State_Infor_Local wire2_information;
Wire_State_Infor_Local wire3_information;
Wire_Time_Infor_All wire1_time;
Wire_Time_Infor_All wire2_time;
Wire_Time_Infor_All wire3_time;

V7_State_Infor V7_state;
ap_wire_para wire_para1;
ap_wire_para wire_para2;
ap_wire_para wire_para3;
ap_wire_para wire_para4;

u32 v7;
u8 g_u8V7_cnt = 0;
u32 g_u32micro_cnt = 0;
u8 g_u8error_V7 = 0;

u8 g_u8rxdata[1024];
u8 wire_control = 1;
u8 cnt_tem = 0;
u8 cnt_tem1 = 0;
u8 cnt_tem2 = 0;
u8 cnt_tem3 = 0;
u8 temflag;
u32 recv_frame_flag;
u32 bd_1;
u32 bd_2;
u32 bd_3;


void hm_downlink()
{
	u8  *pu8data = NULL;
	u32 u32len = 0;
	u32 u32datatemp = 0;
	u32 u32reportdatalen = 0;
	u32 u32StartAddrRead1 = 0;
	u32 read_i = 0;
	u32 read_data_1 = 0;
	u32 dataframecount = 0;

	if(1 == Xil_In32(frame_flag_address))//帧有效
	{
	    Xil_Out32(frame_flag_address, 0);
//		u32reportdatalen = Xil_In32(frame_address+0x4);//上报数据长度
//		//标志位，是0直接退出
//		if (0 == u32reportdatalen)
//		{
//			recv_frame_flag = 0;
//			return;
//		}
		recv_frame_flag = 1;//接收帧标志位
		u32StartAddrRead1 = frame_flag_address +0x0004;//起始读地址
		//存储帧头，2048bit
		for(read_i = 0; read_i < u32reportdatalen; read_i++)
		{
			read_data_1 = Xil_In32(u32StartAddrRead1 + 4*read_i);

			//u32datatemp = SP_Htonl(read_data_1);
			u32datatemp = read_data_1;
			memcpy(g_struPlMacData.au8Data+ 4*read_i,&((u32datatemp)),4);

		}

		
        g_struPlMacData.struMsgHeader.u16FrameNum = Xil_In32(frame_address+0x10);
        g_struPlMacData.struMsgHeader.u16TimeSlotNum = Xil_In32(frame_address+0xC);
		g_struPlMacData.struMsgHeader.u16MicroSlotNum = Xil_In32(frame_address+0x8);
		g_struPlMacData.s16RfRscp = Xil_In32(frame_address+0x14);
		g_struPlMacData.u32TbsLength = u32reportdatalen<<2;
		if (g_struPlMacData.u32TbsLength<892)
		{
			dataframecount++;
		}
		MAC_RxCCData();
			
	}



	return;

}


void hm_rec_control_para()
{
	u32 gps_info;
	u32 tod_info;
	u32 dbf_info;
	u32 reserve_info;
	//接收存储控制信息


	memcpy(&gps_info,gps_address,4);//位置姿态
	memcpy(&tod_info,tod_address,4);//shi姿态
	memcpy(&dbf_info,dbf_address,4);//前端状态
	memcpy(&reserve_info,reserve_address,4);//
	hm_extract_parameters(reserve_info);
}

void hm_extract_parameters(u32 PLctps)
{
    speed_level_ct_param = (uint8_t)(PLctps & 0xFF);         // 提取低8位（速率档控制参数）
    cascade_ct_param = (uint8_t)((PLctps >> 8) & 0xFF); // 提取8-15位（级联时隙控制参数）
}

/*
//	Location_para();
//	V7_control();
	wire_number = wire_state.wire_header >> 16;
	info_type = (u16)wire_state.wire_header;



	if (wire_number == 1)
	{
		wire1_information.wire_header = wire_state.wire_header;
		wire1_information.header_12 = wire_state.header_12;
		wire1_information.soft_data = wire_state.soft_data;
		wire1_information.compony_ID = wire_state.compony_ID;
		wire1_information.product_ID = wire_state.product_ID;
		wire1_information.header_21 = wire_state.header_21;
		wire1_information.chip32_state = wire_state.chip32_state;
		if(info_type == 1)
		{

			if(cnt_tem1 >= 8)
			{
//				wire_control = 0;
				cnt_tem1 = 8;
//				memcpy(frame_type_buf + 0x01 ,&cnt_tem1,sizeof(cnt_tem1));
			}
			else
			{

//				memcpy(frame_type_buf + 0x01 ,&cnt_tem1,sizeof(cnt_tem1));
			}
			wire_chip_num = wire_state.header_3c1;
			if(wire_chip_num == 0x00)
			{
				cnt_tem1 = cnt_tem1 + 1;
				wire1_time.wire_time[0].header_3c1 =  wire_state.header_3c1;
				wire1_time.wire_time[0].header_3c2 = wire_state.header_3c2;
				wire1_time.wire_time[0].header_3c3 = wire_state.header_3c3;
				wire1_time.wire_time[0].header_3c4 = wire_state.header_3c4;
				wire1_time.wire_time[0].chip_tem1 = wire_state.chip_tem1;
				wire1_time.wire_time[0].chip_tem2 = wire_state.chip_tem2;
				wire1_time.wire_time[0].chip_tem3 = wire_state.chip_tem3;
				wire1_time.wire_time[0].chip_tem4 = wire_state.chip_tem4;

			}
			else if (wire_chip_num == 0x04)
			{
				cnt_tem1 = cnt_tem1 + 1;
				wire1_time.wire_time[1].header_3c1 =  wire_state.header_3c1;
				wire1_time.wire_time[1].header_3c2 = wire_state.header_3c2;
				wire1_time.wire_time[1].header_3c3 = wire_state.header_3c3;
				wire1_time.wire_time[1].header_3c4 = wire_state.header_3c4;
				wire1_time.wire_time[1].chip_tem1 = wire_state.chip_tem1;
				wire1_time.wire_time[1].chip_tem2 = wire_state.chip_tem2;
				wire1_time.wire_time[1].chip_tem3 = wire_state.chip_tem3;
				wire1_time.wire_time[1].chip_tem4 = wire_state.chip_tem4;
			}
			else if (wire_chip_num == 0x08)
			{
				cnt_tem1 = cnt_tem1 + 1;
				wire1_time.wire_time[2].header_3c1 =  wire_state.header_3c1;
				wire1_time.wire_time[2].header_3c2 = wire_state.header_3c2;
				wire1_time.wire_time[2].header_3c3 = wire_state.header_3c3;
				wire1_time.wire_time[2].header_3c4 = wire_state.header_3c4;
				wire1_time.wire_time[2].chip_tem1 = wire_state.chip_tem1;
				wire1_time.wire_time[2].chip_tem2 = wire_state.chip_tem2;
				wire1_time.wire_time[2].chip_tem3 = wire_state.chip_tem3;
				wire1_time.wire_time[2].chip_tem4 = wire_state.chip_tem4;
			}

			else if (wire_chip_num == 0x0C)
			{
				cnt_tem1 = cnt_tem1 + 1;
				wire1_time.wire_time[3].header_3c1 =  wire_state.header_3c1;
				wire1_time.wire_time[3].header_3c2 = wire_state.header_3c2;
				wire1_time.wire_time[3].header_3c3 = wire_state.header_3c3;
				wire1_time.wire_time[3].header_3c4 = wire_state.header_3c4;
				wire1_time.wire_time[3].chip_tem1 = wire_state.chip_tem1;
				wire1_time.wire_time[3].chip_tem2 = wire_state.chip_tem2;
				wire1_time.wire_time[3].chip_tem3 = wire_state.chip_tem3;
				wire1_time.wire_time[3].chip_tem4 = wire_state.chip_tem4;
			}

			else if (wire_chip_num == 0x10)
			{
				cnt_tem1 = cnt_tem1 + 1;
				wire1_time.wire_time[4].header_3c1 =  wire_state.header_3c1;
				wire1_time.wire_time[4].header_3c2 = wire_state.header_3c2;
				wire1_time.wire_time[4].header_3c3 = wire_state.header_3c3;
				wire1_time.wire_time[4].header_3c4 = wire_state.header_3c4;
				wire1_time.wire_time[4].chip_tem1 = wire_state.chip_tem1;
				wire1_time.wire_time[4].chip_tem2 = wire_state.chip_tem2;
				wire1_time.wire_time[4].chip_tem3 = wire_state.chip_tem3;
				wire1_time.wire_time[4].chip_tem4 = wire_state.chip_tem4;
			}
			else if (wire_chip_num == 0x14)
			{
				cnt_tem1 = cnt_tem1 + 1;
				wire1_time.wire_time[5].header_3c1 =  wire_state.header_3c1;
				wire1_time.wire_time[5].header_3c2 = wire_state.header_3c2;
				wire1_time.wire_time[5].header_3c3 = wire_state.header_3c3;
				wire1_time.wire_time[5].header_3c4 = wire_state.header_3c4;
				wire1_time.wire_time[5].chip_tem1 = wire_state.chip_tem1;
				wire1_time.wire_time[5].chip_tem2 = wire_state.chip_tem2;
				wire1_time.wire_time[5].chip_tem3 = wire_state.chip_tem3;
				wire1_time.wire_time[5].chip_tem4 = wire_state.chip_tem4;

			}
			else if (wire_chip_num == 0x18)
			{
				cnt_tem1 = cnt_tem1 + 1;
				wire1_time.wire_time[6].header_3c1 =  wire_state.header_3c1;
				wire1_time.wire_time[6].header_3c2 = wire_state.header_3c2;
				wire1_time.wire_time[6].header_3c3 = wire_state.header_3c3;
				wire1_time.wire_time[6].header_3c4 = wire_state.header_3c4;
				wire1_time.wire_time[6].chip_tem1 = wire_state.chip_tem1;
				wire1_time.wire_time[6].chip_tem2 = wire_state.chip_tem2;
				wire1_time.wire_time[6].chip_tem3 = wire_state.chip_tem3;
				wire1_time.wire_time[6].chip_tem4 = wire_state.chip_tem4;
			}
			else if (wire_chip_num == 0x1C)
			{
				cnt_tem1 = cnt_tem1 + 1;
				wire1_time.wire_time[7].header_3c1 =  wire_state.header_3c1;
				wire1_time.wire_time[7].header_3c2 = wire_state.header_3c2;
				wire1_time.wire_time[7].header_3c3 = wire_state.header_3c3;
				wire1_time.wire_time[7].header_3c4 = wire_state.header_3c4;
				wire1_time.wire_time[7].chip_tem1 = wire_state.chip_tem1;
				wire1_time.wire_time[7].chip_tem2 = wire_state.chip_tem2;
				wire1_time.wire_time[7].chip_tem3 = wire_state.chip_tem3;
				wire1_time.wire_time[7].chip_tem4 = wire_state.chip_tem4;
			}
			else
			{

			}
		}

	}
	else if (wire_number == 2)
	{
		wire2_information.wire_header = wire_state.wire_header;
		wire2_information.header_12 = wire_state.header_12;
		wire2_information.soft_data = wire_state.soft_data;
		wire2_information.compony_ID = wire_state.compony_ID;
		wire2_information.product_ID = wire_state.product_ID;
		wire2_information.header_21 = wire_state.header_21;
		wire2_information.chip32_state = wire_state.chip32_state;

		if(info_type == 1)
		{

			if(cnt_tem2 >= 8)
			{
//				wire_control = 0;
				cnt_tem2 = 8;
//				memcpy(frame_type_buf + 0x02 ,&cnt_tem2,sizeof(cnt_tem2));
			}
			else
			{

//				memcpy(frame_type_buf + 0x02 ,&cnt_tem2,sizeof(cnt_tem2));
			}
		wire_chip_num = wire_state.header_3c1;
		if(wire_chip_num == 0x00)
		{
			cnt_tem2 = cnt_tem2 + 1;
			wire2_time.wire_time[0].header_3c1 = wire_state.header_3c1;
			wire2_time.wire_time[0].header_3c2 = wire_state.header_3c2;
			wire2_time.wire_time[0].header_3c3 = wire_state.header_3c3;
			wire2_time.wire_time[0].header_3c4 = wire_state.header_3c4;
			wire2_time.wire_time[0].chip_tem1 = wire_state.chip_tem1;
			wire2_time.wire_time[0].chip_tem2 = wire_state.chip_tem2;
			wire2_time.wire_time[0].chip_tem3 = wire_state.chip_tem3;
			wire2_time.wire_time[0].chip_tem4 = wire_state.chip_tem4;

		}
		else if (wire_chip_num == 0x04)
		{
			cnt_tem2 = cnt_tem2 + 1;
			wire2_time.wire_time[1].header_3c1 =  wire_state.header_3c1;
			wire2_time.wire_time[1].header_3c2 = wire_state.header_3c2;
			wire2_time.wire_time[1].header_3c3 = wire_state.header_3c3;
			wire2_time.wire_time[1].header_3c4 = wire_state.header_3c4;
			wire2_time.wire_time[1].chip_tem1 = wire_state.chip_tem1;
			wire2_time.wire_time[1].chip_tem2 = wire_state.chip_tem2;
			wire2_time.wire_time[1].chip_tem3 = wire_state.chip_tem3;
			wire2_time.wire_time[1].chip_tem4 = wire_state.chip_tem4;
		}
		else if (wire_chip_num == 0x08)
		{
			cnt_tem2 = cnt_tem2 + 1;
			wire2_time.wire_time[2].header_3c1 =  wire_state.header_3c1;
			wire2_time.wire_time[2].header_3c2 = wire_state.header_3c2;
			wire2_time.wire_time[2].header_3c3 = wire_state.header_3c3;
			wire2_time.wire_time[2].header_3c4 = wire_state.header_3c4;
			wire2_time.wire_time[2].chip_tem1 = wire_state.chip_tem1;
			wire2_time.wire_time[2].chip_tem2 = wire_state.chip_tem2;
			wire2_time.wire_time[2].chip_tem3 = wire_state.chip_tem3;
			wire2_time.wire_time[2].chip_tem4 = wire_state.chip_tem4;
		}

		else if (wire_chip_num == 0x0C)
		{
			cnt_tem2 = cnt_tem2 + 1;
			wire2_time.wire_time[3].header_3c1 =  wire_state.header_3c1;
			wire2_time.wire_time[3].header_3c2 = wire_state.header_3c2;
			wire2_time.wire_time[3].header_3c3 = wire_state.header_3c3;
			wire2_time.wire_time[3].header_3c4 = wire_state.header_3c4;
			wire2_time.wire_time[3].chip_tem1 = wire_state.chip_tem1;
			wire2_time.wire_time[3].chip_tem2 = wire_state.chip_tem2;
			wire2_time.wire_time[3].chip_tem3 = wire_state.chip_tem3;
			wire2_time.wire_time[3].chip_tem4 = wire_state.chip_tem4;
		}

		else if (wire_chip_num == 0x10)
		{
			cnt_tem2 = cnt_tem2 + 1;
			wire2_time.wire_time[4].header_3c1 =  wire_state.header_3c1;
			wire2_time.wire_time[4].header_3c2 = wire_state.header_3c2;
			wire2_time.wire_time[4].header_3c3 = wire_state.header_3c3;
			wire2_time.wire_time[4].header_3c4 = wire_state.header_3c4;
			wire2_time.wire_time[4].chip_tem1 = wire_state.chip_tem1;
			wire2_time.wire_time[4].chip_tem2 = wire_state.chip_tem2;
			wire2_time.wire_time[4].chip_tem3 = wire_state.chip_tem3;
			wire2_time.wire_time[4].chip_tem4 = wire_state.chip_tem4;
		}
		else if (wire_chip_num == 0x14)
		{
			cnt_tem2 = cnt_tem2 + 1;
			wire2_time.wire_time[5].header_3c1 =  wire_state.header_3c1;
			wire2_time.wire_time[5].header_3c2 = wire_state.header_3c2;
			wire2_time.wire_time[5].header_3c3 = wire_state.header_3c3;
			wire2_time.wire_time[5].header_3c4 = wire_state.header_3c4;
			wire2_time.wire_time[5].chip_tem1 = wire_state.chip_tem1;
			wire2_time.wire_time[5].chip_tem2 = wire_state.chip_tem2;
			wire2_time.wire_time[5].chip_tem3 = wire_state.chip_tem3;
			wire2_time.wire_time[5].chip_tem4 = wire_state.chip_tem4;

		}
		else if (wire_chip_num == 0x18)
		{
			cnt_tem2 = cnt_tem2 + 1;
			wire2_time.wire_time[6].header_3c1 =  wire_state.header_3c1;
			wire2_time.wire_time[6].header_3c2 = wire_state.header_3c2;
			wire2_time.wire_time[6].header_3c3 = wire_state.header_3c3;
			wire2_time.wire_time[6].header_3c4 = wire_state.header_3c4;
			wire2_time.wire_time[6].chip_tem1 = wire_state.chip_tem1;
			wire2_time.wire_time[6].chip_tem2 = wire_state.chip_tem2;
			wire2_time.wire_time[6].chip_tem3 = wire_state.chip_tem3;
			wire2_time.wire_time[6].chip_tem4 = wire_state.chip_tem4;
		}
		else if (wire_chip_num == 0x1C)
		{
			cnt_tem2 = cnt_tem2 + 1;
			wire2_time.wire_time[7].header_3c1 =  wire_state.header_3c1;
			wire2_time.wire_time[7].header_3c2 = wire_state.header_3c2;
			wire2_time.wire_time[7].header_3c3 = wire_state.header_3c3;
			wire2_time.wire_time[7].header_3c4 = wire_state.header_3c4;
			wire2_time.wire_time[7].chip_tem1 = wire_state.chip_tem1;
			wire2_time.wire_time[7].chip_tem2 = wire_state.chip_tem2;
			wire2_time.wire_time[7].chip_tem3 = wire_state.chip_tem3;
			wire2_time.wire_time[7].chip_tem4 = wire_state.chip_tem4;
		}
		else
		{

		}
		}
	}
	else if (wire_number == 3)
	{
			wire3_information.wire_header = wire_state.wire_header;
			wire3_information.header_12 = wire_state.header_12;
			wire3_information.soft_data = wire_state.soft_data;
			wire3_information.compony_ID = wire_state.compony_ID;
			wire3_information.product_ID = wire_state.product_ID;
			wire3_information.header_21 = wire_state.header_21;
			wire3_information.chip32_state = wire_state.chip32_state;

			if(info_type == 1)
			{
				if(cnt_tem3 >= 8)
				{
	//				wire_control = 0;
					cnt_tem3 = 8;
//					memcpy(frame_type_buf + 0x03 ,&cnt_tem3,sizeof(cnt_tem3));
				}
				else
				{

//					memcpy(frame_type_buf + 0x03 ,&cnt_tem3,sizeof(cnt_tem3));
				}
			wire_chip_num = wire_state.header_3c1;
			if(wire_chip_num == 0x00)
			{
				cnt_tem3 = cnt_tem3 + 1;
				wire3_time.wire_time[0].header_3c1 =  wire_state.header_3c1;
				wire3_time.wire_time[0].header_3c2 = wire_state.header_3c2;
				wire3_time.wire_time[0].header_3c3 = wire_state.header_3c3;
				wire3_time.wire_time[0].header_3c4 = wire_state.header_3c4;
				wire3_time.wire_time[0].chip_tem1 = wire_state.chip_tem1;
				wire3_time.wire_time[0].chip_tem2 = wire_state.chip_tem2;
				wire3_time.wire_time[0].chip_tem3 = wire_state.chip_tem3;
				wire3_time.wire_time[0].chip_tem4 = wire_state.chip_tem4;

			}
			else if (wire_chip_num == 0x04)
			{
				cnt_tem3 = cnt_tem3 + 1;
				wire3_time.wire_time[1].header_3c1 =  wire_state.header_3c1;
				wire3_time.wire_time[1].header_3c2 = wire_state.header_3c2;
				wire3_time.wire_time[1].header_3c3 = wire_state.header_3c3;
				wire3_time.wire_time[1].header_3c4 = wire_state.header_3c4;
				wire3_time.wire_time[1].chip_tem1 = wire_state.chip_tem1;
				wire3_time.wire_time[1].chip_tem2 = wire_state.chip_tem2;
				wire3_time.wire_time[1].chip_tem3 = wire_state.chip_tem3;
				wire3_time.wire_time[1].chip_tem4 = wire_state.chip_tem4;
			}
			else if (wire_chip_num == 0x08)
			{
				cnt_tem3 = cnt_tem3 + 1;
				wire3_time.wire_time[2].header_3c1 =  wire_state.header_3c1;
				wire3_time.wire_time[2].header_3c2 = wire_state.header_3c2;
				wire3_time.wire_time[2].header_3c3 = wire_state.header_3c3;
				wire3_time.wire_time[2].header_3c4 = wire_state.header_3c4;
				wire3_time.wire_time[2].chip_tem1 = wire_state.chip_tem1;
				wire3_time.wire_time[2].chip_tem2 = wire_state.chip_tem2;
				wire3_time.wire_time[2].chip_tem3 = wire_state.chip_tem3;
				wire3_time.wire_time[2].chip_tem4 = wire_state.chip_tem4;
			}

			else if (wire_chip_num == 0x0C)
			{
				cnt_tem3 = cnt_tem3 + 1;
				wire3_time.wire_time[3].header_3c1 =  wire_state.header_3c1;
				wire3_time.wire_time[3].header_3c2 = wire_state.header_3c2;
				wire3_time.wire_time[3].header_3c3 = wire_state.header_3c3;
				wire3_time.wire_time[3].header_3c4 = wire_state.header_3c4;
				wire3_time.wire_time[3].chip_tem1 = wire_state.chip_tem1;
				wire3_time.wire_time[3].chip_tem2 = wire_state.chip_tem2;
				wire3_time.wire_time[3].chip_tem3 = wire_state.chip_tem3;
				wire3_time.wire_time[3].chip_tem4 = wire_state.chip_tem4;
			}

			else if (wire_chip_num == 0x10)
			{
				cnt_tem3 = cnt_tem3 + 1;
				wire3_time.wire_time[4].header_3c1 =  wire_state.header_3c1;
				wire3_time.wire_time[4].header_3c2 = wire_state.header_3c2;
				wire3_time.wire_time[4].header_3c3 = wire_state.header_3c3;
				wire3_time.wire_time[4].header_3c4 = wire_state.header_3c4;
				wire3_time.wire_time[4].chip_tem1 = wire_state.chip_tem1;
				wire3_time.wire_time[4].chip_tem2 = wire_state.chip_tem2;
				wire3_time.wire_time[4].chip_tem3 = wire_state.chip_tem3;
				wire3_time.wire_time[4].chip_tem4 = wire_state.chip_tem4;
			}
			else if (wire_chip_num == 0x14)
			{
				cnt_tem3 = cnt_tem3 + 1;
				wire3_time.wire_time[5].header_3c1 =  wire_state.header_3c1;
				wire3_time.wire_time[5].header_3c2 = wire_state.header_3c2;
				wire3_time.wire_time[5].header_3c3 = wire_state.header_3c3;
				wire3_time.wire_time[5].header_3c4 = wire_state.header_3c4;
				wire3_time.wire_time[5].chip_tem1 = wire_state.chip_tem1;
				wire3_time.wire_time[5].chip_tem2 = wire_state.chip_tem2;
				wire3_time.wire_time[5].chip_tem3 = wire_state.chip_tem3;
				wire3_time.wire_time[5].chip_tem4 = wire_state.chip_tem4;

			}
			else if (wire_chip_num == 0x18)
			{
				cnt_tem3 = cnt_tem3 + 1;
				wire3_time.wire_time[6].header_3c1 =  wire_state.header_3c1;
				wire3_time.wire_time[6].header_3c2 = wire_state.header_3c2;
				wire3_time.wire_time[6].header_3c3 = wire_state.header_3c3;
				wire3_time.wire_time[6].header_3c4 = wire_state.header_3c4;
				wire3_time.wire_time[6].chip_tem1 = wire_state.chip_tem1;
				wire3_time.wire_time[6].chip_tem2 = wire_state.chip_tem2;
				wire3_time.wire_time[6].chip_tem3 = wire_state.chip_tem3;
				wire3_time.wire_time[6].chip_tem4 = wire_state.chip_tem4;
			}
			else if (wire_chip_num == 0x1C)
			{
				cnt_tem3 = cnt_tem3 + 1;
				wire3_time.wire_time[7].header_3c1 =  wire_state.header_3c1;
				wire3_time.wire_time[7].header_3c2 = wire_state.header_3c2;
				wire3_time.wire_time[7].header_3c3 = wire_state.header_3c3;
				wire3_time.wire_time[7].header_3c4 = wire_state.header_3c4;
				wire3_time.wire_time[7].chip_tem1 = wire_state.chip_tem1;
				wire3_time.wire_time[7].chip_tem2 = wire_state.chip_tem2;
				wire3_time.wire_time[7].chip_tem3 = wire_state.chip_tem3;
				wire3_time.wire_time[7].chip_tem4 = wire_state.chip_tem4;
			}
			else
			{

			}
			}


	}
	else
	{

	}
	cnt_tem = cnt_tem1 + cnt_tem2 + cnt_tem3;
	if (cnt_tem >=24)
	{
		wire_control = 0;
		cnt_tem = 0;
		temflag = 1;

		int biaoji = 0x11;
//		memcpy(frame_type_buf + 0x04 ,&biaoji,sizeof(biaoji));
	}




}


void Temperature_para()
{

}

void Location_para()
{

	memcpy(&BD_state,BD_location_address,32);
	memcpy(&bd_1,BD_location_address,4);
//	memcpy(&BD_2,BD_location_address,4);
//	memcpy(&BD_3,BD_location_address,4);
//	printf("BD_1:%x\r\n",bd_1);

}
*/
void V7_control()
{
	//memcpy(&V7_state,V7_control_address,4);
	v7 = V7_state.V7_load_info;

	if(g_u8V7_cnt == 0)
	{
		if(V7_state.V7_load_info == 1)
		{
			g_u8V7_cnt = g_u8V7_cnt + 1;
		}
		else if ((V7_state.V7_load_info == 0)&&(g_u8V7_cnt < 4))
		{
			//重新加载V7
			g_u8V7_cnt = g_u8V7_cnt + 1;
			//FPGALoadProgram();
		}
		else
		{

		}
	}
	else if ((g_u8V7_cnt >0)&&(g_u8V7_cnt <4))
	{
		g_u32micro_cnt = g_u32micro_cnt + 1;
		if(V7_state.V7_load_info == 1)
		{

		}
		else if ((V7_state.V7_load_info == 0)&&(g_u8V7_cnt < 4)&&(g_u32micro_cnt > 51200))
		{
			//重新加载V7
			g_u8V7_cnt = g_u8V7_cnt + 1;
			g_u32micro_cnt = 0;
			//FPGALoadProgram();
		}
		else
		{

		}
	}
	else
	{
		if(V7_state.V7_load_info == 1)
		{

		}
		else
		{
			g_u8error_V7 = 1;//上传上位机提示重启设备
		}
	}

}

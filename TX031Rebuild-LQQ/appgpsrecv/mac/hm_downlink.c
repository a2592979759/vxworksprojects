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
#include "commen.h"
#include "main.h"
#include "wire_order_creat.h"
#include "xil_io.h"
#include "base_com.h"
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

ControlFrame_and_para output;

void hm_downlink()
{
	u32 judge = Xil_In32(PARA_frame_address);
	if(judge == 2)
	{
        uintptr_t base_addr = PARA_frame_address + 16;


        output.frame_header         = Xil_In32(base_addr + 0 * sizeof(uint32_t));
        output.data_length          = Xil_In32(base_addr + 1 * sizeof(uint32_t));
        output.beam_id              = Xil_In32(base_addr + 2 * sizeof(uint32_t));
        output.rx_slot_number       = Xil_In32(base_addr + 3 * sizeof(uint32_t));
        output.frame_start_end_flag = Xil_In32(base_addr + 4 * sizeof(uint32_t));
        output.slot_offset          = Xil_In32(base_addr + 5 * sizeof(uint32_t));
        output.corr_peak_value1     = Xil_In32(base_addr + 6 * sizeof(uint32_t));
        output.corr_peak_value2     = Xil_In32(base_addr + 7 * sizeof(uint32_t));
        output.corr_peak_value3     = Xil_In32(base_addr + 8 * sizeof(uint32_t));
        output.rx_rate              = Xil_In32(base_addr + 9 * sizeof(uint32_t));
        output.rx_snr               = Xil_In32(base_addr + 10 * sizeof(uint32_t));
        output.rx_azimuth_angle     = Xil_In32(base_addr + 11 * sizeof(uint32_t));




        if(output.data_length == 60)
        {
			uintptr_t data_addr = base_addr + 12 * sizeof(uint32_t);
//			memcpy(&output.frame_control, data_addr, sizeof(Control_Frame_Header));
			//memcpy(&output.hello_frame, data_addr, sizeof(HelloFrame));//hello帧解析
			uint32_t temp_buffer[14];
			for (int j = 0; j < 14; j++)
			{
					temp_buffer[j] = SP_Htonl(Xil_In32(data_addr + j * sizeof(uint32_t)));
			}

			memcpy(&output.hello_frame, temp_buffer, sizeof(HelloFrame)-4);
			output.frame_control.frame_type = output.hello_frame.u8frame_type;

			if(output.frame_control.frame_type == 0x01)
			{			// 使用临时缓冲区读取数据

				memcpy(&output.hello_frame, &output.hello_frame, sizeof(HelloFrame)-4);//hello帧解析
				MAC_Hello_RxCCData();
			}
			else if (output.frame_control.frame_type == 0x02)
			{
				memcpy(&output.hello_backframe, &output.hello_frame, sizeof(HelloFrame)-4);//hello反馈帧解析
				MAC_Helloback_RxCCData();
			}
			else if (output.frame_control.frame_type == 0x03)
			{
				memcpy(&output.Intra_SyncFrame, &output.hello_frame, sizeof(HelloFrame)-4);//
				MAC_INTRASYNC_RxCCData();
			}

		}
        else if (output.data_length == 440)
        {
                //长控制帧
                // 读取控制数据 (15个连续32位)
//                uintptr_t header_addr = base_addr + 12 * sizeof(uint32_t);
//                memcpy(&output.frame_control, data_addr, sizeof(Control_Frame_Header));
//                // 使用临时缓冲区读取数据
//                uint32_t temp_buffer[110];
//                for (int j = 0; j < 110; j++) {
//                        temp_buffer[j] = FMSH_ReadReg(header_addr + j * sizeof(uint32_t),0);
//                }
//
//                // 将缓冲区数据复制到结构体中
//                // 注意：这里假设硬件字节序与CPU字节序一致
//
//                memcpy(&TC_frame, temp_buffer, sizeof(TC_Control_Frame));
//
//                // 填充时间信息
//                output[i].timestamp.superframe_number = my_time_para.superframe_number;
//                output[i].timestamp.complex_number = my_time_para.complex_number;
//                output[i].timestamp.slot_number = my_time_para.slot_number;
//
//
//                if((TC_frame.frame_type == 5) && (my_node_role == SLAVE_NODE))
//                //if(TC_frame.frame_type == 5)//单机测试用
//                {
//
//                        MAC_TC_RxCCData(i);
//                }

        }

	}





	return;

}


void MAC_Hello_RxCCData()
{

    if(my_node_para.my_node_role == MN_Node)
    {
		u8 sender_id = output.hello_frame.u8my_nodeid;
		int peer_tx_beam_num = output.hello_frame.u16tx_beam_index;
		int local_rx_beam_num = get_beam_from_three_slots_ago(slot_jisuan);
		int SNR = output.rx_snr;
		update_beam_pair(slot_jisuan, peer_tx_beam_num, local_rx_beam_num,1000, sender_id, SNR);
		if((u8firstrx_flag == 0)&&(SNR > 0))
		{
			u8firstrx_flag = 1;
		}

    }



}

void MAC_Helloback_RxCCData()
{

    if(my_node_para.my_node_role == CH_Node)
    {
		u8 sender_id = output.hello_frame.u8my_nodeid;
		int peer_tx_beam_num = output.hello_backframe.u16tx_beam_index;
		int peer_rx_beam_num = output.hello_backframe.u16rx_beam_index;
		(void)peer_rx_beam_num;
		int local_rx_beam_num = get_beam_from_three_slots_ago(slot_jisuan);
		int local_tx_beam_num = output.hello_backframe.u16peer_tx_beam;
		int SNR = output.rx_snr;
		update_beam_pair(slot_jisuan, peer_tx_beam_num, local_rx_beam_num,local_tx_beam_num ,sender_id, SNR);
		if((u8Chfirstrx_flag == 0)&&(SNR > 0))
		{
			u8Chfirstrx_flag = 1;
		}
		my_node_para.par_id_2 = sender_id;
		my_node_para.par_id_2_flag = 1;
    }
}

void MAC_INTRASYNC_RxCCData()
{
    if(my_node_para.my_node_role == MN_Node)
    {
		u8 sender_id = output.hello_frame.u8my_nodeid;

		int peer_rx_beam_num = output.hello_backframe.u16rx_beam_index;
		int SNR = output.rx_snr;
		(void)peer_rx_beam_num;
		(void)SNR;
		my_node_para.par_id = sender_id;
		my_node_para.par_id_2_flag = 1;
    }



}

void rec_control_para()
{
	u16 wire_number;
	u16 info_type;
	u32 wire_chip_num;
	u8 test = 255;
	//接收存储控制信息
	(void)test;
	
	memcpy(&wire_state,(unsigned int*)wire_state_address,60);
	Location_para();
	V7_control();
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
		(void)biaoji;
//		memcpy(frame_type_buf + 0x04 ,&biaoji,sizeof(biaoji));
	}




}


void Temperature_para()
{

}

void Location_para()
{

	memcpy(&BD_state,(unsigned int*)BD_location_address,32);
	memcpy(&bd_1,(unsigned int*)BD_location_address,4);
//	memcpy(&BD_2,BD_location_address,4);
//	memcpy(&BD_3,BD_location_address,4);
//	printf("BD_1:%x\r\n",bd_1);

}

void V7_control()
{
	memcpy(&V7_state,(unsigned int*)V7_control_address,4);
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

// 获取3个时隙前的波束号
int get_beam_from_three_slots_ago(u32 current_time_slot)
{
    // 确保有足够的历史数据
//    if (current_time_slot < 4) {
//        //printf("时隙 %d: 数据不足，无法获取3个时隙前的波束号\n", current_time_slot);
//        return -1;
//    }

    // 计算3个时隙前的时隙号
    int target_slot = current_time_slot - 4;
    if(target_slot < 0)
    {
    	target_slot = 100000 + target_slot;
    }
    int buffer_index = (target_slot) % 5;

    int beam_number = beam_buffer[buffer_index];



    return beam_number;
}

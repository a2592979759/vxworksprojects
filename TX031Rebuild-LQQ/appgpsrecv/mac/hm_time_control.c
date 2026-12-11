
/*
 * zrs
 * 提前两微时隙版本
 * 修复slot_control问题，6.14
 * 1. 如果 frame_flag 的值为 0，跟踪反馈帧接收时隙。

2. 如果 frame_flag 的值为 1，跟踪反馈帧发送时隙。

3. 如果 frame_flag 的值为 2，跟踪帧接收时隙。

4. 如果 frame_flag 的值为 3，数据帧接收时隙。

5. 如果 frame_flag 的值为 4，跟踪帧发送时帧。

6. 如果 frame_flag 的值为 5，数据帧发送时隙。

7. 如果 frame_flag 的值为 6，扫描帧发送时隙。

8. 如果 frame_flag 的值为 7，扫描帧接收时隙。

9. 如果 frame_flag 的值为 8，扫描反馈帧发送时隙。

10. 如果 frame_flag 的值为 9，扫描反馈帧接收时隙。

11. 如果 frame_flag 的初始值为 99，则表示不进行任何操作。
 * 
 * 
 * 2.未加扫描反馈帧是否发送判断的
 * */
#include <time.h>
#include <math.h>
#include "main.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mac_task_init.h>
#include "commen.h"
#include "xparameters.h"
#include "xgpio.h"
#include "wire_order_creat.h"

void calculate_and_store_beam(u32 current_time_slot, u16 calculated_beam);

extern u8 my_node_id;
extern u8 neighber_node_id[4];
extern u8 p2p_role;
//extern u16 g_u16DestId;
extern u16 g_u16InitSrcId;

node_time_para my_time_para_test;
u32 micro_slot1;
u32 err_cnt = 0;

u8 node_net_state;
u8 loss_node[8]= {0};
u8 old_superframe_type;
u8 SCN_flag = 0;
u32 micro_slot_local = 99;
u32 slot_local = 99;
u8 state_change_flag = 1;
double test = 0;
u8 test_flag = 0;
u8 test_time = 0;
u8 speedlv = 0;
u32 u32ReportId = 0;
u8 log_f = 1;


// 全局环形缓冲区
static uint32_t current_slot = 0;
uint32_t u32complex_jishu = 0;

void mac_time_control()
{

    if(DT_state == my_node_para.my_node_state)
    {
    	my_time_para.slot_number  = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+4 + 0x1000);
    	my_time_para.complex_number = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+8 + 0x1000);
    	my_time_para.superframe_number = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+12 + 0x1000);
    	new_time.slot_number = my_time_para.slot_number + 3;
//    	my_time_para.superframe_number = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+16 + 0x1000);
//    	my_time_para.corres_node = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+20 + 0x1000);

//		u32ReportId = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+28 + 0x1000);

//		micro_slot1 = my_time_para.microslot_number;
    	if(my_time_para.slot_number == 199)
    	{
    		u32complex_jishu = u32complex_jishu + 1;
    	}

		if (new_time.slot_number >= 200)
		{
			new_time.complex_number = my_time_para.complex_number + new_time.slot_number / 200;
			new_time.slot_number %= 200;



			if (new_time.complex_number >= 100)
			{
				new_time.superframe_number = my_time_para.superframe_number + new_time.complex_number / 100;
				new_time.complex_number %= 100;

				if (new_time.superframe_number >= 5)
				{
					new_time.superframe_number %= 5;
				}

			}
		}
		else
		{
			new_time.superframe_number = my_time_para.superframe_number;
			new_time.complex_number = new_time.complex_number;
		}
    }
    else  //非初始化状态
    {
    	my_time_para.slot_number  = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+4 + 0x1000);
    	my_time_para.complex_number = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+8 + 0x1000);
    	my_time_para.superframe_number = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+12 + 0x1000);
    	new_time.slot_number = my_time_para.slot_number + 3;
//    	my_time_para.superframe_number = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+16 + 0x1000);
//    	my_time_para.corres_node = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+20 + 0x1000);

//		u32ReportId = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+28 + 0x1000);

//		micro_slot1 = my_time_para.microslot_number;

		if (new_time.slot_number >= 200)
		{
			new_time.complex_number = my_time_para.complex_number + new_time.slot_number / 200;
			new_time.slot_number %= 200;



			if (new_time.complex_number >= 100)
			{
				new_time.superframe_number = my_time_para.superframe_number + new_time.complex_number / 100;
				new_time.complex_number %= 100;

				if (new_time.superframe_number >= 5)
				{
					new_time.superframe_number %= 5;
					if(u8firstrx_flag == 1)
					{
						u8secondrx_flag =1;
					}
				}

			}
		}
		else
		{
			new_time.superframe_number = my_time_para.superframe_number;
			new_time.complex_number = new_time.complex_number;
		}

    }
}

void mac_zsm()
{
    int Return = 0;

	slot_jisuan = new_time.slot_number + new_time.complex_number*200 + new_time.superframe_number*100*200;

    switch (my_node_para.my_node_state)
    {
         case INIT_state:
             Return = mac_INIT_state_control();
             if (Return != KOS_SUCCESS) {
//            	 AOM_DebugInfo("mac_INIT_state_control error\n");
             }
             break;

        case SCAN_state:
            Return = mac_SCAN_state_control();
            if (Return != KOS_SUCCESS) {
//            	AOM_DebugInfo("mac_CS_state_control error\n");
            }
            break;


        case DT_state:
            Return = mac_DT_state_control();
			if (Return != KOS_SUCCESS)
			{
//				AOM_DebugInfo("mac_IS_state_control error\n");
			}
            break;

        default:

//        	AOM_DebugInfo("Unknown state: %d\n", my_node_para.my_node_state);
            break;
    }
}

int mac_INIT_state_control()
{

	ctrl_para.frame_flag = FRAME_UNKNOWN;  	//接收Hello帧
	ctrl_para.SR_flag = RADIO_IDLE;
	ctrl_para.speed_level = RATE_ruwang;
	ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
	ctrl_para.code_blocks = 1;
	my_node_para.my_node_state = SCAN_state;
	return KOS_SUCCESS;
}

int mac_SCAN_state_control()
{
	if((slot_jisuan == 99999)&&(my_node_para.par_id_2_flag == 1))
	{
		my_node_para.my_node_state = DT_state;
	}

	if((slot_jisuan > 0)&&(slot_jisuan < 90000))
	{
		//45s

		//扫描帧发送阶段，主节点发送，从节点接收
		if(my_node_para.my_node_role == CH_Node)
		{
			//发送
			ctrl_para.frame_flag = FRAME_HELLO;  	//扫描帧
			ctrl_para.SR_flag = RADIO_TX;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			ctrl_para.code_blocks = 1;
			ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
			return KOS_SUCCESS;



		}
		else if(my_node_para.my_node_role == MN_Node)
		{
			//接收
			ctrl_para.frame_flag = FRAME_RX_HELLO;  	//扫描帧
			ctrl_para.SR_flag = RADIO_RX;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			ctrl_para.code_blocks = 1;
			ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
			return KOS_SUCCESS;
		}
		else
		{
			//空闲
			ctrl_para.frame_flag = FRAME_UNKNOWN;  	//
			ctrl_para.SR_flag = RADIO_IDLE;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			ctrl_para.code_blocks = 1;
			ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
			return KOS_SUCCESS;
		}

	}
	else if((slot_jisuan >= 90000)&&(slot_jisuan < 96000))
	{
		//3s
		if((u8secondrx_flag == 1)&&(my_node_para.my_node_role == MN_Node))
		{
			u8secondrx_flag = 0;
			get_best_beam_pair();
		}
		if(my_node_para.my_node_role == CH_Node)
		{
			//接收
			ctrl_para.frame_flag = FRAME_RX_HELLO_ACK;  	//扫描帧反馈
			ctrl_para.SR_flag = RADIO_RX;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			ctrl_para.code_blocks = 1;
			ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
			return KOS_SUCCESS;



		}
		else if(my_node_para.my_node_role == MN_Node)
		{
			//发送
			ctrl_para.frame_flag = FRAME_HELLO_BACK;  	//扫描帧反馈
			ctrl_para.SR_flag = RADIO_TX;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			ctrl_para.code_blocks = 1;
			ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
			return KOS_SUCCESS;
		}
		else
		{
			//空闲
			ctrl_para.frame_flag = FRAME_UNKNOWN;  	//
			ctrl_para.SR_flag = RADIO_IDLE;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			ctrl_para.code_blocks = 1;
			ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
			return KOS_SUCCESS;
		}
	}
	else if((slot_jisuan >= 96000)&&(slot_jisuan < 100000))
	{

		if((u8Chfirstrx_flag == 1)&&(my_node_para.my_node_role == CH_Node))
		{
			u8Chfirstrx_flag = 2;

			get_best_beam_pair();
		}
		//2秒
		if(my_node_para.my_node_role == CH_Node)
		{
			//接收
			ctrl_para.frame_flag = FRAME_INTRA_SYNC;  	//信息同步
			ctrl_para.SR_flag = RADIO_TX;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			ctrl_para.code_blocks = 1;
			ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
			return KOS_SUCCESS;



		}
		else if(my_node_para.my_node_role == MN_Node)
		{
			//发送
			ctrl_para.frame_flag = FRAME_RX_INTRA_SYNC;  	//
			ctrl_para.SR_flag = RADIO_RX;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			ctrl_para.code_blocks = 1;
			ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
			return KOS_SUCCESS;
		}
		else
		{
			//空闲
			ctrl_para.frame_flag = FRAME_UNKNOWN;  	//
			ctrl_para.SR_flag = RADIO_IDLE;
			ctrl_para.speed_level = RATE_ruwang;
			ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
			ctrl_para.code_blocks = 1;
			ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
			return KOS_SUCCESS;
		}



	}
	else
	{
		ctrl_para.frame_flag = FRAME_UNKNOWN;  	//
		ctrl_para.SR_flag = RADIO_IDLE;
		ctrl_para.speed_level = RATE_ruwang;
		ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
		ctrl_para.code_blocks = 1;
		ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
		return KOS_SUCCESS;
	}



	if(log_f == 2)
	{
		ctrl_para.beam_num = 11;
	}
	calculate_and_store_beam(slot_jisuan,ctrl_para.beam_num);
}

// 计算并存储当前时隙的波束号
void calculate_and_store_beam(u32 current_time_slot, u16 calculated_beam)
{
    int buffer_index = current_time_slot % 5;
    beam_buffer[buffer_index] = calculated_beam;
    current_slot = current_time_slot + 1;
}




int mac_DT_state_control()
{
	if(u32complex_jishu % 3 == 0)
	{

		if(my_node_para.my_node_role == CH_Node)
		{
			if (new_time.slot_number == 0)
			{
				ctrl_para.frame_flag = FRAME_UNKNOWN;  	//
				ctrl_para.SR_flag = RADIO_IDLE;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 1;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
			else if(new_time.slot_number == 1)
			{
				ctrl_para.frame_flag = FRAME_NETCTRL;
				ctrl_para.SR_flag = RADIO_TX;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 1;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
			else if(new_time.slot_number == 2)
			{
				ctrl_para.frame_flag = FRAME_UNKNOWN;  	//
				ctrl_para.SR_flag = RADIO_IDLE;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 1;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;

			}
			else if(new_time.slot_number == 3)
			{
				ctrl_para.frame_flag = FRAME_UNKNOWN;  	//
				ctrl_para.SR_flag = RADIO_IDLE;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 1;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
			else if((new_time.slot_number < 199)&&(new_time.slot_number >= 4))
			{
				ctrl_para.frame_flag = FRAME_DATA;  	//
				ctrl_para.SR_flag = RADIO_TX;
				ctrl_para.speed_level = RATE_300M;
				ctrl_para.cascade = ZZW_NETDATA_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 23;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
		}
		else if(my_node_para.my_node_role == MN_Node)
		{
			if (new_time.slot_number == 0)
			{
				ctrl_para.frame_flag = FRAME_UNKNOWN;  	//
				ctrl_para.SR_flag = RADIO_IDLE;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 1;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
			else if(new_time.slot_number == 1)
			{
				ctrl_para.frame_flag = FRAME_RX_NETCTRLL;
				ctrl_para.SR_flag = RADIO_RX;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 1;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
			else if(new_time.slot_number == 2)
			{
				ctrl_para.frame_flag = FRAME_UNKNOWN;  	//
				ctrl_para.SR_flag = RADIO_IDLE;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 1;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
			else if(new_time.slot_number == 3)
			{
				ctrl_para.frame_flag = FRAME_UNKNOWN;  	//
				ctrl_para.SR_flag = RADIO_IDLE;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 1;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
			else if((new_time.slot_number < 199)&&(new_time.slot_number >= 4))
			{
				ctrl_para.frame_flag = FRAME_RX_DATA;  	//
				ctrl_para.SR_flag = RADIO_RX;
				ctrl_para.speed_level = RATE_300M;
				ctrl_para.cascade = ZZW_NETDATA_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 23;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
		}
	}
	else if((u32complex_jishu % 3 == 1)||(u32complex_jishu % 3 == 2))
	{
		//从发主收
		if(my_node_para.my_node_role == MN_Node)
		{
			if (new_time.slot_number == 0)
			{
				ctrl_para.frame_flag = FRAME_UNKNOWN;  	//
				ctrl_para.SR_flag = RADIO_IDLE;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 1;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
			else if(new_time.slot_number == 1)
			{
				ctrl_para.frame_flag = FRAME_NETCTRL;
				ctrl_para.SR_flag = RADIO_TX;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 1;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
			else if(new_time.slot_number == 2)
			{
				ctrl_para.frame_flag = FRAME_UNKNOWN;  	//
				ctrl_para.SR_flag = RADIO_IDLE;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 1;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
			else if(new_time.slot_number == 3)
			{
				ctrl_para.frame_flag = FRAME_UNKNOWN;  	//
				ctrl_para.SR_flag = RADIO_IDLE;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 1;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
			else if((new_time.slot_number < 199)&&(new_time.slot_number >= 4))
			{
				ctrl_para.frame_flag = FRAME_DATA;  	//
				ctrl_para.SR_flag = RADIO_TX;
				ctrl_para.speed_level = RATE_300M;
				ctrl_para.cascade = ZZW_NETDATA_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 23;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
		}
		else if(my_node_para.my_node_role == CH_Node)
		{
			if (new_time.slot_number == 0)
			{
				ctrl_para.frame_flag = FRAME_UNKNOWN;  	//
				ctrl_para.SR_flag = RADIO_IDLE;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 1;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
			else if(new_time.slot_number == 1)
			{
				ctrl_para.frame_flag = FRAME_RX_NETCTRLL;
				ctrl_para.SR_flag = RADIO_RX;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 1;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
			else if(new_time.slot_number == 2)
			{
				ctrl_para.frame_flag = FRAME_UNKNOWN;  	//
				ctrl_para.SR_flag = RADIO_IDLE;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 1;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
			else if(new_time.slot_number == 3)
			{
				ctrl_para.frame_flag = FRAME_UNKNOWN;  	//
				ctrl_para.SR_flag = RADIO_IDLE;
				ctrl_para.speed_level = RATE_ruwang;
				ctrl_para.cascade = ZZW_BASE_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 1;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
			else if((new_time.slot_number < 199)&&(new_time.slot_number >= 4))
			{
				ctrl_para.frame_flag = FRAME_RX_DATA;  	//
				ctrl_para.SR_flag = RADIO_RX;
				ctrl_para.speed_level = RATE_300M;
				ctrl_para.cascade = ZZW_NETDATA_LINK_SLOT_NUM;
				ctrl_para.code_blocks = 23;
				ctrl_para.beam_num = Mac_ReturnWaveBeamNo(my_node_para.my_node_id,my_node_para.my_node_state,my_node_para.my_node_role,slot_jisuan);
				return KOS_SUCCESS;
			}
		}

	}
	return KOS_SUCCESS;
}


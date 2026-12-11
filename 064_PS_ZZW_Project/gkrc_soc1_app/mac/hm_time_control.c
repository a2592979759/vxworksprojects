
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
#include <main.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//#include <sysLib.h>
//#include <taskLib.h>
//#include <semLib.h>
//#include <msgQLib.h>
//#include <vxWorks.h>
//#include <intLib.h>
//#include <commen.h>
#include <mac_com.h>
#include "commen.h"
#include "xparameters.h"
#include "task_init.h"
#include "math.h"
#include <sys/cdefs.h>
#include "xil_io.h"
#include "main.h"

//extern u8 node_state;
node_time_para my_time_para;
node_time_para new_time;
u32 cascade;
u8 frame_flag;
u32 speed_level;
u32 SR_flag;
u32 code_blocks;



extern u8 neighber_node_id[4];
extern neighber_node_information neighber_node_excel;
extern u8 p2p_role;
//extern u16 g_u16DestId;
extern u16 g_u16InitSrcId;
node_state_para my_state_para;
extern double floor (double);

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
u8 cnt_complex_num;



void mac_time_control()
{
    	//my_time_para.microslot_number  = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+4 + 0x1000);
    	my_time_para.slot_number = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+4 + 0x1000);
    	my_time_para.complex_number = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+8 + 0x1000);
    	my_time_para.superframe_number = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+12 + 0x1000);
    	//my_time_para.corres_node = Xil_In32(XPAR_AXI_BRAM_CTRL_1_S_AXI_BASEADDR+16 + 0x1000);
		if(my_time_para.complex_number == 1)
		{
			u8 nihao;
			nihao = 1;
		}


    	new_time.slot_number = my_time_para.slot_number + 3;
		// 处理时隙进位
		if (new_time.slot_number >= 200)
		{
			new_time.complex_number = my_time_para.complex_number + new_time.slot_number / 200;
			new_time.slot_number %= 200;

			// 处理复帧进位
			if (new_time.complex_number >= 10)
			{
				new_time.superframe_number =my_time_para.superframe_number + new_time.complex_number / 10;
				new_time.complex_number %= 10;

				if (new_time.superframe_number >= 8)
					{
						new_time.superframe_number %= 8;
					}
			}
		}
		else
		{
			new_time.complex_number = my_time_para.complex_number;
			new_time.superframe_number = my_time_para.superframe_number;
		}


}


/* 收发控制函数 */
void mac_SR_control()
{
    // 检查当前复帧是否等于本节点ID
	//发送
    if (new_time.complex_number == my_node_id)
    {

        if (new_time.slot_number < 10)
        {
        	//PS用收发标志位
        	frame_flag = 6;
        	//PL用标志位
        	SR_flag = 5;
        	//PL用速率档
        	speed_level = speed_control(speed_level_ctrl_model);
        	//PL用级联数据帧个数，控制帧级联为1
        	cascade = 1;
        	code_blocks = calculate_code_blocks(speed_level,cascade);


        }
        else
        {

        	speed_level = speed_control(speed_level_ctrl_model);

        	if((speed_level >=4)&&(speed_level <=9))
        	{
				//级联值
				cascade = cascade_control(cascade_ct_model);
				code_blocks = calculate_code_blocks(speed_level,cascade);
				if(cascade == 0)
				{
					//收发标志位
					//级联的中间时隙
					frame_flag = 99;
					SR_flag = 99;
					code_blocks = 0;

				}
				else
				{
					//收发标志位
					//级联的第一个时隙
					frame_flag = 5;
					SR_flag = 5;



				}
        	}
        	else if((speed_level >=2)&&(speed_level <=3))
        	{
				cascade = cascade_control1(cascade_ct_model);
				code_blocks = calculate_code_blocks(speed_level,cascade);
				if(cascade == 0)
				{
					//收发标志位
					//级联的中间时隙
					frame_flag = 99;
					SR_flag = 99;
					code_blocks = 0;
				}
				else
				{
					//收发标志位
					//级联的第一个时隙
					frame_flag = 5;
					SR_flag = 5;



				}
        	}

        }
    }
    //接收
    else
    {

        if (new_time.slot_number < 10)
        {
        	cascade = 1;
        	frame_flag = 7;
        	speed_level = speed_control(speed_level_ctrl_model);
        	SR_flag = 3;
        	//code_blocks = calculate_code_blocks(speed_level,cascade);
        }
        else
        {

        	speed_level = speed_control(speed_level_ctrl_model);

        	if((speed_level >=4)&&(speed_level <=9))
        	{
				cascade = cascade_control(cascade_ct_model);
				if(cascade == 0)
				{

					frame_flag = 99;
					SR_flag = 99;
				}
				else
				{

					frame_flag = 3;

					SR_flag = 3;
				}

			}
			else
			{
				cascade = cascade_control1(cascade_ct_model);
				if(cascade == 0)
				{

					frame_flag = 99;
					SR_flag = 99;
				}
				else
				{

					frame_flag = 3;

					SR_flag = 3;
				}
			}
        }
    }
}

/* 级联控制函数 */
uint32_t cascade_control(u32 link_slot)
{
    // 确保时隙在有效范围内（0-199）
    if (new_time.slot_number < 10 || new_time.slot_number > 199)
    {
        return 1; // 非后190个时隙，返回0
    }

//    // 第一部分：前10个单时隙（时隙10-19）
//    if (new_time.slot_number < 20)
//    {
//        return 1; // 每个时隙都输出1
//    }
//
//    // 第二部分：80个2级联时隙（时隙20-99）
//    if (new_time.slot_number < 100)
//    {
//        // 每两个时隙为一组：第一时隙输出2，第二时隙输出0
//        return ((new_time.slot_number - 20) % 2 == 0) ? 2 : 0;
//    }
    if ((new_time.slot_number >= 10) && (new_time.slot_number < 200))
    {
        // 第三部分：100个可修改时隙（时隙100-199）
        // 每10个时隙为一组：第一时隙输出link_slot值，其余输出0
    	if (link_slot == 1)
    	{
            return ((new_time.slot_number - 10) % (link_slot * 10) == 0) ? (link_slot * 10) : 0;
    	}
    	else if ((link_slot <=100) && (link_slot > 1))
    	{
    		return ((new_time.slot_number - 10) % link_slot == 0) ? link_slot : 0;
    	}
    	else
    	{
    		return ((new_time.slot_number - 10) % (1 * 10) == 0) ? (1 * 10) : 0;
    	}

    }

}

uint32_t cascade_control1(u32 link_slot)
{
    // 确保时隙在有效范围内（0-199）
    if (new_time.slot_number < 10 || new_time.slot_number > 199)
    {
        return 1; // 非后190个时隙，返回0
    }




    if ((new_time.slot_number >= 10)&&(new_time.slot_number <=199))
    {
        // 第三部分：100个可修改时隙（时隙100-199）
        // 每10个时隙为一组：第一时隙输出link_slot值，其余输出0
    	if (link_slot == 1)
    	{
            return ((new_time.slot_number - 10) % (link_slot * 3) == 0) ? (link_slot * 3) : 0;
    	}
    	else if ((link_slot <= 63) && (link_slot > 1))
    	{
    		return ((new_time.slot_number - 10) % ((link_slot + 1) * 3) == 0) ? ((link_slot + 1) * 3) : 0;
    	}
    	else
    	{
    		//0 or >63
    		return ((new_time.slot_number - 10) % (1 * 3) == 0) ? (1 * 3) : 0;
    	}

    }

}

uint32_t speed_control(int con_speed_control)
{
	if(con_speed_control == 1)
	{
		cnt_complex_num = new_time.superframe_number + 2;//2.9
		// 确保时隙在有效范围内（0-199）
		if (new_time.slot_number < 10)
		{
			return 1; // 非后190个时隙，返回1
		}
		else
		{

			return cnt_complex_num;
		}
	}
	else if(con_speed_control == 0)
	{
		cnt_complex_num = new_time.superframe_number + 2;//2.9
		// 确保时隙在有效范围内（0-199）
		if (new_time.slot_number < 10)
		{
			return 1; // 非后190个时隙，返回1
		}
		else
		{

			return cnt_complex_num;
		}

	}
	else if ((con_speed_control >1) && (con_speed_control <= 9))
	{
		if (new_time.slot_number < 10)
		{
			return 1; // 非后190个时隙，返回1
		}
		else
		{

			return con_speed_control;
		}
	}
	else
	{
		return 1;
	}


}

// 计算编码块个数的函数
int calculate_code_blocks(u32 speed_level, u32 cascade)
{
    // 处理速率档为yichang的情况
    if (speed_level < 1)
    {

        return -1; // 编码块个数固定为1
    }

	// 处理速率档为"4M-1"的情况
    if (speed_level == 1)
    {
        if (cascade != 1)
        {
            return -1; // 级联帧个数必须为1
        }
        return 1; // 编码块个数固定为1
    }

    // 处理速率档为"4M-2"或"8"的情况
    if ((speed_level == 2) || (speed_level == 3))
    {
        // 检查级联帧个数是否为3或3的倍数
        if (cascade < 3 || cascade % 3 != 0)
        {
            return 0; // 无效输入
        }
        else
        {
            // 通用计算公式：210.4 + k * 4152 * 8 / 190 = 级联帧个数 * 500
            double denominator = 4152 * 32 / 190.0; // 分母部分
            double numerator = cascade * 500.0 - 476.8; // 分子部分

            // 计算k值（浮点数）
            double k_double = numerator / denominator;

            // 处理可能的负值（公式约束下不应出现）
            if (k_double < 0) {
                k_double = 0;
            }
            int k_double1 = (int)k_double;
            // 向下取整返回整数k
            return k_double1;
        }

    }


    if ((speed_level == 4) || (speed_level == 5))
    {
        // 检查级联帧个数是否为3或3的倍数
        if (cascade < 1)
        {
            return 0; // 无效输入
        }
        else
        {
            // 通用计算公式：210.4 + k * 4152 * 8 / 190 = 级联帧个数 * 500
            double denominator = 4152 * 8 / 190.0; // 分母部分
            double numerator = cascade * 500.0 - 210.4; // 分子部分

            // 计算k值（浮点数）
            double k_double = numerator / denominator;

            // 处理可能的负值（公式约束下不应出现）
            if (k_double < 0) {
                k_double = 0;
            }
            int k_double1 = (int)k_double;

            return k_double1;
        }

    }

    if ((speed_level == 6) || (speed_level == 7))
    {
        // 检查级联帧个数是否为3或3的倍数
        if (cascade < 1)
        {
            return 0; // 无效输入
        }
        else
        {
            // 通用计算公式：210.4 + k * 4152 * 8 / 190 = 级联帧个数 * 500
            double denominator = 4152 * 3 / 190.0; // 分母部分
            double numerator = cascade * 500.0 - 157.4; // 分子部分

            // 计算k值（浮点数）
            double k_double = numerator / denominator;

            // 处理可能的负值（公式约束下不应出现）
            if (k_double < 0) {
                k_double = 0;
            }
            int k_double1 = (int)k_double;
            // 向下取整返回整数k
            return k_double1;
        }

    }

    if ((speed_level == 8) || (speed_level == 9))
    {
        // 检查级联帧个数是否为3或3的倍数
        if (cascade < 1)
        {
            return 0; // 无效输入
        }
        else
        {
            // 通用计算公式：210.4 + k * 4152 * 8 / 190 = 级联帧个数 * 500
            double denominator = 4152 * 1 / 190.0; // 分母部分
            double numerator = cascade * 500.0 - 130.0; // 分子部分

            // 计算k值（浮点数）
            double k_double = numerator / denominator;

            // 处理可能的负值（公式约束下不应出现）
            if (k_double < 0) {
                k_double = 0;
            }
            int k_double1 = (int)k_double;
            // 向下取整返回整数k
            return k_double1;
        }

    }

}

void hm_control_data_charge()
{
	if ((new_time.complex_number == 0) && (new_time.slot_number == 0))
	{
		if((speed_level_ct_param == 0) && (cascade_ct_param == 0))
		{
			speed_level_ctrl_model = ZZZ_RFS_speed_level_ctrl_model;
			cascade_ct_model = ZZW_RFS_link_slot;
		}
		else
		{
			if(speed_level_ct_param == speed_level_ctrl_model)
			{
					//not change
			}
			else
			{
				speed_level_ctrl_model = speed_level_ct_param;
			}

			if(cascade_ct_param == cascade_ct_model)
			{
					//not change
			}
			else
			{
				cascade_ct_model = cascade_ct_param;
			}
		}
	}


}

/*
void state_change(int systype)
{
	u8 system_type_now = systype;
	u8 useful_node_num;


	if(state_change_flag == 1)
	{
		if(my_state_para.superframe_type == 0)
		{
			//初始超帧
			//初始会进来（系统模式）
			if(system_type_now == 1)
			{
				//定向组网1
				node_state = SCN_state;
				micro_intrr_flag = 2;
			}
		}
		else
		{
		//非初始超帧
		if(system_type_now == 1)
		{
			//定向组网
			if(my_state_para.superframe_type == 1)
			{

				if(log_f == 1)
				{
					useful_node_num = MacRecordValidNodeNum();
				}
				else
				{
					useful_node_num = 1;
				}

				if(useful_node_num == neighber_node_id[3])
				{
					node_net_state = ALLDATA_STATE;
					node_state = NET_state;
					SCN_flag = 1;
				}
				else if (useful_node_num == 0)
				{
					node_net_state = WORK_STATE;
					node_state = SCN_state;

					SCN_flag = 0;//启动初始入网

				}
				else
				{

					
				}
			}
			else if (my_state_para.superframe_type == 2)
			{

				if(log_f == 1)
				{
					useful_node_num = MacRecordValidNodeNum();
				}
				else
				{
					useful_node_num = 1;
				}

				if(useful_node_num == neighber_node_id[3])
				{
					node_net_state = ALLDATA_STATE;
					node_state = NET_state;
				}

				else if (useful_node_num == 0)
				{
					node_net_state = WORK_STATE;
					node_state = SCN_state;
				}
				else
				{

					
				}
			}
			else
			{
				//AOM_DebugInfo("surperframe type err\n");
				
			}
				//AOM_DebugInfo("test_model:node_net_state = %d\n",node_net_state);
		}


	}

	my_state_para.system_type = system_type_now;
	my_state_para.node_net_state = node_net_state;
	my_state_para.node_state = node_state;
	//AOM_DebugInfo("superframe_type = %d,system_type = %d,node_net_state = %d,node_state = %d\n",my_state_para.superframe_type,system_type_now,node_net_state,node_state);
	//	AOM_DebugInfo("struct:superframe_type = %d,system_type = %d,node_net_state = %d\n\n",my_state_para.superframe_type,my_state_para.system_type,my_state_para.node_net_state);
	}
	else if (state_change_flag == 0)
	{
//		AOM_DebugInfo("not chufa\n");
	}
	else
	{
//		AOM_DebugInfo("error\n");
		
	}
	state_change_flag = 0;
}

u32 slot_control()
{
//	AOM_DebugInfo("slot contro:\n");
	u32 frame_flag = 99;
	u8 slot_state;
	u8 loss_node_num = 0;
	u8 loss_node_id[8] = {0};

	u32 complex_number_inlocal;
	complex_number_inlocal = my_time_para.complex_number - (my_time_para.corres_node - 1) * 60;

	MacGetLostNeighberId(&loss_node_num,loss_node_id);


	
	if(my_state_para.system_type == systype_net)
	{
		//组网通信模式

		if((my_state_para.superframe_type == 1) && (my_state_para.node_net_state == 1))
		{
			//入网超帧，且处在正常工作状态			
			
			if(SCN_flag == 0)
			{
				//首次进入入网超帧
//				AOM_DebugInfo("zrs: first SCN\n");
				slot_state = CONTROL_slot;
				u32 complex_frame_max = my_node_id * 60 - 1;
				u32 complex_frame_min = (my_node_id- 1) * 60;
				if((my_time_para.complex_number >= complex_frame_min) && (my_time_para.complex_number <= complex_frame_max))
				{
					//在本节点的入网时帧
					if(my_time_para.complex_number <= (complex_frame_max -3))
					{
						//扫描帧发送时隙
						if (my_time_para.microslot_number != micro_slot_local)
						{
							frame_flag = 6;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}
					else if(my_time_para.complex_number > (complex_frame_max -3))
					{
						//扫描反馈帧接收时隙
						if (my_time_para.microslot_number != micro_slot_local)
						{
							frame_flag = 9;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}

				}
				else
				{
//					AOM_DebugInfo("zrs: first2 SCN\n");
					//在其他节点的入网时帧
//					u32 complex_frame_max1 = ((int)(my_time_para.complex_number / 60) + 1) * 60 - 1;
//					u32 complex_frame_min1 = (int)(my_time_para.complex_number / 60) * 60;
					u32 complex_frame_max1 = (my_time_para.corres_node) * 60 - 1;
					u32 complex_frame_min1 = (my_time_para.corres_node - 1) * 60;
					if((my_time_para.complex_number <= (complex_frame_max1 -3)) &&(my_time_para.complex_number >= complex_frame_min1 ))
					{
						//扫描帧接收时隙
//						AOM_DebugInfo("zrs: first2 SCN\n");
						if (my_time_para.microslot_number != micro_slot_local)
						{
							frame_flag = 7;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}
					else if(my_time_para.complex_number == complex_frame_max1 - 2)
					{
						//扫描反馈帧发送时隙
						u8 reg = MacIfRecvSweepFrame(my_time_para.corres_node);
						if ((my_time_para.microslot_number != micro_slot_local) && ((my_node_id == 1) || (my_node_id == 3) ||(my_node_id == 6)) && (reg == 1))
						{
							frame_flag = 8;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}
					else if(my_time_para.complex_number == complex_frame_max1 - 1)
					{
						//扫描反馈帧发送时隙
						u8 reg = MacIfRecvSweepFrame(my_time_para.corres_node);
						if ((my_time_para.microslot_number != micro_slot_local) && ((my_node_id == 2) || (my_node_id == 5) ||(my_node_id == 7)) && (reg == 1))
						{
							frame_flag = 8;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
						
					}
					else if(my_time_para.complex_number == complex_frame_max1)
					{
						//扫描反馈帧发送时隙
						u8 reg = MacIfRecvSweepFrame(my_time_para.corres_node);
						if ((my_time_para.microslot_number != micro_slot_local) && ((my_node_id == 4) ||(my_node_id == 8)) && (reg == 1))
						{
							frame_flag = 8;
						}
//						else if ((my_time_para.microslot_number != micro_slot_local) && ((my_node_id != 4) ||(my_node_id != 8)))
//						{
//							frame_flag = 9;
//						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
						
					}
					else
					{
//						AOM_DebugInfo("SCN err\n\n");
						
					}
					
				}
				

			}
			else if (SCN_flag == 1)
			{
				//非初始入网超帧

				u32 complex_frame_max = my_node_id * 60 - 1;
				u32 complex_frame_min = (my_node_id - 1) * 60;
				
				s16 complex_frame_loss_max = -1;
				s16 complex_frame_loss_min = -1;
				s16 complex_frame_loss_max1 = -1;
				s16 complex_frame_loss_min1 = -1;
				s16 complex_frame_loss_max2 = -1;
				s16 complex_frame_loss_min2 = -1;
				
//				loss_node_id[0] = 1;
//				loss_node_num = 1;





				if(loss_node_num == 1)
				{
					complex_frame_loss_max = loss_node_id[0] *60 - 1;
					complex_frame_loss_min = (loss_node_id[0] - 1) * 60;	
				}
				else if (loss_node_num == 2)
				{
					complex_frame_loss_max = loss_node_id[0] *60 - 1;
					complex_frame_loss_min = (loss_node_id[0] - 1) * 60;	
					complex_frame_loss_max1 = loss_node_id[1] *60 - 1;
					complex_frame_loss_min1 = (loss_node_id[1] - 1) * 60;
				}
				else if(loss_node_num == 3)
				{
					complex_frame_loss_max = loss_node_id[0] *60 - 1;
					complex_frame_loss_min = (loss_node_id[0] - 1) * 60;	
					complex_frame_loss_max1 = loss_node_id[1] *60 - 1;
					complex_frame_loss_min1 = (loss_node_id[1] - 1) * 60;
					complex_frame_loss_max2 = loss_node_id[2] *60 - 1;
					complex_frame_loss_min2 = (loss_node_id[2] - 1) * 60;
					
				}
	
				
				if((my_time_para.complex_number >= complex_frame_min) && (my_time_para.complex_number <= complex_frame_max))
				{
					slot_state = CONTROL_slot;
					//在本节点的入网时帧
					if(my_time_para.complex_number <= (complex_frame_max -3))
					{
						//扫描帧发送时隙
						if (my_time_para.microslot_number != micro_slot_local)
						{
							frame_flag = 6;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}
					else
					{
						//扫描反馈帧接收时隙
						if (my_time_para.microslot_number != micro_slot_local)
						{
							frame_flag = 9;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}
					
					
				}
				else if((my_time_para.complex_number >= complex_frame_loss_min) && (my_time_para.complex_number <= complex_frame_loss_max) && (loss_node_num >= 1))
				{
					slot_state = CONTROL_slot;
					//掉网节点1的时帧里
					if(my_time_para.complex_number <= (complex_frame_loss_max -3))
					{
						//扫描帧接收时隙
						if (my_time_para.microslot_number != micro_slot_local)
						{
							frame_flag = 7;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}
					else if(my_time_para.complex_number == complex_frame_loss_max - 2)
					{
						//扫描反馈帧发送时隙
						u8 reg = MacIfRecvSweepFrame(my_time_para.corres_node);
						if ((my_time_para.microslot_number != micro_slot_local) && ((my_node_id == 1) || (my_node_id == 3) ||(my_node_id == 6)) && (reg == 1))
						{
							frame_flag = 8;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}
					else if(my_time_para.complex_number == complex_frame_loss_max - 1)
					{
						//扫描反馈帧发送时隙
						u8 reg = MacIfRecvSweepFrame(my_time_para.corres_node);
						if ((my_time_para.microslot_number != micro_slot_local) && ((my_node_id == 2) || (my_node_id == 5) ||(my_node_id == 7)) && (reg == 1))
						{
							frame_flag = 8;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
						
					}
					else if(my_time_para.complex_number == complex_frame_loss_max)
					{
						//扫描反馈帧发送时隙
						u8 reg = MacIfRecvSweepFrame(my_time_para.corres_node);
						if ((my_time_para.microslot_number != micro_slot_local) && ((my_node_id == 4) ||(my_node_id == 8)) && (reg == 1))
						{
							frame_flag = 8;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
						
					}
					else
					{
//						AOM_DebugInfo("SCN err\n\n");
						
					}
				}
				else if((my_time_para.complex_number >= complex_frame_loss_min1) && (my_time_para.complex_number <= complex_frame_loss_max1) && (loss_node_num >= 2))
				{
					slot_state = CONTROL_slot;
					//掉网节点2的时帧里
					if(my_time_para.complex_number <= (complex_frame_loss_max1 -3))
					{
						//扫描帧接收时隙
						if (my_time_para.microslot_number != micro_slot_local)
						{
							frame_flag = 7;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}
					else if(my_time_para.complex_number == complex_frame_loss_max1 - 2)
					{
						//扫描反馈帧发送时隙
						u8 reg = MacIfRecvSweepFrame(my_time_para.corres_node);
						if ((my_time_para.microslot_number != micro_slot_local) && ((my_node_id == 1) || (my_node_id == 3) ||(my_node_id == 6)) && (reg == 1))
						{
							frame_flag = 8;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}
					else if(my_time_para.complex_number == complex_frame_loss_max1 - 1)
					{
						//扫描反馈帧发送时隙
						u8 reg = MacIfRecvSweepFrame(my_time_para.corres_node);
						if ((my_time_para.microslot_number != micro_slot_local) && ((my_node_id == 2) || (my_node_id == 5) ||(my_node_id == 7)) && (reg == 1))
						{
							frame_flag = 8;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
						
					}
					else if(my_time_para.complex_number == complex_frame_loss_max1)
					{
						//扫描反馈帧发送时隙
						u8 reg = MacIfRecvSweepFrame(my_time_para.corres_node);
						if ((my_time_para.microslot_number != micro_slot_local) && ((my_node_id == 4) ||(my_node_id == 8)) && (reg == 1))
						{
							frame_flag = 8;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
						
					}
					else
					{
//						AOM_DebugInfo("SCN err\n\n");
						
					}
				}
				else if((my_time_para.complex_number >= complex_frame_loss_min2) && (my_time_para.complex_number <= complex_frame_loss_max2) && (loss_node_num >= 3))
				{
					slot_state = CONTROL_slot;
					//掉网节点3的时帧里
					if(my_time_para.complex_number <= (complex_frame_loss_max2 -3))
					{
						//扫描帧接收时隙
						if (my_time_para.microslot_number != micro_slot_local)
						{
							frame_flag = 7;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}
					else if(my_time_para.complex_number == complex_frame_loss_max2 - 2)
					{
						//扫描反馈帧发送时隙
						u8 reg = MacIfRecvSweepFrame(my_time_para.corres_node);
						if ((my_time_para.microslot_number != micro_slot_local) && ((my_node_id == 1) || (my_node_id == 3) ||(my_node_id == 6)) && (reg == 1))
						{
							frame_flag = 8;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}
					else if(my_time_para.complex_number == complex_frame_loss_max2 - 1)
					{
						//扫描反馈帧发送时隙
						u8 reg = MacIfRecvSweepFrame(my_time_para.corres_node);
						if ((my_time_para.microslot_number != micro_slot_local) && ((my_node_id == 2) || (my_node_id == 5) ||(my_node_id == 7)) && (reg == 1))
						{
							frame_flag = 8;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
						
					}
					else if(my_time_para.complex_number == complex_frame_loss_max2)
					{
						//扫描反馈帧发送时隙
						u8 reg = MacIfRecvSweepFrame(my_time_para.corres_node);
						if ((my_time_para.microslot_number != micro_slot_local) && ((my_node_id == 4) ||(my_node_id == 8)) && (reg == 1))
						{
							frame_flag = 8;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
						
					}
					else
					{
//						AOM_DebugInfo("SCN err\n\n");
						
					}
				}
				
				
				


				else
				{
					slot_state = DATA_slot;
					//在其他节点的数据时帧里


					if(complex_number_inlocal < 56)
//					if((my_time_para.complex_number %60) < 56)
					{
						//数据帧
//						if ((my_time_para.slot_number != slot_local) && ((my_time_para.slot_number % 8) == my_node_id -1))
						if ((my_time_para.slot_number != slot_local) && (my_time_para.slot_number == my_node_id -1))
						{
							frame_flag = 5;
						}
						else if((my_time_para.slot_number != slot_local) && (my_time_para.slot_number != my_node_id -1))
						{
							frame_flag = 3;
						}
						else
						{
							frame_flag = 99;
							
						}
						slot_local = my_time_para.slot_number;
					}
					//在其他节点的跟踪帧接收时隙
					else if((complex_number_inlocal == 56) ||(complex_number_inlocal == 57)||(complex_number_inlocal == 58))
//					else if(((my_time_para.complex_number %60) == 56) ||((my_time_para.complex_number %60) == 57)||((my_time_para.complex_number %60) == 58))
					{
						//跟踪帧接收时隙
						if (my_time_para.microslot_number != micro_slot_local)
						{
							frame_flag = 2;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}
					else if (complex_number_inlocal == 59)
					{
						//跟踪反馈帧发送时隙
						u8 reg = MacIfRecvTrackFrame(my_time_para.corres_node);
						if ((my_time_para.microslot_number != micro_slot_local) && (reg == 1) && (my_node_id == my_time_para.slot_number + 1))
						{
							frame_flag = 1;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}
					else
					{
//						AOM_DebugInfo("error1\n");
					}
					
				}


				
				if((my_node_id == 4) && (g_struMacWaveBeamNeighberTable[6].u8NodeNetState <= 1) && (loss_node_id[0] != 6) && (loss_node_id[1] != 6) && (loss_node_id[2] !=6))
				{
					if((my_time_para.corres_node == 6) || (my_time_para.corres_node == 7)|| (my_time_para.corres_node == 8))
					{
						frame_flag = 99;
					}
				}
				if((my_node_id == 5) && (g_struMacWaveBeamNeighberTable[7].u8NodeNetState <= 1)&& (loss_node_id[0] != 7) && (loss_node_id[1] != 7) )
				{
					if((my_time_para.corres_node == 6) || (my_time_para.corres_node == 7)|| (my_time_para.corres_node == 8))
					{
						frame_flag = 99;
					}
				}
				if((my_node_id == 6) && (g_struMacWaveBeamNeighberTable[4].u8NodeNetState <= 1)&& (loss_node_id[0] != 4) && (loss_node_id[1] != 4) && (loss_node_id[2] !=4))
				{
					if((my_time_para.corres_node == 1) || (my_time_para.corres_node == 2)|| (my_time_para.corres_node == 4))
					{
						frame_flag = 99;
					}
				}
				if((my_node_id == 6) && (g_struMacWaveBeamNeighberTable[8].u8NodeNetState <= 1)&& (loss_node_id[0] != 8) && (loss_node_id[1] != 8) && (loss_node_id[2] !=8))
				{
					if((my_time_para.corres_node == 8))
					{
						frame_flag = 99;
					}
				}
				if((my_node_id == 6) && (g_struMacWaveBeamNeighberTable[7].u8NodeNetState <= 1)&& (loss_node_id[0] != 7) && (loss_node_id[1] != 7) && (loss_node_id[2] !=7))
				{
					if((my_time_para.corres_node == 7) || (my_time_para.corres_node == 5))
					{
						frame_flag = 99;
					}
				}
				if((my_node_id == 7) && (g_struMacWaveBeamNeighberTable[6].u8NodeNetState <= 1)&& (loss_node_id[0] != 6) && (loss_node_id[1] != 6) && (loss_node_id[2] !=6))
				{
					if((my_time_para.corres_node == 6) || (my_time_para.corres_node == 4))
					{
						frame_flag = 99;
					}
				}
				if((my_node_id == 7) && (g_struMacWaveBeamNeighberTable[8].u8NodeNetState <= 1)&& (loss_node_id[0] != 8) && (loss_node_id[1] != 8) && (loss_node_id[2] !=8))
				{
					if((my_time_para.corres_node == 8))
					{
						frame_flag = 99;
					}
				}
				if((my_node_id == 7) && (g_struMacWaveBeamNeighberTable[5].u8NodeNetState <= 1)&& (loss_node_id[0] != 5) && (loss_node_id[1] != 5) && (loss_node_id[2] !=5))
				{
					if((my_time_para.corres_node == 5) || (my_time_para.corres_node == 3))
					{
						frame_flag = 99;
					}
				}
				if((my_node_id == 8) && (g_struMacWaveBeamNeighberTable[6].u8NodeNetState <= 1)&& (loss_node_id[0] != 6) && (loss_node_id[1] != 6))
				{
					if((my_time_para.corres_node == 6) || (my_time_para.corres_node == 4))
					{
						frame_flag = 99;
					}
				}
				if((my_node_id == 8) && (g_struMacWaveBeamNeighberTable[7].u8NodeNetState <= 1)&& (loss_node_id[0] != 7) && (loss_node_id[1] != 7))
				{
					if((my_time_para.corres_node == 7) || (my_time_para.corres_node == 5))
					{
						frame_flag = 99;
					}
				}	





			}//非初始入网超帧

			else
			{
//				AOM_DebugInfo("error\n");
				
			}
		}




		else
		{

			//数传超帧
			u32 complex_frame_max = my_node_id * 60 - 1;
			u32 complex_frame_min = (my_node_id - 1) * 60;
			if((my_time_para.complex_number >= complex_frame_min) && (my_time_para.complex_number <= complex_frame_max))
			{
				slot_state = DATA_slot;
				//在本地节点的数据时帧里
				if(complex_number_inlocal < 56)
				{
					//数据帧
//					AOM_DebugInfo("data1 trans superframe\n");
//					AOM_DebugInfo("shuju frame\n");
					if ((my_time_para.slot_number != slot_local) && (my_time_para.slot_number == my_node_id -1))
					{
						frame_flag = 5;
//						AOM_DebugInfo("shuju frame 5\n");
					}
					else if((my_time_para.slot_number != slot_local) && (my_time_para.slot_number != my_node_id -1))
					{
//						AOM_DebugInfo("shuju frame 3\n");
						frame_flag = 3;
					}
					else
					{
						frame_flag = 99;
//						AOM_DebugInfo("same slot 99\n");
						
					}
//					AOM_DebugInfo("data1 trans superframe:%d\n",frame_flag);
					slot_local = my_time_para.slot_number;
				}
				else if((complex_number_inlocal == 56) ||(complex_number_inlocal == 57)||(complex_number_inlocal == 58))
				{
					//跟踪帧发送时帧
					if (my_time_para.microslot_number != micro_slot_local)
					{
						frame_flag = 4;
					}
					else
					{
						frame_flag = 99;
					}
//					AOM_DebugInfo("data1 trans superframe:%d\n",frame_flag);
					micro_slot_local = my_time_para.microslot_number;
				}
				else if (complex_number_inlocal == 59)
				{
					//跟踪反馈帧接收时隙
					if (my_time_para.microslot_number != micro_slot_local)
					{
						frame_flag = 0;
					}
					else
					{
						frame_flag = 99;
					}
					micro_slot_local = my_time_para.microslot_number;
				}
				else
				{
//					AOM_DebugInfo("error1\n");
				}
				
			}
			else
			{
				slot_state = DATA_slot;
				//在其他节点的数据时帧里
				if(complex_number_inlocal < 56)
				{
					//数据帧
					
					if ((my_time_para.slot_number != slot_local) && (my_time_para.slot_number == my_node_id -1))
					{
						frame_flag = 5;
					}
					else if((my_time_para.slot_number != slot_local) && (my_time_para.slot_number != my_node_id -1))
					{
						frame_flag = 3;
					}
					else
					{
						frame_flag = 99;
						
					}
//					AOM_DebugInfo("data2 trans superframe:%d\n",frame_flag);
					slot_local = my_time_para.slot_number;
				}
				//在其他节点的跟踪帧接收时隙
				else if((complex_number_inlocal == 56) ||(complex_number_inlocal == 57)||(complex_number_inlocal == 58))
				{
					//跟踪帧接收时隙
					if (my_time_para.microslot_number != micro_slot_local)
					{
						frame_flag = 2;
					}
					else
					{
						frame_flag = 99;
					}
					micro_slot_local = my_time_para.microslot_number;
				}
				else if (complex_number_inlocal == 59)
				{
					//跟踪反馈帧发送时隙
					u8 reg = MacIfRecvTrackFrame(my_time_para.corres_node);
					if ((my_time_para.microslot_number != micro_slot_local) && (reg == 1) && (my_node_id == my_time_para.slot_number + 1))
					{
						frame_flag = 1;
					}
					else
					{
						frame_flag = 99;
					}
					micro_slot_local = my_time_para.microslot_number;
				}
				else
				{
//					AOM_DebugInfo("error1\n");
				}
			}


			if(my_time_para.superframe_number == 0)
			{
				if((my_node_id == 1) && (g_struMacWaveBeamNeighberTable[4].u8NodeNetState <= 1))
				{
					if((my_time_para.corres_node == 2) && (g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[2] != 2))
					{
						frame_flag = 99;
					}
					if(my_time_para.corres_node == 4)
					{
						frame_flag = 99;
					}
					if((my_time_para.corres_node == 6) && (g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[6] != 2))
					{
						frame_flag = 99;
					}
				}

				if((my_node_id == 2) && (g_struMacWaveBeamNeighberTable[4].u8NodeNetState <= 1))
				{
//					if((my_time_para.corres_node == 1) || (my_time_para.corres_node == 4) || (my_time_para.corres_node == 6))
//					{
//						frame_flag = 99;
//					}
					if((my_time_para.corres_node == 1) && (g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[1] != 2))
					{
						frame_flag = 99;
					}
					if(my_time_para.corres_node == 4)
					{
						frame_flag = 99;
					}
					if((my_time_para.corres_node == 6) && (g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[6] != 2))
					{
						frame_flag = 99;
					}


				}

				if((my_node_id == 3) && (g_struMacWaveBeamNeighberTable[5].u8NodeNetState <= 1))
				{
//					if((my_time_para.corres_node == 5) || (my_time_para.corres_node == 7))
//					{
//						frame_flag = 99;
//					}
					if((my_time_para.corres_node == 7) && (g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[7] != 2))
					{
						frame_flag = 99;
					}
					if(my_time_para.corres_node == 5)
					{
						frame_flag = 99;
					}


				}
				if((my_node_id == 4) && (g_struMacWaveBeamNeighberTable[6].u8NodeNetState <= 1))
				{
//					if((my_time_para.corres_node == 6) || (my_time_para.corres_node == 7)|| (my_time_para.corres_node == 8))
//					{
//						frame_flag = 99;
//					}
					if((my_time_para.corres_node == 7) && (g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[7] != 2))
					{
						frame_flag = 99;
					}
					if(my_time_para.corres_node == 6)
					{
						frame_flag = 99;
					}
					if((my_time_para.corres_node == 8) && (g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[8] != 2))
					{
						frame_flag = 99;
					}

				}
				if((my_node_id == 5) && (g_struMacWaveBeamNeighberTable[7].u8NodeNetState <= 1))
				{
//					if((my_time_para.corres_node == 6) || (my_time_para.corres_node == 7)|| (my_time_para.corres_node == 8))
//					{
//						frame_flag = 99;
//					}
					if((my_time_para.corres_node == 6) && (g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[6] != 2))
					{
						frame_flag = 99;
					}
					if(my_time_para.corres_node == 7)
					{
						frame_flag = 99;
					}
					if((my_time_para.corres_node == 8) && (g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[8] != 2))
					{
						frame_flag = 99;
					}


				}
				if((my_node_id == 6) && (g_struMacWaveBeamNeighberTable[4].u8NodeNetState <= 1))
				{
//					if((my_time_para.corres_node == 1) || (my_time_para.corres_node == 2)|| (my_time_para.corres_node == 4))
//					{
//						frame_flag = 99;
//					}
					if((my_time_para.corres_node == 1) && (g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[1] != 2))
					{
						frame_flag = 99;
					}
					if(my_time_para.corres_node == 4)
					{
						frame_flag = 99;
					}
					if((my_time_para.corres_node == 2) && (g_struMacWaveBeamNeighberTable[4].au8NeigerConnectStatus[2] != 2))
					{
						frame_flag = 99;
					}


				}
				if((my_node_id == 6) && (g_struMacWaveBeamNeighberTable[8].u8NodeNetState <= 1))
				{
//					if((my_time_para.corres_node == 8) || (my_time_para.corres_node == 7))
//					{
//						frame_flag = 99;
//					}
					if((my_time_para.corres_node == 7) && (g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[7] != 2))
					{
						frame_flag = 99;
					}
					if(my_time_para.corres_node == 8)
					{
						frame_flag = 99;
					}



				}
				if((my_node_id == 6) && (g_struMacWaveBeamNeighberTable[7].u8NodeNetState <= 1))
				{
//					if((my_time_para.corres_node == 7) || (my_time_para.corres_node == 5)|| (my_time_para.corres_node == 8))
//					{
//						frame_flag = 99;
//					}
					if((my_time_para.corres_node == 8) && (g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[8] != 2))
					{
						frame_flag = 99;
					}
					if(my_time_para.corres_node == 7)
					{
						frame_flag = 99;
					}
					if((my_time_para.corres_node == 5) && (g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[5] != 2))
					{
						frame_flag = 99;
					}


				}
				if((my_node_id == 7) && (g_struMacWaveBeamNeighberTable[6].u8NodeNetState <= 1))
				{
//					if((my_time_para.corres_node == 6) || (my_time_para.corres_node == 8)|| (my_time_para.corres_node == 4))
//					{
//						frame_flag = 99;
//					}
					if((my_time_para.corres_node == 8) && (g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[8] != 2))
					{
						frame_flag = 99;
					}
					if(my_time_para.corres_node == 6)
					{
						frame_flag = 99;
					}
					if((my_time_para.corres_node == 4) && (g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[4] != 2))
					{
						frame_flag = 99;
					}


				}
				if((my_node_id == 7) && (g_struMacWaveBeamNeighberTable[8].u8NodeNetState <= 1))
				{
//					if((my_time_para.corres_node == 6) || (my_time_para.corres_node == 8))
//					{
//						frame_flag = 99;
//					}
					if((my_time_para.corres_node == 6) && (g_struMacWaveBeamNeighberTable[8].au8NeigerConnectStatus[6] != 2))
					{
						frame_flag = 99;
					}
					if(my_time_para.corres_node == 8)
					{
						frame_flag = 99;
					}




				}
				if((my_node_id == 7) && (g_struMacWaveBeamNeighberTable[5].u8NodeNetState <= 1))
				{
//					if((my_time_para.corres_node == 5) || (my_time_para.corres_node == 3))
//					{
//						frame_flag = 99;
//					}
					if((my_time_para.corres_node == 3) && (g_struMacWaveBeamNeighberTable[5].au8NeigerConnectStatus[3] != 2))
					{
						frame_flag = 99;
					}
					if(my_time_para.corres_node == 5)
					{
						frame_flag = 99;
					}


				}
				if((my_node_id == 8) && (g_struMacWaveBeamNeighberTable[6].u8NodeNetState <= 1))
				{
//					if((my_time_para.corres_node == 6) || (my_time_para.corres_node == 7) || (my_time_para.corres_node == 4))
//					{
//						frame_flag = 99;
//					}
					if((my_time_para.corres_node == 7) && (g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[7] != 2))
					{
						frame_flag = 99;
					}
					if(my_time_para.corres_node == 6)
					{
						frame_flag = 99;
					}
					if((my_time_para.corres_node == 4) && (g_struMacWaveBeamNeighberTable[6].au8NeigerConnectStatus[4] != 2))
					{
						frame_flag = 99;
					}

				}
				if((my_node_id == 8) && (g_struMacWaveBeamNeighberTable[7].u8NodeNetState <= 1))
				{
//					if((my_time_para.corres_node == 7) || (my_time_para.corres_node == 6) || (my_time_para.corres_node == 5))
//					{
//						frame_flag = 99;
//					}
					if((my_time_para.corres_node == 6) && (g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[6] != 2))
					{
						frame_flag = 99;
					}
					if(my_time_para.corres_node == 7)
					{
						frame_flag = 99;
					}
					if((my_time_para.corres_node == 5) && (g_struMacWaveBeamNeighberTable[7].au8NeigerConnectStatus[5] != 2))
					{
						frame_flag = 99;
					}



				}
			}


		}






	}
	else if (my_state_para.system_type == systype_p2p)
	{
		//点对点模式
//		AOM_DebugInfo("my_state_para.superframe_type = %d\n",my_state_para.superframe_type);
//		AOM_DebugInfo("my_state_para.node_net_state = %d\n",my_state_para.node_net_state);
		if((my_state_para.superframe_type == 1) && (my_state_para.node_net_state == 1))
		{
			//入网超帧，且处在正常工作状态			

			
			if(SCN_flag == 0)
			{
				//首次进入入网超帧
//				AOM_DebugInfo("zrs: first SCN\n");
				slot_state = CONTROL_slot;
				u32 complex_frame_max = my_node_id * 60 - 1;
				u32 complex_frame_min = (my_node_id- 1) * 60;
				if((my_time_para.complex_number >= complex_frame_min) && (my_time_para.complex_number <= complex_frame_max))
				{
					//在本节点的入网时帧
					if(my_time_para.complex_number <= (complex_frame_max -3))
					{
						//扫描帧发送时隙
						if (my_time_para.microslot_number != micro_slot_local)
						{
							frame_flag = 6;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}
					else if(my_time_para.complex_number > (complex_frame_max -3))
					{
						//扫描反馈帧接收时隙
						if (my_time_para.microslot_number != micro_slot_local)
						{
							frame_flag = 9;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}

				}
				else
				{
//					AOM_DebugInfo("zrs: first2 SCN\n");
					//在其他节点的入网时帧
					u32 complex_frame_max1 = (my_time_para.corres_node) * 60 - 1;
					u32 complex_frame_min1 = (my_time_para.corres_node - 1) * 60;
					if((my_time_para.complex_number <= (complex_frame_max1 -3)) &&(my_time_para.complex_number >= complex_frame_min1 ))
					{
						//扫描帧接收时隙
//						AOM_DebugInfo("zrs: first2 SCN\n");
						if (my_time_para.microslot_number != micro_slot_local)
						{
							frame_flag = 7;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}
					else if(my_time_para.complex_number == complex_frame_max1 - 2)
					{
						//扫描反馈帧发送时隙
						u8 reg = MacIfRecvSweepFrame(my_time_para.corres_node);
						if ((my_time_para.microslot_number != micro_slot_local) && ((my_node_id == 1) || (my_node_id == 3) ||(my_node_id == 6)) && (reg == 1))
						{
							frame_flag = 8;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
					}
					else if(my_time_para.complex_number == complex_frame_max1 - 1)
					{
						//扫描反馈帧发送时隙
						u8 reg = MacIfRecvSweepFrame(my_time_para.corres_node);
						if ((my_time_para.microslot_number != micro_slot_local) && ((my_node_id == 2) || (my_node_id == 5) ||(my_node_id == 7)) && (reg == 1))
						{
							frame_flag = 8;
						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
						
					}
					else if(my_time_para.complex_number == complex_frame_max1)
					{
						//扫描反馈帧发送时隙
						u8 reg = MacIfRecvSweepFrame(my_time_para.corres_node);
						if ((my_time_para.microslot_number != micro_slot_local) && ((my_node_id == 4) ||(my_node_id == 8)) && (reg == 1))
						{
							frame_flag = 8;
						}
//						else if ((my_time_para.microslot_number != micro_slot_local) && ((my_node_id != 4) ||(my_node_id != 8)))
//						{
//							frame_flag = 9;
//						}
						else
						{
							frame_flag = 99;
						}
						micro_slot_local = my_time_para.microslot_number;
						
					}
					else
					{
//						AOM_DebugInfo("SCN err\n\n");
						
					}
					
				}


				

			}
		}
		else if((my_state_para.superframe_type == 2) && (my_state_para.node_net_state == 1))
		{
			frame_flag = 10;
			speedlv = 4;
		}
		else
		{
			if(p2p_role == send_node)
			{
				slot_state = DATA_slot;
				if (my_time_para.slot_number != slot_local) 
				{
					frame_flag = 5;
//					test = test + 1;
//					if(test >= 8)
//					{
//						test = 0;
//						frame_flag = 3;
//					}
				}
				else
				{
					frame_flag = 99;
					
				}


				slot_local = my_time_para.slot_number;
			}
			else if(p2p_role == rec_node)
			{
				slot_state = DATA_slot;
				if (my_time_para.slot_number != slot_local) 
				{
					frame_flag = 3;
				}
				else
				{
					frame_flag = 99;
				}
				slot_local = my_time_para.slot_number;
			}
			else
			{
//				AOM_DebugInfo("node to node error\n");
			}
		}
//		AOM_DebugInfo("now_slot_control1:frame_flag = %d\n",frame_flag);
	}
	else if(my_state_para.system_type == systype_direc)
	{

		frame_flag = directional();

		
	}
	else
	{
		//		return Error;
	}
//	AOM_DebugInfo("my_state_para.node_state = %d\n",my_state_para.node_state);
//	if((my_state_para.node_state == SCN_state) && (my_state_para.superframe_type == 2) && (my_state_para.system_type == 1))
//	{
//		//组网模式节点没有一个邻节点
//		frame_flag = 99;
//	}
//
//	if((my_state_para.node_state == SCN_state) && (my_state_para.superframe_type == 2) && (my_state_para.system_type == 2))
//	{
//		//点对点模式节点没有一个邻节点
//		frame_flag = 99;
//	}


	my_state_para.slot_type = slot_state;
	return frame_flag;
}

/*******************************************************************************
* 函数名称: slot_type
*
* 功能说明: 时隙类型，用来判决收到的帧是否符合当前时间线的帧。
* 输入：无
* 输出：slot_type = 1:CONTROL_slot
* 输出：slot_type = 2:DATA_slot
*******************************************************************************/






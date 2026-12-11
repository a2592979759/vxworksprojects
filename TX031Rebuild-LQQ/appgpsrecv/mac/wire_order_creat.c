/*
 * wire_order_creat.c
 *
 *  Created on: 2023年9月13日
 *      Author: Renee1
 */
#include <stdio.h>
#include <stdint.h>
#include "string.h"
#include "wire_order_creat.h"
#include "ap_getcmd.h"
#include "CRC.h"
#include "main.h"
#include "xparameters.h"
#include "xil_io.h"
#include "ap_getcmd.h"
#include "string.h"
extern node_time_para my_time_para;


#define COMMAND_LENGTH_10BYTE 13
#define COMMAND_LENGTH_22BYTE 22
#define COMMAND_LENGTH_4BYTE  4
#define XPAR_BRAM_0_BASEADDR_chang    0x40001000
#define XPAR_BRAM_1_ADDR_0x12_header  0x40001004
#define XPAR_BRAM_1_ADDR_0x12         0x4000101C//末尾
#define XPAR_BRAM_1_ADDR_0x21_header  0x40001020
#define XPAR_BRAM_1_ADDR_0x21         0x40001038
#define XPAR_BRAM_1_ADDR_0x3C_header  0x4000103C
#define XPAR_BRAM_1_ADDR_0x3C_1       0x40001054
#define XPAR_BRAM_1_ADDR_0x3C_2       0x4000106C
#define XPAR_BRAM_1_ADDR_0x3C_3       0x40001084
#define XPAR_BRAM_1_ADDR_0x3C_4       0x4000109C
#define XPAR_BRAM_1_ADDR_0x41_header  0x400010A0
#define XPAR_BRAM_1_ADDR_0x41         0x400010B4

int counter_microslot_number = 0;
int counter_slot_number = 0;
int last_slot_number = 0;
int actual_beam_num;
extern ControlParams ctrl_para;
extern u8 wire_control;
u8 wire_control_cnt = 0;
u8 wire_control_flag = 0;
extern u8 tem_cnt_flag;
u8 temp_flag;
u8 wire_control_cnt;
BestBeamPairManager manager;

void CCreate(int wire_dire_flag, int node_role, int beam_number, int slot_flag)
{
//	my_time_para.microslot_number += 1;
//	if(my_time_para.microslot_number == 8)
//	{
//		my_time_para.microslot_number = 0;
//		my_time_para.slot_number += 1;
//		if(my_time_para.slot_number == 8)
//		{
//			my_time_para.slot_number = 0;
//		}
//	}
	SCommand(wire_dire_flag,node_role,my_time_para.complex_number,my_time_para.slot_number);
	BCommand(wire_dire_flag,node_role,beam_number,slot_flag);

}

/***********************************
 *         状态指令生成
 * 输入：
 *
************************************/
int SCommand(int wire_dire_flag, int node_role, int slot_number, int microslot_number)
{
	assign_0x12(wire_dire_flag,node_role,counter_microslot_number);
	assign_0x21(wire_dire_flag,node_role,counter_microslot_number);
	assign_0x3C(wire_dire_flag,node_role,counter_slot_number,microslot_number);
	counter_microslot_number += 1;
	if(counter_microslot_number == 3)
	{
		counter_microslot_number = 0;

	}

	if(last_slot_number != slot_number)
	{
		counter_slot_number += 1;
		last_slot_number = slot_number;
	}
	else if (last_slot_number == slot_number)
	{
//		printf("same slot_number\n");

	}
	else
	{
//		printf("SCommand err\n");
	}

	if(counter_slot_number == 3)
	{
		counter_slot_number = 0;

	}
	return KOS_SUCCESS;
}

/***********************************
 *         波束指令生成
 * 输入：
 *
************************************/
int BCommand(int wire_dire_flag, int node_role, int beam_number, int slot_flag)
{
    unsigned char command_head[3] = {0};
    unsigned char command[24] = {0};
    int wire_num = 0;
    int SR_flag = slot_flag;
    int i = 0;
    (void)i;
    if (wire_dire_flag == 1)
    {
        // 根据波束编号和收发标志位生成预存波束快速装载指令（0x41）
    	command[0] = 0x41;
    	command[1] = (unsigned char)wire_dire_flag;
        wire_num = getWireNum(wire_dire_flag,node_role, beam_number,slot_flag);
        command[2] = (unsigned char)wire_num;	//1
//        command[2] = 3;
        command[3] = (unsigned char)SR_flag;

//    	int len = XPAR_BRAM_1_ADDR_0x41_header - XPAR_BRAM_1_ADDR_0x3C_4;
//    	for(int i = 0; i < len; i++)
//    	{
//
//
//    		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_4 + i, command_head[3-i]);
//
//    	}

        // 填充数据长度为10Byte的部分
        assign_0x41(command,actual_beam_num,node_role);
        memcpy((unsigned int*)XPAR_BRAM_1_ADDR_0x3C_4,&command[0],24);
        // 打印指令参数
//        printf("Command_head(0x41): ");
//        for (int i = 0; i < COMMAND_LENGTH_4BYTE; i++)
//        {
//            printf("%02X ", command_head[i]);
//        }
//        printf("\n");
//        // 打印指令数据
//        printf("Command(0x41): ");
//        if((command[11] == 0x00) &&(command[12] == 0xf9) && (command[13] == 0x2c))
//        {
////        	printf("%02X \n\n", command[12]);
////        	printf("%02X \n\n", command[13]);
//			for (int i = 4; i <= COMMAND_LENGTH_10BYTE; i++)
//			{
//				printf("%02X ", command[i]);
//			}
//        }
//        for (int i = 4; i < COMMAND_LENGTH_10BYTE; i++)
//        {
//            printf("%02X \n\n", command[i]);
//        }
//        printf("\n");
    }
    else
    {
        // 根据波束编号和收发标志位以及上位机下发的相关参数生成波束更新指令（0x22）
    	command_head[0] = 0x22;
        command_head[1] = (unsigned char)wire_dire_flag;
        wire_num = getWireNum(wire_dire_flag,node_role, beam_number,slot_flag);
        command_head[2] = (unsigned char)wire_num;
//        command_head[3] = (unsigned char)SR_flag;

    	int len = XPAR_BRAM_1_ADDR_0x41_header - XPAR_BRAM_1_ADDR_0x3C_4;
    	for(int i = 0; i < len; i++)
    	{


    		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_4 + i, command_head[i]);

    	}

        assign_0x22(command,beam_number,node_role);
        // 填充数据长度为22Byte的部分


        // 打印指令参数
//        printf("Command_head(0x22): ");
//        for (int i = 0; i < COMMAND_LENGTH_4BYTE; i++)
//        {
//            printf("%02X ", command_head[i]);
//        }
//        printf("\n");
//        // 打印指令数据
//        printf("Command(0x22): ");
//        for (int i = 0; i < COMMAND_LENGTH_22BYTE; i++)
//        {
//            printf("%02X ", command[i]);
//        }
//        printf("\n");

    }

//    printf("Command(0x41): ");
//    for (int i = 0; i < 26; i++)
//    {
//    	char* data;
//    	data = XPAR_BRAM_1_ADDR_0x3C_4;
//        printf("%02X ", data[i]);
//    }
//    printf("\n");

    return KOS_SUCCESS;
}

int getWireNum0x12(int node_role,int counter_microslot_number)
{
	int wire_num = 0;


	if (node_role == Ground_Slave_Node)
	{
		wire_num = 0;
	}
	else if (node_role == Ground_Master_Node)
	{
		wire_num = 1;
	}
	else if (node_role== Aerial_Node)
	{
		if(counter_microslot_number % 3 == 0)
		{
			wire_num = 1;
		}
		else if (counter_microslot_number % 3 == 1)
		{
			wire_num = 2;
		}
		else if (counter_microslot_number % 3 == 2)
		{
			wire_num = 3;
		}
		else
		{
			wire_num = Wire_Failure;
		}
	}
    else
    {
        wire_num = Wire_Failure;  // 非法角色
    }

	return wire_num;
}


int getWireNum(int wire_dire_flag, int node_role, int beam_number, int slot_flag)
{
    int wire_num = 0;

    if (node_role == Ground_Slave_Node)
    {
        wire_num = 0;
    }
    else if (node_role == Ground_Master_Node)
    {
        wire_num = 1;
    }
    else if (node_role== Aerial_Node)
    {
    	if((wire_dire_flag == 1) && (slot_flag ==Trans ))
    	{
			if ((beam_number <= 21) && (beam_number > 0))
			{
				wire_num = Wire_1;
				actual_beam_num = beam_number - 1;
			}
			else if ((beam_number <= 42) && (beam_number > 21))
			{
				wire_num = Wire_2;
				actual_beam_num = beam_number - 22;
			}
			else if ((beam_number <= 63) && (beam_number > 42))
			{
				wire_num = Wire_3;
				actual_beam_num = beam_number - 43;
			}
			else
			{
				wire_num = Wire_Failure;//不需要转变天线
			}
    	}
    	else if((wire_dire_flag == 1) && (slot_flag ==Recieve ))
		{
			if ((beam_number <= 19) && (beam_number > 0))
			{
				wire_num = Wire_1;
				actual_beam_num = beam_number - 1 + 32;
			}
			else if ((beam_number <= 38) && (beam_number > 19))
			{
				wire_num = Wire_2;
				actual_beam_num = beam_number - 20 + 32;
			}
			else if ((beam_number <= 57) && (beam_number > 38))
			{
				wire_num = Wire_3;
				actual_beam_num = beam_number - 39 +32;
			}
			else
			{
				wire_num = Wire_Failure;
			}
		}
    	else if (wire_dire_flag == 2)
    	{
    		//定制波束处理
    		custom_WireNum(beam_number,slot_flag);
    	}
    	else
    	{
    		wire_num = Wire_Failure;
    	}
    }
    else
    {
        wire_num = Wire_Failure;  // 非法角色
    }

    return wire_num;
}

int getWireNum0x3C(int wire_dire_flag, int node_role, int counter_slot_number)
{
	int wire_num = 0;

	if (node_role == Ground_Slave_Node)
	{
		wire_num = 0;
	}
	else if (node_role == Ground_Master_Node)
	{
		wire_num = 1;
	}
	else if (node_role== Aerial_Node)
	{
		if(counter_slot_number % 3 == 0)
		{
			wire_num = 1;
		}
		else if (counter_slot_number % 3 == 1)
		{
			wire_num = 2;
		}
		else if (counter_slot_number % 3 == 2)
		{
			wire_num = 3;
		}
		else
		{
			wire_num = Wire_Failure;
		}

	}
    else
    {
        wire_num = Wire_Failure;  // 非法角色
    }
    return wire_num;
}

int custom_WireNum(int beam_number, int slot_flag)
{
	return KOS_SUCCESS;
}

void assign_0x41(unsigned char *command, int actual_beam_num, int node_role)
{
    int i = 0;
    (void)i;	
    uint16_t checksum;



    if(node_role == Ground_Slave_Node)
    {
		command[4] = 0x00;
		command[5] = 0x00;
		command[6] = 0x00;
		command[7] = 0x00;
		command[8]  = 0x00;
		command[9]  = 0x00;
		command[10]= 0x00;
		command[11]= 0x00;
		command[12] = 0x00;
		command[13] = 0x00;

    }
    else
    {
		command[4] = 0xAA;
		command[5] = 0x55;
		command[6] = 0x00;
		command[7] = 0x0A;
		command[8]  = 0x41;
		command[9]  = 0x00;
		command[10]= 0x00;
		command[11]= actual_beam_num;
//		command[11]= 0x00;

		checksum = crc_ccitt(&command[4],8);

		command[12] = (checksum >> 8) & 0xFF;
		command[13] = checksum & 0xFF;
    }
//    printf("");

}

void assign_0x22(unsigned char *command, int beam_num,int node_role)
{
    int i = 0;
    int j = 0;
    uint16_t checksum;
    (void)i;
	(void)j;


    if(node_role == Ground_Slave_Node)
    {
        command[0] = 0x00;
        command[1] = 0x00;
        command[2] = 0x00;
        command[3] = 0x00;
        command[4] = 0x00;
        command[5] = 0x00;
        command[6] = 0x00;
    	command[7] = 0x00;
        command[8] = 0x00;
        command[9] = 0x00;
    	command[10] = 0x00;
        command[11] = 0x00;
        command[12] = 0x00;
    	command[13] = 0x00;
        command[14] = 0x00;
        command[15] = 0x00;
    	command[16] = 0x00;
        command[17] = 0x00;
        command[18] = 0x00;
    	command[19] = 0x00;
        command[20] = 0x00;
    	command[21] = 0x00;
    }
    else
    {
        command[0] = 0xAA;
        command[1] = 0x55;
        command[2] = 0x00;
        command[3] = 0x16;
        command[4] = 0x22;
        command[5] = 0x00;
        command[6] = 0x00;
    	command[7] = 0x00;
        command[8] = 0x00;
        command[9] = 0x00;
    	command[10] = 0x00;
        command[11] = 0x00;
        command[12] = 0x00;
    	command[13] = 0x00;
        command[14] = 0x00;
        command[15] = 0x00;
    	command[16] = 0x00;
        command[17] = 0x00;
        command[18] = 0x00;
    	command[19] = 0x00;


    	checksum = crc_ccitt(command,20);
    	command[20] = (checksum >> 8) & 0xFF;
    	command[21] = checksum & 0xFF;

    }
//	int len = XPAR_BRAM_1_ADDR_0x41 - XPAR_BRAM_1_ADDR_0x41_header;
//	for( i = 0; i < len; i++)
//	{
//
//
////		Xil_Out8(XPAR_BRAM_1_ADDR_0x41_header + i, command[i]);
//
//		for( j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x41_header + j, command[3-j]);
//		}
//		for( j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x41_header + 4 + j, command[4+3-j]);
//		}
//		for( j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x41_header + 8 + j, command[8+3-j]);
//		}
//
//	}
}

void assign_0x12(int wire_dire_flag, int node_role, int counter_microslot_number)
{
    uint16_t checksum;
    unsigned char command[28] = {0};
    int wire_num = 0;

	wire_num = getWireNum0x12(node_role,counter_microslot_number);
	if (wire_num == -1)
	{
//		printf("wire_num error\n");
	}

	// 根据波束编号和收发标志位生成预存波束快速装载指令（0x12）
	command[0] = 0x12;
	command[1] = (unsigned char)wire_dire_flag;
	command[2] = (unsigned char)wire_num;
	command[3] = (unsigned char)node_role;

	if(node_role == Ground_Slave_Node)
	{
		command[4] = 0x00;
		command[5] = 0x00;
		command[6] = 0x00;
		command[7] = 0x00;
		command[8] = 0x00;
		command[9] = 0x00;
		command[10] = 0x00;
		command[11] = 0x00;
		command[12] = 0x00;
		command[13] = 0x00;
		command[14] = 0x00;
		command[15] = 0x00;
		command[16] = 0x00;
		command[17] = 0x00;
		command[18] = 0x00;
		command[19] = 0x00;
		command[20] = 0x00;
		command[21] = 0x00;
		command[22] = 0x00;
		command[23] = 0x00;
		command[24] = 0x00;
		command[25] = 0x00;
		command[26] = 0x00;
		command[27] = 0x00;

	}
	else
	{
		command[4] = 0xAA;
		command[5] = 0x55;
		command[6] = 0x00;
		command[7] = 0x16;
		command[8]  = 0x12;
		command[9]  = 0x00;
		command[10]= 0x00;
		command[11]= 0x00;
		command[12] = 0x00;
		command[13] = 0x00;
		command[14] = 0x00;
		command[15] = 0x00;
		command[16] = 0x00;
		command[17] = 0x00;
		command[18] = 0x00;
		command[19] = 0x00;
		command[20] = 0x00;
		command[21] = 0x00;
		command[22] = 0x00;
		command[23] = 0x00;

		checksum = crc_ccitt(&command[4],20);
		command[24] = (checksum >> 8) & 0xFF;
		command[25] = checksum & 0xFF;
		command[26] = 0x00;
		command[27] = 0x00;
	}
	memcpy((unsigned int*)XPAR_BRAM_0_BASEADDR_chang,&command[0],28);
	/* 向BRAM写入26个8位数据 */
//	for(int i = 0; i < (XPAR_BRAM_1_ADDR_0x12_header - XPAR_BRAM_0_BASEADDR_chang); i++)
//	{
//
//
//		Xil_Out8(XPAR_BRAM_0_BASEADDR_chang + i, command_head[3-i]);
//
//	}

//	int len = XPAR_BRAM_1_ADDR_0x12 - XPAR_BRAM_1_ADDR_0x12_header;
////	for(int i = 0; i < len; i++)
////	{
//
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x12_header + j, command[3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x12_header + 4 + j, command[4+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x12_header + 8 + j, command[8+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x12_header + 12 + j, command[12+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x12_header + 16 + j, command[16+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x12_header + 20 + j, command[20+3-j]);
//		}
//	}
//    printf("Command_head(0x12): ");
//    for (int i = 0; i < COMMAND_LENGTH_4BYTE; i++)
//    {
//        printf("%02X ", command_head[i]);
//    }
//    printf("\n");

    // 打印指令数据
//    printf("Command(0x12): ");
//    for (int i = 0; i < COMMAND_LENGTH_22BYTE; i++)
//    {
//        printf("%02X ", command[i]);
//    }
//    printf("\n");

//    printf("Command(0x12): ");
//    for (int i = 0; i < 26; i++)
//    {
//    	char* data;
//    	data = XPAR_BRAM_0_BASEADDR;
//        printf("%02X ", data[i]);
//    }
//    printf("\n");
}

void assign_0x21(int wire_dire_flag, int node_role, int counter_microslot_number)
{
    uint16_t checksum;
    u8 cmd_control;

    unsigned char command[28] = {0};
    int wire_num = 0;

	wire_num = getWireNum0x12(node_role,counter_microslot_number);

	if (wire_num == -1)
	{
//		printf("wire_num error\n");
	}



//	if (wire_control == 0)
//	{
//
//		command[2] = wire_control;
//		wire_control_flag = 0;
//	}
//	else if (wire_control == 1)
//	{
//
//		if (wire_control_cnt >= 16)
//		{
//			wire_control_flag = 1;
//			command[2] = 0;
//
//			wire_control_cnt = 0;
//		}
//		else
//		{
//			command[2] = 1;
//			wire_control_cnt = wire_control_cnt + 1;
//		}
//
//	}



	if(tem_cnt_flag == 1)
	{
		cmd_control = 1;
		wire_control_cnt = wire_control_cnt + 1;
		if(wire_control_cnt == 24)
		{
			tem_cnt_flag = 0;
			wire_control_cnt = 0;
			ap_cmd_type = 0x30;
		}
	}
	else
	{
		cmd_control = 0;
	}


	// 根据阵面通讯检测（0x21）
	command[0] = 0x21;
//	command[1] = (unsigned char)wire_dire_flag;
	command[1] = 0;
	command[2] = cmd_control;//cmd_control
	command[3] = (unsigned char)node_role;

	if(node_role == Ground_Slave_Node)
	{
		command[0] = 0x00;
		command[1] = 0x00;
		command[2] = 0x00;
		command[3] = 0x00;
		command[4] = 0x00;
		command[5] = 0x00;
		command[6] = 0x00;
		command[7] = 0x00;
		command[8] = 0x00;
		command[9] = 0x00;
		command[10] = 0x00;
		command[11] = 0x00;
		command[12] = 0x00;
		command[13] = 0x00;
		command[14] = 0x00;
		command[15] = 0x00;
		command[16] = 0x00;
		command[17] = 0x00;
		command[18] = 0x00;
		command[19] = 0x00;
		command[20] = 0x00;
		command[21] = 0x00;
	}
	else
	{
		command[4] = 0xAA;
		command[5] = 0x55;
		command[6] = 0x00;
		command[7] = 0x16;
		command[8] = 0x21;
		command[9] = 0x00;
		command[10]= 0x00;
		command[11]= 0x00;
		command[12]= 0x00;
		command[13]= 0x00;
		command[14] = 0x00;
		command[15] = 0x00;
		command[16] = 0x00;
		command[17] = 0x00;
		command[18] = 0x00;
		command[19] = 0x00;
		command[20] = 0x00;
		command[21] = 0x00;
		command[22] = 0x00;
		command[23] = 0x00;

		checksum = crc_ccitt(&command[4],20);
		command[24] = (checksum >> 8) & 0xFF;
		command[25] = checksum & 0xFF;
		command[26] = 0x00;
		command[27] = 0x00;
	}
	memcpy((unsigned int*)XPAR_BRAM_1_ADDR_0x12,&command[0],28);

	/* 向BRAM写入26个8位数据 */
//	for(int i = 0; i < (XPAR_BRAM_1_ADDR_0x21_header - XPAR_BRAM_1_ADDR_0x12); i++)
//	{
//
//
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x12 + i, command_head[3-i]);
//
//	}
//	int len = XPAR_BRAM_1_ADDR_0x21 - XPAR_BRAM_1_ADDR_0x21_header;
//	for(int j = 0; j < 4; j++)
//	{
//	Xil_Out8(XPAR_BRAM_1_ADDR_0x21_header + j, command[3-j]);
//	}
//	for(int j = 0; j < 4; j++)
//	{
//	Xil_Out8(XPAR_BRAM_1_ADDR_0x21_header + 4 + j, command[4+3-j]);
//	}
//	for(int j = 0; j < 4; j++)
//	{
//	Xil_Out8(XPAR_BRAM_1_ADDR_0x21_header + 8 + j, command[8+3-j]);
//	}
//	for(int j = 0; j < 4; j++)
//	{
//	Xil_Out8(XPAR_BRAM_1_ADDR_0x21_header + 12 + j, command[12+3-j]);
//	}
//	for(int j = 0; j < 4; j++)
//	{
//	Xil_Out8(XPAR_BRAM_1_ADDR_0x21_header + 16 + j, command[16+3-j]);
//	}
//	for(int j = 0; j < 4; j++)
//	{
//	Xil_Out8(XPAR_BRAM_1_ADDR_0x21_header + 20 + j, command[20+3-j]);
//	}
//    printf("Command_head(0x21): ");
//    for (int i = 0; i < COMMAND_LENGTH_4BYTE; i++)
//    {
//        printf("%02X ", command_head[i]);
//    }
//    printf("\n");

    // 打印指令数据
//    printf("Command(0x21): ");
//    for (int i = 0; i < COMMAND_LENGTH_22BYTE; i++)
//    {
//        printf("%02X ", command[i]);
//    }
//    printf("\n");
//    printf("Command(0x21): ");
//    for (int i = 0; i < 26; i++)
//    {
//    	char* data1;
//    	data1 = XPAR_BRAM_1_ADDR_0x12;
//        printf("%02X ", data1[i]);
//    }
//    printf("\n");
}


void assign_0x3C(int wire_dire_flag, int node_role, int counter_slot_number, int counter_microslot_number)
{

    unsigned char command[100] = {0};
//    unsigned char command0[24] = {0};
//    unsigned char command1[24] = {0};
//    unsigned char command2[24] = {0};
//    unsigned char command3[24] = {0};
    int wire_num = 0;
	wire_num = getWireNum0x3C(wire_dire_flag,node_role, counter_slot_number);
	// 根据波束编号和收发标志位生成预存波束快速装载指令（0x12）
	command[0] = 0x3C;
	command[1] = (unsigned char)wire_dire_flag;
	command[2] = (unsigned char)wire_num;
	command[3] = (unsigned char)node_role;

	/* 向BRAM写入4+4*22个8位数据 */
//	for(int i = 0; i < (XPAR_BRAM_1_ADDR_0x3C_header - XPAR_BRAM_1_ADDR_0x21); i++)
//	{
//
//
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x21 + i, command_head[3-i]);
//
//	}

	if(node_role == Ground_Slave_Node)
	{
		memcpy((unsigned int*)XPAR_BRAM_1_ADDR_0x21,&command[0],100);
	}
	else
	{

	    if(counter_microslot_number == 0)
	    {
	    	//微时隙0
	    	temperature(command,0x00,0);
	    	temperature(command,0x01,1);
	    	temperature(command,0x02,2);
	    	temperature(command,0x03,3);
	    }
	    else if (counter_microslot_number == 1)
	    {
	    	temperature(command,0x04,0);
	    	temperature(command,0x05,1);
	    	temperature(command,0x06,2);
	    	temperature(command,0x07,3);
	    }
	    else if (counter_microslot_number == 2)
	    {
	    	temperature(command,0x08,0);
	    	temperature(command,0x09,1);
	    	temperature(command,0x0A,2);
	    	temperature(command,0x0B,3);

	    }
	    else if (counter_microslot_number == 3)
	    {
	    	temperature(command,0x0C,0);
	    	temperature(command,0x0D,1);
	    	temperature(command,0x0E,2);
	    	temperature(command,0x0F,3);
	    }
	    else if (counter_microslot_number == 4)
	    {
	    	temperature(command,0x10,0);
	    	temperature(command,0x11,1);
	    	temperature(command,0x12,2);
	    	temperature(command,0x13,3);
	    }
	    else if (counter_microslot_number == 5)
	    {
	    	temperature(command,0x14,0);
	    	temperature(command,0x15,1);
	    	temperature(command,0x16,2);
	    	temperature(command,0x17,3);
	    }
	    else if (counter_microslot_number == 6)
	    {
	    	temperature(command,0x18,0);
	    	temperature(command,0x19,1);
	    	temperature(command,0x1A,2);
	    	temperature(command,0x1B,3);
	    }
	    else if (counter_microslot_number == 7)
	    {
	    	temperature(command,0x1C,0);
	    	temperature(command,0x1D,1);
	    	temperature(command,0x1E,2);
	    	temperature(command,0x1F,3);
	    }
	    else
	    {
//	    	printf("err\n");

	    }
	    memcpy((unsigned int*)XPAR_BRAM_1_ADDR_0x21,&command[0],100);

	}


//	int len1 = XPAR_BRAM_1_ADDR_0x3C_1 - XPAR_BRAM_1_ADDR_0x3C_header;
//	for(int i = 0; i < len1; i++)
//	{
//
//
////		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_header + i, command0[3-i]);
//
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_header + j, command0[3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_header + 4 + j, command0[4+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_header + 8 + j, command0[8+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_header + 12 + j, command0[12+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_header + 16 + j, command0[16+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_header + 20 + j, command0[20+3-j]);
//		}
//
//	}
//	int len2 = XPAR_BRAM_1_ADDR_0x3C_2 - XPAR_BRAM_1_ADDR_0x3C_1;
//	for(int i = 0; i < len2; i++)
//	{
//
//
////		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_1 + i, command1[i]);
//
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_1 + j, command1[3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_1 + 4 + j, command1[4+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_1 + 8 + j, command1[8+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_1 + 12 + j, command1[12+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_1 + 16 + j, command1[16+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_1 + 20 + j, command1[20+3-j]);
//		}
//
//
//
//
//
//	}
//	int len3 = XPAR_BRAM_1_ADDR_0x3C_3 - XPAR_BRAM_1_ADDR_0x3C_2;
//	for(int i = 0; i < len3; i++)
//	{
//
//
////		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_2 + i, command2[i]);
//
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_2 + j, command2[3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_2 + 4 + j, command2[4+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_2 + 8 + j, command2[8+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_2 + 12 + j, command2[12+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_2 + 16 + j, command2[16+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_2 + 20 + j, command2[20+3-j]);
//		}
//
//
//	}
//	int len4 = XPAR_BRAM_1_ADDR_0x3C_4 - XPAR_BRAM_1_ADDR_0x3C_3;
//	for(int i = 0; i < len4; i++)
//	{
//
//
////		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_3 + i, command3[i]);
//
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_3 + j, command3[3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_3 + 4 + j, command3[4+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_3 + 8 + j, command3[8+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_3 + 12 + j, command3[12+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_3 + 16 + j, command3[16+3-j]);
//		}
//		for(int j = 0; j < 4; j++)
//		{
//		Xil_Out8(XPAR_BRAM_1_ADDR_0x3C_3 + 20 + j, command3[20+3-j]);
//		}
//
//	}

//    printf("Command_head(0x3C): ");
//    for (int i = 0; i < COMMAND_LENGTH_4BYTE; i++)
//    {
//        printf("%02X ", command_head[i]);
//    }
//    printf("\n");

    // 打印指令数据
//    printf("Command(0x3C): ");
//    for (int i = 0; i < COMMAND_LENGTH_22BYTE; i++)
//    {
//        printf("%02X ", command0[i]);
//    }
//    printf("\n");
    // 打印指令数据
//    printf("Command(0x3C): ");
//    for (int i = 0; i < COMMAND_LENGTH_22BYTE; i++)
//    {
//        printf("%02X ", command1[i]);
//    }
//    printf("\n");
    // 打印指令数据
//    printf("Command(0x3C): ");
//    for (int i = 0; i < COMMAND_LENGTH_22BYTE; i++)
//    {
//        printf("%02X ", command2[i]);
//    }
//    printf("\n");
    // 打印指令数据
//    printf("Command(0x3C): ");
//    for (int i = 0; i < COMMAND_LENGTH_22BYTE; i++)
//    {
//        printf("%02X ", command3[i]);
//    }
//    printf("\n");
//
//    printf("Command(0x3C): ");
//    for (int i = 0; i < 92; i++)
//    {
//    	char* data1;
//    	data1 = XPAR_BRAM_1_ADDR_0x21;
//        printf("%02X ", data1[i]);
//    }
//    printf("\n");
}


void temperature(unsigned char *command, int chip_num, int counter_num)
{
    uint16_t checksum;
    int i = counter_num;
	command[24*i + 4] = 0xAA;
	command[24*i + 5] = 0x55;
	command[24*i + 6] = 0x00;
	command[24*i + 7] = 0x16;
	command[24*i + 8] = 0x3C;
	command[24*i + 9] = 0x00;
	command[24*i + 10] = 0x00;

    //sprintf(hexChar,"%X",chip_num);
    command[24*i + 11] = (unsigned char)chip_num;
    command[24*i + 12] = 0x00;
    command[24*i + 13] = 0x00;
    command[24*i + 14] = 0x00;
    command[24*i + 15] = 0x00;
    command[24*i + 16] = 0x00;
	command[24*i + 17] = 0x00;
	command[24*i + 18] = 0x00;
	command[24*i + 19] = 0x00;
	command[24*i + 20] = 0x00;
	command[24*i + 21] = 0x00;
	command[24*i + 22] = 0x00;
	command[24*i + 23] = 0x00;

	checksum = crc_ccitt(&command[24*i + 4],20);
	command[24*i + 24] = (checksum >> 8) & 0xFF;
	command[24*i + 25] = checksum & 0xFF;

    command[24*i + 26] = 0x00;
    command[24*i + 27] = 0x00;
}



// 初始化管理器
void beam_pair_manager_init()
{
    memset(&manager.best_pair, 0, sizeof(BeamPairInfo));
    manager.best_pair.slot_num = -1;
    manager.best_pair.peer_tx_beam = -1;
    manager.best_pair.local_rx_beam = -1;
    manager.best_pair.sender_id = 0;
    manager.best_pair.local_optimal_tx_beam = -1;
    manager.best_pair.tx_beam_valid = false;
    manager.best_pair.rx_beam_valid = false;
    manager.best_pair.SNR = -1000;
    manager.initialized = true;
    manager.beam_history_count = 0;

}

// 根据接收波束计算本节点最优发送波束
int calculate_optimal_tx_beam(int rx_beam)
{

    int optimal_beam = rx_beam;

    return optimal_beam;
}


// 更新波束对数据
void update_beam_pair(int slot_num,int peer_tx_beam,int local_rx_beam,int local_tx_beam,uint8_t sender_id,int SNR)
{


    u8 rx_beam_valid = (local_rx_beam >= 0);


    int local_optimal_tx_beam = -1;
//
    if ((rx_beam_valid)&&(my_node_para.my_node_role == MN_Node))
    {
        local_optimal_tx_beam = calculate_optimal_tx_beam(local_rx_beam);
    }
    else
    {
    	local_optimal_tx_beam =local_tx_beam;
    }

    manager.beam_history_count++;

    // 如果这是第一个波束对，或者新波束对的SNR更大，则更新最优波束对
    if (!manager.initialized ||
        SNR > manager.best_pair.SNR ||
        (manager.best_pair.SNR == -1000 && SNR != -1000))
    {
        manager.best_pair.slot_num = slot_num;
        manager.best_pair.peer_tx_beam = peer_tx_beam;
        manager.best_pair.local_rx_beam = local_rx_beam;
        manager.best_pair.sender_id = sender_id;
        manager.best_pair.local_optimal_tx_beam = local_optimal_tx_beam;
        manager.best_pair.tx_beam_valid = 0;
        manager.best_pair.rx_beam_valid = 0;
        manager.best_pair.SNR = SNR;

    }
    else
    {

    }
}


void get_best_beam_pair()
{
    manager.best_pair.tx_beam_valid = 1;
    manager.best_pair.rx_beam_valid = 1;
}


/**
 * @brief 计算SCAN状态下的波束编号
 *
 * @param u8NodeId     节点ID
 * @param u8Noderole   节点角色（主/从）
 * @param u8SRflag     收发标志
 * @param u32Slotnum   时隙号
 * @return uint8_t     计算得到的波束编号
 */
uint32_t Mac_ReturnWaveBeamNo(
    uint8_t u8NodeId,
    uint8_t u8NodeState,
    uint8_t u8Noderole,
    uint32_t u32Slotnum)
{
	uint32_t beamNo = 0;


    if ((u8NodeState != SCAN_state)&&(u8NodeState == DT_state))
    {

    	if(ctrl_para.SR_flag == RADIO_TX)
    	{
    		beamNo = manager.best_pair.local_optimal_tx_beam;
    	}
    	else if(ctrl_para.SR_flag == RADIO_RX)
    	{
    		beamNo = manager.best_pair.local_rx_beam;
    	}
    	else
    	{
    		beamNo = BEAM_BROADCAST;
    	}



        return beamNo;
    }


    if (u32Slotnum >= SCAN_SLOT_MAX) {

        return 0;
    }

    // 情况1: 时隙0~90000
    if( (u32Slotnum < SCAN_SLOT_THRESHOLD1)&&(u32Slotnum > 0))
    {
        if (u8Noderole == CH_Node)
        {

            uint32_t roundNum = u32Slotnum % CYCLE_SLOTS_300;
            if (roundNum < BEAM_NUM_TOTAL)
            {
                beamNo = roundNum;
            }
            else
            {
                beamNo = BEAM_BROADCAST;
            }
        }
        else if (u8Noderole == MN_Node)
        {

            uint32_t roundNum = u32Slotnum / CYCLE_SLOTS_300;
            if (roundNum < BEAM_NUM_TOTAL)
            {
                beamNo = roundNum;
            }
            else
            {
                beamNo = BEAM_BROADCAST;
            }
        }
        else
        {
        	beamNo = BEAM_BROADCAST;
        }
    }
    // 情况2: 时隙90000~96000
    else if ((u32Slotnum < SCAN_SLOT_THRESHOLD2)&&(u32Slotnum >= SCAN_SLOT_THRESHOLD1))
    {
        uint32_t relativeSlot = u32Slotnum - SCAN_SLOT_THRESHOLD1;  // 相对时隙

        if (u8Noderole == CH_Node)
        {

            uint32_t beamIndex = relativeSlot % CYCLE_SLOTS_300;
            beamNo = beamIndex;
        }
        else if (u8Noderole == MN_Node)
        {

            if (manager.best_pair.tx_beam_valid == 1)
            {

                uint32_t roundNum = relativeSlot / CYCLE_SLOTS_300;  // 每300个时隙一轮
                if (roundNum < CYCLE_BEAM_SWEEP)
                {
                    // 从最优发波束-10开始，依次+1，直到最优发波束+9
//                    int32_t adjustedBeam = (int32_t)g_bestTxBeam - BEAM_ADJUST_RANGE + (int32_t)roundNum;
                	int32_t adjustedBeam = manager.best_pair.local_optimal_tx_beam;

                    if (adjustedBeam < 0)
                    {
                        beamNo = 0;
                    }
                    else if (adjustedBeam >= BEAM_NUM_TOTAL)
                    {
                        beamNo = BEAM_NUM_TOTAL - 1;
                    }
                    else
                    {
                        beamNo = adjustedBeam;
                    }
                }
                else
                {

                    beamNo = BEAM_BROADCAST;
                }
            }
            else
            {

                beamNo = BEAM_BROADCAST;
            }
        }
        else
        {
        	beamNo = BEAM_BROADCAST;
        }
    }
    // 情况3: 时隙96000~100000
    else if ((u32Slotnum < SCAN_SLOT_MAX)&&(u32Slotnum >= SCAN_SLOT_THRESHOLD2))
    {
        if (u8Noderole == CH_Node)
        {

            if (manager.best_pair.tx_beam_valid == 1)
            {
                beamNo = manager.best_pair.local_optimal_tx_beam;
            }
            else
            {
                beamNo = BEAM_BROADCAST;
            }
        }
        else if (u8Noderole == MN_Node)
        {

            if (manager.best_pair.rx_beam_valid == 1)
            {
                beamNo = manager.best_pair.local_rx_beam;
            }
            else
            {
                beamNo = BEAM_BROADCAST;
            }
        }
    }

    return beamNo;
}



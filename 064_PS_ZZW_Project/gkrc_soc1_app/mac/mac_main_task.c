/*
 * main.h
 *
 *  Created on: 2023年9月12日
 *      Author: Renee1
 */

#include "mac_com.h"
#include "main.h"
#include <commen.h>
#include <hm_uplink.h>
#include <mac_main_task.h>

#include "hm_downlink.h"
#include "ap_getcmd.h"

#define _FILE_        ("mac_task.c")



extern u8 speed_level;
extern node_time_para my_time_para;
extern node_state_para my_state_para;
extern u8 frame_flag;
extern u8 intrr_type;
extern ZZW_SYSTEM_CONFIG_TYPE system_para;

/*******************************************************************************
* 函数名称: MAC_Main
*
* 功能说明: (函数功能描述)
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pvoidMsg      void *      输入         xxxxx
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void MAC_Main()
{	

	u32 id;
	static u16 u16TempTsn = U16_INVALID;
	static u16 u16TempMicroTsn = U16_INVALID;


	id = intrr_type;
	switch(id)
	{
		case 1:
			//收到微时隙中断
			mac_time_control();
			//state_change();
			mac_SR_control();

//			1.mac frame
			hm_uplink();
//			2.control prepare ok
			hm_send_control_para();

//			3.ap_para prepare ok
			//send_to_ap();
//			4.
			hm_control_data_charge();
//			if ((u16TempTsn == my_time_para.slot_number)&&(u16TempMicroTsn == my_time_para.microslot_number))
//			{
////				continue;
//			}
//			else
//			{
//				u16TempTsn = my_time_para.slot_number;
//				u16TempMicroTsn = my_time_para.microslot_number;
//
//			}
//            Mac_SaveMicroSlotInfo();
//			Mac_MicroSlotProc();
			break;
		case 2:
			//收到数据上传中断
//			1.mac receive
			hm_downlink();
////		2.control_prepare ok
			hm_rec_control_para();
////		3.ap_para prepare ok
			break;
		default:
		break;
	}
}

void Mac_AssembleData()
{
#if 0
    u16 u16dpid = C_HL_NBR_BRDCST_ADDR;
	u16 u16Dpidnext = 0;
	u16 u16SourceId = 0;
	u16 u16DestId = 0;
	u16 u16Datalen = 0;
	u8 *pu8PduBuff = NULL;
	u8 u8NewSduOrLeftSduFlag = 0;
	u8 *pu8data = NULL;
	s32 s32Ret = 0;


	pu8data = MAC_GetSdu(u16dpid,&u16Dpidnext,&u16SourceId,&u16DestId, &u16Datalen, &pu8PduBuff,&u8NewSduOrLeftSduFlag);
	if (NULL == pu8data)
	{
        return;
	}
	AOM_DebugInfo("Mac_AssembleData:u16Dpidnext=%d,u16DestId=%d,datalen=%d\n",u16Dpidnext,u16DestId,u16Datalen);

	s32Ret = MAC_PopSdu(u16dpid, u16Datalen, pu8PduBuff);
	if (C_SYS_ERR == s32Ret)
	{
        return;
	}
#endif
    return;
}
void Mac_MicroSlotProc()
{
    u8 u8LostNum = 0;
	u8 au8LostNeighberId[C_HL_MAX_NODE_NUM] = {0};
	u8 u8SrcId = 0;

	
    /*MAC在0时帧0时隙的1微时隙统计丢失的邻节点并恢复接收标志*/
    if ((0 == my_time_para.complex_number)&&(0 == my_time_para.slot_number)&&(1 == my_time_para.slot_number))
    {
        /*MAC获取丢失的邻节点列表*/
        MacGetLostNeighberId(&u8LostNum, au8LostNeighberId);

//		MacRestoryNeighberTableRecvFlag();
	}
	if (((my_node_id*C_HL_NODE_FRAME_NUM)%C_SFN_MAX_NUM == my_time_para.complex_number)&&(0 == my_time_para.slot_number)&&(1 == my_time_para.slot_number))
	{
	    /*组网模式才维护生存期*/
	    if(my_state_para.system_type == 1)
	    {
            //MacUpdateNeighberLinkStatusLife();
	    }

	}

		//MacPrintNeighberTxRxWaveBeam();
	MacUpdateNeigherInfo(my_time_para.complex_number,my_time_para.slot_number,my_time_para.slot_number);
	
	if ((7 == my_time_para.slot_number)&&(7 == my_time_para.slot_number))
	{
        MacUpdateRelayDestIdInfoTtl();
	}
	if ((479 == my_time_para.complex_number)&&(6 == my_time_para.slot_number)&&(0 == my_time_para.slot_number))
	{
	    if(my_state_para.system_type == 1)
	    {
            MacRestoryNeighberRecvSignalStrength();
	    }
	}

    /*在扫描帧结束后挑选出和每个节点间的最佳波束对*/
	if ((WORK_STATE==my_state_para.node_net_state)&&(my_state_para.superframe_type == 1)&&((7 == my_time_para.slot_number)&&((0 == my_time_para.slot_number) ||(3 == my_time_para.slot_number) )))
	{
	    if (56 == my_time_para.complex_number)
	    {
            u8SrcId = 1;
		}
		else if (116 == my_time_para.complex_number)
	    {
            u8SrcId = 2;
		}
		else if (176 == my_time_para.complex_number)
	    {
            u8SrcId = 3;
		}
		else if (236 == my_time_para.complex_number)
	    {
            u8SrcId = 4;
		}
		else if (296 == my_time_para.complex_number)
	    {
            u8SrcId = 5;
		}
		else if (356 == my_time_para.complex_number)
	    {
            u8SrcId = 6;
		}
		else if (416 == my_time_para.complex_number)
	    {
            u8SrcId = 7;
		}
		else if (476 == my_time_para.complex_number)
	    {
            u8SrcId = 8;
		}
		if (u8SrcId != my_node_id)
		{

            MacSelectBestWaveBeam(1,u8SrcId);
		}
	}

    /*在跟踪帧结束后更新和每个节点间的最佳波束对*/
	if (((ALLDATA_STATE==my_state_para.node_net_state)||(my_state_para.superframe_type == 2))&&((7 == my_time_para.slot_number)&&(7 == my_time_para.slot_number)))
	{
	    if (58 == my_time_para.complex_number)
	    {
            u8SrcId = 1;
		}
		else if (118 == my_time_para.complex_number)
	    {
            u8SrcId = 2;
		}
		else if (178 == my_time_para.complex_number)
	    {
            u8SrcId = 3;
		}
		else if (238 == my_time_para.complex_number)
	    {
            u8SrcId = 4;
		}
		else if (298 == my_time_para.complex_number)
	    {
            u8SrcId = 5;
		}
		else if (358 == my_time_para.complex_number)
	    {
            u8SrcId = 6;
		}
		else if (418 == my_time_para.complex_number)
	    {
            u8SrcId = 7;
		}
		else if (478 == my_time_para.complex_number)
	    {
            u8SrcId = 8;
		}
		if (u8SrcId != my_node_id)
		{

            MacSelectBestWaveBeam(2,u8SrcId);
		}
	}	

	return;
}
/*******************************************************************************
* 函数名称: Mac_SaveMicroSlotInfo
*
* 功能说明: Mac保存一个超帧内所有的微时隙所对应的信息，包括入网或数传状态、帧标志位、收发节点ID,
* 参数说明：

* 修改历史
* 编号    日期          修改人              内容描述
* 001   20230601    liujisheng      创建基础版本
*******************************************************************************/

void Mac_SaveMicroSlotInfo()
{
	STRU_MAC_TS_INFO *pstruMacTsInfo = NULL;

	pstruMacTsInfo = Mac_SlotManage_GetSlotInfo(my_time_para.complex_number,my_time_para.slot_number,my_time_para.slot_number);
    if (NULL == pstruMacTsInfo)
    {
        return;
	}
	pstruMacTsInfo->u8FrameFlag = frame_flag;
	pstruMacTsInfo->u8SlotState = my_state_para.slot_type;
	//pstruMacTsInfo->u16Corres_NodeId = (u16)();
	
	return;
}


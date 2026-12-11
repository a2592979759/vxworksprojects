/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: mac_recv_task.c
*
* 功能说明: (源文件的描述)
*
* 修改历史: 
* 编号    日期          修改人              内容描述
* 001   20230531    liujisheng      创建基础版本
*******************************************************************************/
//#include "sys_comm_def.h"
#include <mac_main_task.h>
#include <mac_recv_process.h>
#include "mac_com.h"
#include "main.h"
#include "base_com.h"
#include "hm_downlink.h"

#include "string.h"
#include "stdlib.h"

#define _FILE_        ("mac_recv_task.c")
#define baseaddr  42000000
STRU_PLMAC_DATA g_struPlMacData ={0};
STRU_MSG_HEADER MsgHeader;
void MacAdjustSfnTsn(void *pvoidMsg);

/******************************* 函数实现 *************************************/
/*******************************************************************************
* 函数名称: MAC_Recv_Main
*
* 功能说明: MAC接收任务主函数
*
* 参数说明: 
* 参数名称    类型    输入/输出    描述
* pvoidMsg      void *      输入         xxxxx
*
* 函数返回: void
* 说    明: 
*******************************************************************************/
void MAC_Recv_Main(void *pvoidMsg)
{
//    STRU_MSG_HEADER *pstruMsgHeader = NULL;
//
//
//
//
//    pstruMsgHeader = (STRU_MSG_HEADER *)pvoidMsg;
    memcpy(&MsgHeader,baseaddr,sizeof(STRU_MSG_HEADER));
    switch (MsgHeader.u16MsgType)
    {
        /******************************************************/
        /*此类消息，都先做一部分公共处理，再调用状态机处理*/
        case 2:
        {
            /*O_CCRLC_DATA*/
            /**
            * STEP 1: crc校验
            * STEP 2：数据统计及上报：接收数量、信号质量
            * STEP 3：解帧，并分模式处理
            */
            MAC_RxCCData();
            break;
        }
        default:
        {
            break;
        }
    }

    return;
}

void MAC_RxCCData()
{
    STRU_MSG_HEADER *pstruMsgHeader = NULL;
	ENUM_SLOT_STATE enumSlotState = ENUM_SLOT_STATE_INVALID;
	u8        u8FrameType = 0;
	u8        u8FrameFlag = 0;
	u32 u32CalcCrc = 0;
	u32 u32Crc = 0;
	STRU_MAC_TS_INFO *pstruMacTsInfo = NULL;


	#if 0
	//计算该帧对应的发射时间
	if (0 == g_struPlMacData.struMsgHeader.u16MicroSlotNum)
	{
        g_struPlMacData.u16MicroTsn = C_MICRO_TSN_MAX_NUM-1;
		g_struPlMacData.u16Tsn = g_struPlMacData.struMsgHeader.u16TimeSlotNum;
		g_struPlMacData.u16Sfn = g_struPlMacData.struMsgHeader.u16FrameNum;
		if (0 == g_struPlMacData.struMsgHeader.u16TimeSlotNum)
		{
            g_struPlMacData.u16Tsn = C_TSN_MAX_NUM-1;
			
			if (0 == g_struPlMacData.struMsgHeader.u16FrameNum)
			{
                g_struPlMacData.u16Sfn = C_SFN_MAX_NUM-1;
			}
			else
			{
                g_struPlMacData.u16Sfn = g_struPlMacData.struMsgHeader.u16FrameNum-1;
			}
			
		}
		else
		{
            g_struPlMacData.u16Tsn = g_struPlMacData.struMsgHeader.u16TimeSlotNum-1;
		}
	}
	else
    {
        g_struPlMacData.u16MicroTsn = g_struPlMacData.struMsgHeader.u16MicroSlotNum-1;
		g_struPlMacData.u16Tsn = g_struPlMacData.struMsgHeader.u16TimeSlotNum;
		g_struPlMacData.u16Sfn = g_struPlMacData.struMsgHeader.u16FrameNum;
	}

	pstruMacTsInfo = Mac_SlotManage_GetSlotInfo(g_struPlMacData.u16Sfn,g_struPlMacData.u16Tsn,g_struPlMacData.u16MicroTsn);
	if (NULL == pstruMacTsInfo)
	{
		//AOM_DebugInfo("pstruMacTsInfo null:superframe=%d,frame=%d,tsn=%d,microtsn=%d\n",pstruMacPlData->u16SuperSfn,pstruMacPlData->u16Sfn,pstruMacPlData->u16Tsn,pstruMacPlData->u16MicroTsn);
	    
        return;
	}

	enumSlotState = pstruMacTsInfo->u8SlotState;
	u8FrameFlag = pstruMacTsInfo->u8FrameFlag;
	g_struPlMacData.u8SlotState = enumSlotState;
	g_struPlMacData.u8FrameFlag = u8FrameFlag;
	#endif

	if (ENUM_SLOT_STATE_INVALID == g_struPlMacData.u8SlotState)
	{
        //return;
	}

    u8FrameType = g_struPlMacData.au8Data[1];	
    if ((ENUM_FRAME_FORMAT_TYPE_SWEEP <= u8FrameType)&&(ENUM_FRAME_FORMAT_TYPE_TRACK_FDBK >= u8FrameType))
    {

        #if 1
		/*目前离线测试注释掉，正式代码需要加上*/
	    if (ENUM_SLOT_STATE_SCN == enumSlotState)
	    {
	        if ((ENUM_FRAME_FORMAT_TYPE_TRACK <= u8FrameType)&&(ENUM_FRAME_FORMAT_TYPE_TRACK_FDBK >= u8FrameType))
	        {
                //AOM_DebugInfo("scn recv track or trackfdbk!Frametype=%d\n",u8FrameType);
				//return;
			}
		}
		else if (ENUM_SLOT_STATE_NET == enumSlotState)
		{
	        if ((ENUM_FRAME_FORMAT_TYPE_SWEEP <= u8FrameType)&&(ENUM_FRAME_FORMAT_TYPE_SWEEP_FDBK >= u8FrameType))
	        {
                //AOM_DebugInfo("net recv sweep or sweepfdbk!Frametype=%d\n",u8FrameType);
				//return;
			}

		}
		#endif

		if (g_struPlMacData.u32TbsLength != 892)
		{
            return;
		}
		//解析控制帧
		Mac_RxParseNetCtrPdu(&g_struPlMacData);
    }
	else if ((ENUM_FRAME_FORMAT_TYPE_DATA <= u8FrameType)&&(ENUM_FRAME_FORMAT_TYPE_DATA_FDBK >= u8FrameType))
    {
        if (g_struPlMacData.u32TbsLength > 240)
		{
            return;
		}
        #if 1
		/*目前离线测试注释掉，正式代码需要加上*/    
	    if (ENUM_SLOT_STATE_SCN == enumSlotState)
	    {
            //AOM_DebugInfo("scn recv data or datafdbk!Frametype=%d\n",u8FrameType);
		    //return;

		}
		#endif
		#if 1
		if (C_NETWORK_MODE == g_struPlMacData.au8Data[0]&0x0F)
		{
	        if (FALSE == MacIfNeighberNodeOnline(g_struPlMacData.u16Tsn+1))
	        {
	            //AOM_DebugInfo("Mac_RxParseServiceDataPdu:node[%d] is not online,data no pro!\n",(g_struPlMacData.u16Tsn+1));
	            //return;
			}     
		}
		#endif

		//解析数据帧
		Mac_RxParseServiceDataPduHead(&g_struPlMacData);
	}

	memset(&g_struPlMacData,0,sizeof(g_struPlMacData));
	return;

}

void MacAdjustSfnTsn(void *pvoidMsg)
{
#if 0
	u16 u16SuperSfnCur = 0;
	u16 u16SfnCur = 0;
	u16 u16TsnCur = 0;
	u16 u16MicroTsnCur = 0;
	static u32 u32Count = 0;
	STRU_MSG_HEADER *pstruMsgHeader = NULL;
	
    pstruMsgHeader = (STRU_MSG_HEADER *)pvoidMsg;
	
	SP_GetSfnTsn(&u16SuperSfnCur, &u16SfnCur, &u16TsnCur, &u16MicroTsnCur);

	if (0 == u32Count)
	{
        g_struCcmGdb.u16SuperSfnCurr = pstruMsgHeader->u16SuperFrameNum;	
        g_struCcmGdb.u16SfnCurr = pstruMsgHeader->u16FrameNum;
        g_struCcmGdb.u16TsnCurr = pstruMsgHeader->u16TimeSlotNum;
        g_struCcmGdb.u16MicroTsnCurr = pstruMsgHeader->u16MicroSlotNum;   

		u32Count++;
	}
	else
	{
		if (((pstruMsgHeader->u16MicroSlotNum > u16MicroTsnCur)&&((pstruMsgHeader->u16MicroSlotNum - u16MicroTsnCur)>=2))
			||((u16MicroTsnCur > pstruMsgHeader->u16MicroSlotNum)&&((u16MicroTsnCur - pstruMsgHeader->u16MicroSlotNum)>=2)))
		{
	        g_struCcmGdb.u16SuperSfnCurr = pstruMsgHeader->u16SuperFrameNum;	
	        g_struCcmGdb.u16SfnCurr = pstruMsgHeader->u16FrameNum;
	        g_struCcmGdb.u16TsnCurr = pstruMsgHeader->u16TimeSlotNum;
	        g_struCcmGdb.u16MicroTsnCurr = pstruMsgHeader->u16MicroSlotNum;         
		}
    }
#endif
	return;
}

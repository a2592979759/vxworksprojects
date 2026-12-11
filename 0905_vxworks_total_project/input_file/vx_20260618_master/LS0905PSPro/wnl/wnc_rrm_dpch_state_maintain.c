
/*******************************************************************************
* 版权归大唐联诚信息系统技术有限公司所有，侵权必究                     
********************************************************************************
* 文件名称: wnc_rrm_dpch_state_maintain.c   

********************************************************************************
* 功    能:   收到资源通告消息后，业务资源的状态机处理，维护业务资源的状态 
*
* 说    明:      
*
*  修改历史:

*******************************************************************************/
#if 0
/*************************** 包含文件声明 ******************************/
#include "wnc_rrm.h"

/*********************** 全局变量定义/初始化 ************************/
#define _FILE_ ("wnc_rrm_dpch_state_maintain.c")

STRU_RRM_WNCMAC_DYN_RESOURCE_CFG g_struDyn_DpchTimeout = {0};

extern STRU_RRM_WNCMAC_DYN_RESOURCE_CFG g_stDynCfgIsrtPreempRcvDpch;

extern u8 g_u8Ver2Switch;
extern u8 g_u8DoubleRcvCpchSwitch;
extern u8 g_u8StaticTdmaSwitch;
extern u8 g_u8AIWorkMode;
extern STRU_RRM_DELAY_CFG_BLK_RSP_INFO g_astruRrmDelayCfgDpchRspInfo[C_HL_RRM_DPCH_BLK_NUM][C_RRM_SUBNET_LEVEL_NUM];
extern STRU_RRM_DELAY_CFG_MAC g_astruRrmDelayCfgMac[C_RRM_PCH_DYN_CFG_NUM][C_RRM_SUBNET_LEVEL_NUM];
extern STRU_RRM_PREEMP_SELF_BLK_RECORD g_stPreempSelfBlkRecordPtt[C_RRM_SUBNET_LEVEL_NUM];
extern STRU_WNC_RRM_EXT_PROC_MODE g_struWncRrmExtProcMode;
extern u16 g_u16RrmNodeId;
extern STRU_RRM_DPCH_INFO_LIST g_struRrmDpchInfoListBak[C_RRM_SUBNET_LEVEL_NUM];
extern STRU_RRM_DPCH_INFO_LIST g_struRrmDpchInfoList[C_RRM_SUBNET_LEVEL_NUM];
extern STRU_RRM_PREEMP_SELF_BLK_RECORD g_stPreempSelfBlkRecord[C_RRM_SUBNET_LEVEL_NUM];
extern STRU_WNC_RRM_RESNTY_SEND_INFO g_struRrmResNtyPduSendInfo;
extern SYS_BOOL g_bLargeLiveTime;
extern u8 g_bPreempSamePriDpch;
extern u8 g_WNU_u8AlarmSwitch;
extern u8 g_bSendRvseNodeInfo;
/************************** 局部函数原型声明 *************************/
extern u16 RRM_GetDelayCfgMacIndex(u8 u8SubNetFlag, ENUM_HL_PCH_TYPE enumPchType, u16 u16Step);
extern s16 RRM_GetAvgSinr(u16 u16NodeId, u8 u8SubNetFlag);
extern u8 RRM_QueryLinkStatusGiveOnNode(u16 u16Node, u8 u8SubNetFlag);
extern void RRM_InitPreempBlkPara(void);
extern ENUM_SLOT_OCCUPY_STATE RRM_GetCurrSlotState(STRU_RRM_DPCH_INFO *pstDpchInfo);
extern u8 RRM_GetNodeType(void);
extern u8 RRM_GetSubNetFlagRvse(u8 u8SubNetFlag);
extern SYS_STATUS RRM_ResetRvseStateIfUpdateRcvSnd(STRU_RRM_DPCH_INFO *pstruDpchInfoRvse, u8 u8Type, STRU_RRM_DPCH_INFO *pstruDpchInfo);
extern void RRM_SetUserPara(STRU_RRM_RES_USER_INFO *pstruUserPara, ENUM_HL_SERVICE_PRI enumServPri, u16 u16SrcId, u16 u16DstId, u16 u16NtyId, u16 u16PttSrcId, u16 u16PttGroupId, u8 u8ServType, u8 u8IsDelay);
extern void RRM_FillDynResCfgToMacSt
    (STRU_RRM_SELF_OCCUPY_RES_INFO *pstruSelfOccupyInfoPre, u8 u8SubNetFlag, u16 u16ResIdx, 
     STRU_RRM_RES_USER_INFO *pstruResUserInfo, 
     STRU_RRM_WNCMAC_DYN_RESOURCE_CFG * pstWncMacDynResCfg,
     ENUM_WNCMAC_SLOT_CFG_TYPE enumCfgType,
     ENUM_HL_SERVICE_DIRECTION enumWncMacSlotStatus, SYS_BOOL u8BerTfiFlag, u8 u8BerTfi);
extern s32 RRM_SndMsg2MacResCfg(STRU_RRM_WNCMAC_DYN_RESOURCE_CFG * pstWncMacDynResourceCfg, u16 u16Opcode);
extern s32 RRM_PreempSelfSndProcPtt(u8 u8SubNetFlagInd, STRU_RRM_PREEMP_SELF_BLK_RECORD * pstruPreempSelfBlkRecord);
extern SYS_BOOL RRM_PttNodeInfoIsIdentical(u16 u16GroupId, u16 u16SrcId, u8 u8Pri, u16 u16GroupIdLocal,
                                           u16 u16SrcIdLocal, u8 u8PriLocal);

extern void RRM_ResUserInfoDpchInit(STRU_RRM_RES_USER_INFO * pstResUserInfo);
extern void RRM_CfgWncMacResStInit(STRU_RRM_WNCMAC_DYN_RESOURCE_CFG * pstCfgSt);

extern s32 RRM_ResDelProcDpch(STRU_RRM_RES_DEL_PARA struDelPara, u16 * pu16DelTsNumAct);
extern s32 RRM_NotifyLinkMngResDel
    (u8 u8SubNetFlag, u16 u16SrcId, u16 u16DstId, u8 u8Pri, u8 u8bLink, u16 u16LinkId, u16 u16DelTsNum, u8 u8bPtt);


s32 RRM_NotSendRcvNtyNoRcvSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_NotSendRcvNtyDelDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_NotSendRcvNtyNbrSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_NotSendRcvNtySfRcvDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_NotSendRcvNtySfSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_NotSendRcvNtyIdleDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_RvseUseRcvNtyNoRcvSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_RvseUseRcvNtyDelDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_RvseUseRcvNtyNbrSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_RvseUseRcvNtySfRcvDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_RvseUseRcvNtySfSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_RvseUseRcvNtyIdleDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_NbrRcvSndRcvNtyNoRcvSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_NbrRcvSndRcvNtyDelDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                               STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_NbrRcvSndRcvNtyNbrSndDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                                  STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_NbrRcvSndRcvNtySfRcvDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                                 STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_NbrRcvSndRcvNtySfSndDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                                 STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_NbrRcvSndRcvNtyIdleDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                                STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_SfRcvRcvNtyNoRcvSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_SfRcvRcvNtyDelDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                           STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_SfRcvRcvNtyNbrSndDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                              STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_SfRcvRcvNtySfRcvDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                             STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_SfRcvRcvNtySfSndDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                             STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_SfRcvRcvNtyIdleDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                            STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_SfSndRcvNtyNoRcvSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_SfSndRcvNtyDelDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                           STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_SfSndRcvNtyNbrSndDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                              STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_SfSndRcvNtySfRcvDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                             STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_SfSndRcvNtySfSndDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                             STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_SfSndRcvNtyIdleDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                            STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_IdleRcvNtyNoRcvSndDpch(u16 u16ResBlkIdx,u8 u8Freq, u16 u16NodeId, 
                          STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_IdleRcvNtyDelDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                          STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_IdleRcvNtyNbrSndDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                             STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_IdleRcvNtySfRcvDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                            STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_IdleRcvNtySfSndDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                            STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_IdleRcvNtyIdleDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                           STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_OtherRcvConfliDiscDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                               STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);
s32 RRM_ConfliRcvOtherDiscDpch(u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
                               STRU_RRM_DPCH_INFO_A * pstruDpchInfoA);

s32 RRM_ResNtyProcDpchMain(STRU_WNC_PDU_RES_NTY * pstruResNtyPdu);


s32(*g_apfDpchStateMaintainList[ENUM_SLOT_STATE_INVALID][ENUM_SLOT_NTY_INVALID])
    (u16 u16ResBlkIdx, u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty,
     STRU_RRM_DPCH_INFO_A * pstruDpchInfoA) =
{
    /*ENUM_SLOT_STATE_IDLE */
    {
        RRM_IdleRcvNtyIdleDpch, /*ENUM_SLOT_NTY_IDLE */
            RRM_IdleRcvNtySfSndDpch,    /*ENUM_SLOT_NTY_SF_Snd */
            RRM_IdleRcvNtySfRcvDpch,    /*ENUM_SLOT_NTY_SF_Rcv */
            RRM_IdleRcvNtyNbrSndDpch,   /*ENUM_SLOT_NTY_NBR_Snd */
            RRM_IdleRcvNtyDelDpch,  /*ENUM_SLOT_NTY_DEL */
            RRM_OtherRcvConfliDiscDpch, /*ENUM_SLOT_NTY_CONFLICT */
            RRM_IdleRcvNtyNoRcvSndDpch, /*ENUM_SLOT_NTY_NO_RcvSnd */            
    },
        /*ENUM_SLOT_STATE_SF_Snd */
    {
        RRM_SfSndRcvNtyIdleDpch,    /*ENUM_SLOT_NTY_IDLE */
            RRM_SfSndRcvNtySfSndDpch,   /*ENUM_SLOT_NTY_SF_Snd */
            RRM_SfSndRcvNtySfRcvDpch,   /*ENUM_SLOT_NTY_SF_Rcv */
            RRM_SfSndRcvNtyNbrSndDpch,  /*ENUM_SLOT_NTY_NBR_Snd */
            RRM_SfSndRcvNtyDelDpch, /*ENUM_SLOT_NTY_DEL */
            RRM_OtherRcvConfliDiscDpch, /*ENUM_SLOT_NTY_CONFLICT */
            RRM_SfSndRcvNtyNoRcvSndDpch, /*ENUM_SLOT_NTY_NO_RcvSnd */               
    },
        /*ENUM_SLOT_STATE_SF_Rcv */
    {
        RRM_SfRcvRcvNtyIdleDpch,    /*ENUM_SLOT_NTY_IDLE */
            RRM_SfRcvRcvNtySfSndDpch,   /*ENUM_SLOT_NTY_SF_Snd */
            RRM_SfRcvRcvNtySfRcvDpch,   /*ENUM_SLOT_NTY_SF_Rcv */
            RRM_SfRcvRcvNtyNbrSndDpch,  /*ENUM_SLOT_NTY_NBR_Snd */
            RRM_SfRcvRcvNtyDelDpch, /*ENUM_SLOT_NTY_DEL */
            RRM_OtherRcvConfliDiscDpch, /*ENUM_SLOT_NTY_CONFLICT */
            RRM_SfRcvRcvNtyNoRcvSndDpch, /*ENUM_SLOT_NTY_NO_RcvSnd */                
    },
        /*ENUM_SLOT_STATE_NBR_RcvSnd */
    {
        RRM_NbrRcvSndRcvNtyIdleDpch,    /*ENUM_SLOT_NTY_IDLE */
            RRM_NbrRcvSndRcvNtySfSndDpch,   /*ENUM_SLOT_NTY_SF_Snd */
            RRM_NbrRcvSndRcvNtySfRcvDpch,   /*ENUM_SLOT_NTY_SF_Rcv */
            RRM_NbrRcvSndRcvNtyNbrSndDpch,  /*ENUM_SLOT_NTY_NBR_Snd */
            RRM_NbrRcvSndRcvNtyDelDpch, /*ENUM_SLOT_NTY_DEL */
            RRM_OtherRcvConfliDiscDpch, /*ENUM_SLOT_NTY_CONFLICT */
            RRM_NbrRcvSndRcvNtyNoRcvSndDpch, /*ENUM_SLOT_NTY_NO_RcvSnd */                  
    },
        /*ENUM_SLOT_STATE_CONFLICT */
    {
        RRM_ConfliRcvOtherDiscDpch, /*ENUM_SLOT_NTY_IDLE */
            RRM_ConfliRcvOtherDiscDpch, /*ENUM_SLOT_NTY_SF_Snd */
            RRM_ConfliRcvOtherDiscDpch, /*ENUM_SLOT_NTY_SF_Rcv */
            RRM_ConfliRcvOtherDiscDpch, /*ENUM_SLOT_NTY_NBR_Snd */
            RRM_ConfliRcvOtherDiscDpch, /*ENUM_SLOT_NTY_DEL */
            RRM_ConfliRcvOtherDiscDpch, /*ENUM_SLOT_NTY_CONFLICT */
            RRM_ConfliRcvOtherDiscDpch, /*ENUM_SLOT_NTY_NO_RcvSnd */                
    },
        /*ENUM_SLOT_STATE_RVSEUSE *//*本地状态不能收发,主要用于跨网节点，代表另一个频点在收发*/
    {
        RRM_RvseUseRcvNtyIdleDpch,    /*ENUM_SLOT_NTY_IDLE */
            RRM_RvseUseRcvNtySfSndDpch,   /*ENUM_SLOT_NTY_SF_Snd */
            RRM_RvseUseRcvNtySfRcvDpch,   /*ENUM_SLOT_NTY_SF_Rcv */
            RRM_RvseUseRcvNtyNbrSndDpch,  /*ENUM_SLOT_NTY_NBR_Snd */
            RRM_RvseUseRcvNtyDelDpch, /*ENUM_SLOT_NTY_DEL */
            RRM_OtherRcvConfliDiscDpch, /*ENUM_SLOT_NTY_CONFLICT */
            RRM_RvseUseRcvNtyNoRcvSndDpch, /*ENUM_SLOT_NTY_NO_RcvSnd */                 
    },
        /*ENUM_SLOT_STATE_NOT_SEND *//*本地状态不能发,主要用于跨网节点的一跳节点*/
    {
        RRM_NotSendRcvNtyIdleDpch,    /*ENUM_SLOT_NTY_IDLE */
            RRM_NotSendRcvNtySfSndDpch,   /*ENUM_SLOT_NTY_SF_Snd */
            RRM_NotSendRcvNtySfRcvDpch,   /*ENUM_SLOT_NTY_SF_Rcv */
            RRM_NotSendRcvNtyNbrSndDpch,  /*ENUM_SLOT_NTY_NBR_Snd */
            RRM_NotSendRcvNtyDelDpch, /*ENUM_SLOT_NTY_DEL */
            RRM_OtherRcvConfliDiscDpch, /*ENUM_SLOT_NTY_CONFLICT */
            RRM_NotSendRcvNtyNoRcvSndDpch, /*ENUM_SLOT_NTY_NO_RcvSnd */                
    }    

};

/*************************** 函数实现 ************************************/

/****************************************************************************
* 功    能:  对表中的节点状态对进行添加、删除、重配操作
* 修改历史：
*****************************************************************************/
s32 RRM_ModifyUser2ResDpch
    (STRU_RRM_DPCH_INFO * pstruDpchInfoFreq,
     ENUM_SLOT_ND_STATE enumNodeState,
     ENUM_HL_CFG_TYPE enumCfgType,
     STRU_RRM_RES_USER_INFO struUserPara, u16 u16Pos)
{
    u16 au16Temp[C_RRM_MAX_NODE_NUM * sizeof(STRU_RRM_RES_USER_INFO) + 1];

    if(pstruDpchInfoFreq == C_SYS_NULL)
    {
        ALARM(ALARM_ID_WNC_RRM_NODE_NUM_OUT_BOUND, ALARM_LEVEL_MINOR, 0,0, 0, 0);
        return C_SYS_ERR;    	
    }

    if (enumCfgType == ENUM_HL_CFG_TYPE_ADD)
    {
        /*bgn:chenjj 20170425 add*/
        if((pstruDpchInfoFreq->u16NodeNum == C_RRM_MAX_NODE_NUM) && \
            ((enumNodeState == ENUM_SLOT_ND_SF_Rcv) || (enumNodeState == ENUM_SLOT_ND_SF_Snd)))
        {
            RRM_ResUserInfoDpchInit(&pstruDpchInfoFreq->astruResUserInfo[pstruDpchInfoFreq->u16NodeNum-1]);
            pstruDpchInfoFreq->u16NodeNum -= 1;
        }
        /*end:chenjj 20170425 add*/
        
        if (pstruDpchInfoFreq->u16NodeNum >= C_RRM_MAX_NODE_NUM)
        {
            ALARM(ALARM_ID_WNC_RRM_NODE_NUM_OUT_BOUND, ALARM_LEVEL_MINOR, pstruDpchInfoFreq->u16NodeNum,
                  C_RRM_MAX_NODE_NUM, pstruDpchInfoFreq->u16ResIdx, pstruDpchInfoFreq->enumSlotState);
            return C_SYS_ERR;
        }
        if (u16Pos == pstruDpchInfoFreq->u16NodeNum)
        {
			/*bgn :20190417 zxl add for width and na combine*/
			pstruDpchInfoFreq->astruResUserInfo[u16Pos].au8Rsv[3] = struUserPara.au8Rsv[3];
			pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8ShortorLongCp = struUserPara.u8ShortorLongCp;
			/*end :20190417 zxl add for width and na combine*/
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].enumSlotNodeState = enumNodeState;
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].enumServPri = struUserPara.enumServPri;
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16SrcId = struUserPara.u16SrcId;
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16DstId = struUserPara.u16DstId;
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16NtyId = struUserPara.u16NtyId;
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16PttSrcId = struUserPara.u16PttSrcId;            
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16PttGroupId = struUserPara.u16PttGroupId;   
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8ServType = struUserPara.u8ServType; 

            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8Tfi = struUserPara.u8Tfi;/*发时隙才用, res avg 时其它时隙状态也用*/
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16DstIdInUse = struUserPara.u16DstIdInUse;            

            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16DstIdRvseNet = struUserPara.u16DstIdRvseNet;             
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8DirctRvseNet = struUserPara.u8DirctRvseNet;   
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8SendRvseNodeInfo = struUserPara.u8SendRvseNodeInfo;    
            
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8BlkIdxRvse = struUserPara.u8BlkIdxRvse;  
			/*bgn :20190520 zxl add for width and na combine*/
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8IsDelay =  struUserPara.u8IsDelay; 
			/*bgn :20190520 zxl add for width and na combine*/
                           
            if((struUserPara.u16PttSrcId != U16_INVALID) && (struUserPara.u16PttGroupId != U16_INVALID))
            {
                if((struUserPara.u16PttSrcId == 0) || (struUserPara.u16PttGroupId == 0))
                {
                    SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. RRM_ModifyUser2ResDpch()  u16PttSrcId == 0, u16PttGroupId == 0!\n", _FILE_, __LINE__); 
                    AOM_DebugInfo("file:%s, Line:%d.RRM_ModifyUser2ResDpch err! u16PttSrcId:%d, u16PttGroupId:%d\n",
	                 _FILE_, __LINE__, struUserPara.u16PttSrcId, struUserPara.u16PttSrcId);
                    ALARM(ALARM_ID_WNC_RRM_FUN_PARA_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);  
                    return C_SYS_ERR;
                }
                pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PchType = 1;   
                pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PriPttNode = struUserPara.u8PriPttNode;                    
            }
            else
            {
                pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PchType = 0;     
                pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PriPttNode = U8_INVALID;                        
            }
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PchType = struUserPara.u8PchType;     
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PriPttNode = struUserPara.u8PriPttNode;              
            
            
            /*2016-4-14 chenjingjing modify */
            if (TRUE != g_bLargeLiveTime)
            {
                if(C_WORK_MODE_ADAPTIVE_FREQ_SELECT == g_u8AIWorkMode)
                {
                    pstruDpchInfoFreq->astruResUserInfo[u16Pos].u32MaxLiveTime = 3*C_RRM_LIVE_TIME_DPCH;
                }
                else
                {
                    pstruDpchInfoFreq->astruResUserInfo[u16Pos].u32MaxLiveTime = C_RRM_LIVE_TIME_DPCH;
                }
                
            }
            else
            {
                pstruDpchInfoFreq->astruResUserInfo[u16Pos].u32MaxLiveTime = C_RRM_LIVE_TIME_DPCH_SEGMNT;
            }
            /*2016-4-14 chenjingjing modify */
            //pstruDpchInfoFreq->astruResUserInfo[u16Pos].u32MaxLiveTime = C_RRM_LIVE_TIME_DPCH;
        }
        else if (u16Pos > pstruDpchInfoFreq->u16NodeNum)
        {
            ALARM(ALARM_ID_WNC_RRM_FUN_PARA_ERR, ALARM_LEVEL_MINOR, u16Pos, pstruDpchInfoFreq->u16NodeNum,
                  pstruDpchInfoFreq->u16ResIdx, pstruDpchInfoFreq->enumSlotState);
            return C_SYS_ERR;
        }
        else
        {
            /*将后面的节点信息备份 */
            SP_Memcpy(&au16Temp[0], &pstruDpchInfoFreq->astruResUserInfo[u16Pos],
                      sizeof(pstruDpchInfoFreq->astruResUserInfo[0]) * (pstruDpchInfoFreq->u16NodeNum - u16Pos));
            /* 赋值 */
			/*bgn :20190417 zxl add for width and na combine*/
			pstruDpchInfoFreq->astruResUserInfo[u16Pos].au8Rsv[3] = struUserPara.au8Rsv[3];
			pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8ShortorLongCp = struUserPara.u8ShortorLongCp;
			/*end :20190417 zxl add for width and na combine*/
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].enumSlotNodeState = enumNodeState;
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].enumServPri = struUserPara.enumServPri;
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16SrcId = struUserPara.u16SrcId;
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16DstId = struUserPara.u16DstId;
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16NtyId = struUserPara.u16NtyId;
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16PttSrcId = struUserPara.u16PttSrcId;           
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16PttGroupId = struUserPara.u16PttGroupId;
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8ServType = struUserPara.u8ServType;   /*bgnend:20170113 chenjj modify for am file service*/         

            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8Tfi = struUserPara.u8Tfi;
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16DstIdInUse = struUserPara.u16DstIdInUse;     

            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16DstIdRvseNet = struUserPara.u16DstIdRvseNet;    
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8DirctRvseNet = struUserPara.u8DirctRvseNet;       
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8SendRvseNodeInfo = struUserPara.u8SendRvseNodeInfo;  

            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8BlkIdxRvse = struUserPara.u8BlkIdxRvse; 
			/*bgn :20190520 zxl add for width and na combine*/
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8IsDelay =  struUserPara.u8IsDelay; 
			/*end :20190520 zxl add for width and na combine*/

			SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. RRM_ModifyUser2ResDpch()  2 widthorna:%d,u8SubNetFlag:%d, u16BlkIndex:%d\n", _FILE_,
                          __LINE__,  pstruDpchInfoFreq->astruResUserInfo[u16Pos].au8Rsv[3],pstruDpchInfoFreq->u8SubNetFlag,pstruDpchInfoFreq->u16ResIdx); 
            if((struUserPara.u16PttSrcId != U16_INVALID) && (struUserPara.u16PttGroupId != U16_INVALID))
            {
                if((struUserPara.u16PttSrcId == 0) || (struUserPara.u16PttGroupId == 0))
                {
                    SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. RRM_ModifyUser2ResDpch()  u16PttSrcId == 0, u16PttGroupId == 0!\n", _FILE_, __LINE__);    
                    ALARM(ALARM_ID_WNC_RRM_FUN_PARA_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);  
                    return C_SYS_ERR;
                }
                pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PchType = 1;   
                pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PriPttNode = struUserPara.u8PriPttNode;                 
            }
            else
            {
                pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PchType = 0;     
                pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PriPttNode = U8_INVALID;                  
            }
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PchType = struUserPara.u8PchType;     
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PriPttNode = struUserPara.u8PriPttNode;                
            
            /*2016-4-14 chenjingjing modify */
            if (TRUE != g_bLargeLiveTime)
            {
                if(C_WORK_MODE_ADAPTIVE_FREQ_SELECT == g_u8AIWorkMode)
                {
                    pstruDpchInfoFreq->astruResUserInfo[u16Pos].u32MaxLiveTime =3*C_RRM_LIVE_TIME_DPCH;
                }
                else
                {
                    pstruDpchInfoFreq->astruResUserInfo[u16Pos].u32MaxLiveTime = C_RRM_LIVE_TIME_DPCH;
                }
                
            }
            else
            {
                pstruDpchInfoFreq->astruResUserInfo[u16Pos].u32MaxLiveTime = C_RRM_LIVE_TIME_DPCH_SEGMNT;
            }
            /*2016-4-14 chenjingjing modify */
            //pstruDpchInfoFreq->astruResUserInfo[u16Pos].u32MaxLiveTime = C_RRM_LIVE_TIME_DPCH;
            /*将备份的节点信息存入用户列表 */
            SP_Memcpy(&pstruDpchInfoFreq->astruResUserInfo[u16Pos + 1], &au16Temp[0],
                      sizeof(pstruDpchInfoFreq->astruResUserInfo[0]) * (pstruDpchInfoFreq->u16NodeNum - u16Pos));
        }

        pstruDpchInfoFreq->u16NodeNum += 1;
    }
    else if (enumCfgType == ENUM_HL_CFG_TYPE_DEL)
    {
        if (pstruDpchInfoFreq->u16NodeNum == 0)
        {
            ALARM(ALARM_ID_WNC_RRM_FUN_PARA_ERR, ALARM_LEVEL_MINOR, pstruDpchInfoFreq->u16ResIdx,
                  pstruDpchInfoFreq->enumSlotState, pstruDpchInfoFreq->u16FreqSeq, pstruDpchInfoFreq->enumPchType);
            return C_SYS_ERR;
        }
        if (u16Pos == (pstruDpchInfoFreq->u16NodeNum - 1))
        {
            memset(&pstruDpchInfoFreq->astruResUserInfo[u16Pos], 0, sizeof(pstruDpchInfoFreq->astruResUserInfo[0]));
            RRM_ResUserInfoDpchInit(&pstruDpchInfoFreq->astruResUserInfo[u16Pos]);
        }
        else if (u16Pos >= pstruDpchInfoFreq->u16NodeNum)
        {
            ALARM(ALARM_ID_WNC_RRM_FUN_PARA_ERR, ALARM_LEVEL_MINOR, u16Pos, pstruDpchInfoFreq->u16NodeNum,
                  pstruDpchInfoFreq->u16ResIdx, pstruDpchInfoFreq->enumSlotState);
            return C_SYS_ERR;
        }
        else
        {
            /*将后面的节点信息备份 */
            SP_Memcpy(&au16Temp[0], &pstruDpchInfoFreq->astruResUserInfo[u16Pos + 1],
                      sizeof(pstruDpchInfoFreq->astruResUserInfo[0]) * (pstruDpchInfoFreq->u16NodeNum - u16Pos - 1));
            SP_Memset(&pstruDpchInfoFreq->astruResUserInfo[u16Pos], 0, sizeof(pstruDpchInfoFreq->astruResUserInfo[0]));
            /*将备份的节点信息存入用户列表 */
            SP_Memcpy(&pstruDpchInfoFreq->astruResUserInfo[u16Pos], &au16Temp[0],
                      sizeof(pstruDpchInfoFreq->astruResUserInfo[0]) * (pstruDpchInfoFreq->u16NodeNum - u16Pos - 1));
            /*将最后一个节点用户信息初始化 */
            SP_Memset(&pstruDpchInfoFreq->astruResUserInfo[pstruDpchInfoFreq->u16NodeNum - 1], 0,
                      sizeof(STRU_RRM_RES_USER_INFO));
            RRM_ResUserInfoDpchInit(&pstruDpchInfoFreq->astruResUserInfo[pstruDpchInfoFreq->u16NodeNum - 1]);
        }
        pstruDpchInfoFreq->u16NodeNum -= 1;
    }
    else if (enumCfgType == ENUM_HL_CFG_TYPE_RECFG)
    {
        /*替换 */
        if (u16Pos >= pstruDpchInfoFreq->u16NodeNum)
        {
            ALARM(ALARM_ID_WNC_RRM_FUN_PARA_ERR, ALARM_LEVEL_MINOR, u16Pos, pstruDpchInfoFreq->u16NodeNum,
                  pstruDpchInfoFreq->u16ResIdx, pstruDpchInfoFreq->enumSlotState);
            return C_SYS_ERR;
        }
        memset(&pstruDpchInfoFreq->astruResUserInfo[u16Pos], 0, sizeof(pstruDpchInfoFreq->astruResUserInfo[0]));
        /* 赋值 */
		/*bgn :20190417 zxl add for width and na combine*/
		pstruDpchInfoFreq->astruResUserInfo[u16Pos].au8Rsv[3] = struUserPara.au8Rsv[3];
		pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8ShortorLongCp = struUserPara.u8ShortorLongCp;
	    /*end :20190417 zxl add for width and na combine*/
        pstruDpchInfoFreq->astruResUserInfo[u16Pos].enumSlotNodeState = enumNodeState;
        pstruDpchInfoFreq->astruResUserInfo[u16Pos].enumServPri = struUserPara.enumServPri;
        pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16SrcId = struUserPara.u16SrcId;
        pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16DstId = struUserPara.u16DstId;
        pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16NtyId = struUserPara.u16NtyId;
        pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16PttSrcId = struUserPara.u16PttSrcId;
        pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16PttGroupId = struUserPara.u16PttGroupId;    
        pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8ServType = struUserPara.u8ServType;   /*bgnend:20170113 chenjj modify for am file service*/              

        pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8Tfi = struUserPara.u8Tfi;
        pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16DstIdInUse = struUserPara.u16DstIdInUse;    

        pstruDpchInfoFreq->astruResUserInfo[u16Pos].u16DstIdRvseNet = struUserPara.u16DstIdRvseNet;          
        pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8DirctRvseNet = struUserPara.u8DirctRvseNet;    
        pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8SendRvseNodeInfo = struUserPara.u8SendRvseNodeInfo;     

        pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8BlkIdxRvse = struUserPara.u8BlkIdxRvse;           
    	/*bgn :20190520 zxl add for width and na combine*/
        pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8IsDelay =  struUserPara.u8IsDelay; 
		/*end :20190520 zxl add for width and na combine*/
        if((struUserPara.u16PttSrcId != U16_INVALID) && (struUserPara.u16PttGroupId != U16_INVALID))
        {
            if((struUserPara.u16PttSrcId == 0) || (struUserPara.u16PttGroupId == 0))
            {
                SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. RRM_ModifyUser2ResDpch()  u16PttSrcId == 0, u16PttGroupId == 0!\n", _FILE_, __LINE__);    
                ALARM(ALARM_ID_WNC_RRM_FUN_PARA_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);  
                return C_SYS_ERR;
            }
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PchType = 1;     
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PriPttNode = struUserPara.u8PriPttNode;  
            
        }
        else
        {
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PchType = 0;  
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PriPttNode = U8_INVALID;                   
        }

        pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PchType = struUserPara.u8PchType;     
        pstruDpchInfoFreq->astruResUserInfo[u16Pos].u8PriPttNode = struUserPara.u8PriPttNode;              
        
        /*2016-4-14 chenjingjing modify */
        if (TRUE != g_bLargeLiveTime)
        {
            if(C_WORK_MODE_ADAPTIVE_FREQ_SELECT == g_u8AIWorkMode)
            {
                pstruDpchInfoFreq->astruResUserInfo[u16Pos].u32MaxLiveTime = 3*C_RRM_LIVE_TIME_DPCH;
            }
            else
            {
                pstruDpchInfoFreq->astruResUserInfo[u16Pos].u32MaxLiveTime = C_RRM_LIVE_TIME_DPCH;
            }
            
        }
        else
        {
            pstruDpchInfoFreq->astruResUserInfo[u16Pos].u32MaxLiveTime = C_RRM_LIVE_TIME_DPCH_SEGMNT;
        }
        /*2016-4-14 chenjingjing modify */
        //pstruDpchInfoFreq->astruResUserInfo[u16Pos].u32MaxLiveTime = C_RRM_LIVE_TIME_DPCH;        
    }
    else
    {
        if (pstruDpchInfoFreq->u16NodeNum > 0)
        {
            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. RRM_ModifyUser2ResDpch()  pstruDpchInfoFreq->u16NodeNum:%d\n", _FILE_, __LINE__, pstruDpchInfoFreq->u16NodeNum);    
            ALARM(ALARM_ID_WNC_RRM_FUN_PARA_ERR, ALARM_LEVEL_MINOR, pstruDpchInfoFreq->u16NodeNum, 0, 0, 0);         
            SP_Memset(&pstruDpchInfoFreq->astruResUserInfo[0], 0,
                      sizeof(pstruDpchInfoFreq->astruResUserInfo[0]) * pstruDpchInfoFreq->u16NodeNum);
            pstruDpchInfoFreq->u16NodeNum = 0;
        }
    }

    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 恢复本节点被抢占的资源包括PTT和建链业务
* 修改历史：
*001 2016/2/3    chenjj    create
*002 20170824    chenjj    modify  for  multinet 默认资源模块不恢复
*****************************************************************************/
SYS_BOOL RRM_RecoverPreempSelfRes(u8 u8SubNetFlag, STRU_RRM_PREEMP_SELF_RES_NODE * pstruPreempSelfResNode)
{
    return FALSE;
}
/****************************************************************************
* 功    能: 将被抢占的资源块按照PTT/非PTT 以及LinkId、PTT组排序
* 修改历史：

*****************************************************************************/
void RRM_SortPreempSelfResNodeList
    (STRU_RRM_PREEMP_SELF_BLK_RECORD * pstruPreempSelfBlkRecord,
     STRU_RRM_PREEMP_SELF_RES_NODE_LIST * pstruPreempSelfResNodeList, SYS_BOOL bPtt)
{
    u16 u16I = 0, u16J = 0;
    u16 u16CompareIdNew = U16_INVALID, u16CompareIdOld = U16_INVALID;
    u16 u16CompareIdNewGroupId = U16_INVALID, u16CompareIdOldGroupId = U16_INVALID;
    u8 u8CompareIdNewPri = U8_INVALID, u8CompareIdOldPri = U8_INVALID;

    for (u16I = 0; u16I < pstruPreempSelfBlkRecord->u16BlkNum; u16I++)
    {
        for (u16J = 0; u16J < pstruPreempSelfResNodeList->u16ListSize; u16J++)
        {
            if (bPtt == TRUE)
            {
                u16CompareIdNew = pstruPreempSelfBlkRecord->astPreempSelfInfo[u16I].struResUserInfo.u16PttSrcId;
                u16CompareIdOld = pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u16PttSrcId;
                
                u16CompareIdNewGroupId = pstruPreempSelfBlkRecord->astPreempSelfInfo[u16I].struResUserInfo.u16PttGroupId;
                u16CompareIdOldGroupId = pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u16PttGroupId;
                
                u8CompareIdNewPri = (u8) pstruPreempSelfBlkRecord->astPreempSelfInfo[u16I].struResUserInfo.u8PriPttNode;
                u8CompareIdOldPri = (u8) pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u8PriPttNode;

                if (TRUE == RRM_PttNodeInfoIsIdentical(u16CompareIdNewGroupId, u16CompareIdNew, u8CompareIdNewPri\
                        , u16CompareIdOldGroupId, u16CompareIdOld, u8CompareIdOldPri))
                {
                    pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u16BlkNumLost++;
                    pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u16TsNumLost += pstruPreempSelfBlkRecord->astPreempSelfInfo[u16I].u16TsNum;
                    break;
                }

            }
            else
            {
                u16CompareIdNew = pstruPreempSelfBlkRecord->astPreempSelfInfo[u16I].struResUserInfo.u16LinkId;
                u16CompareIdOld = pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u16LinkId;
                
                if (u16CompareIdNew == u16CompareIdOld)
                {
                    pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u16BlkNumLost++;
                    pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u16TsNumLost += pstruPreempSelfBlkRecord->astPreempSelfInfo[u16I].u16TsNum;
                    break;
                }
            }
        }

        if (u16J == pstruPreempSelfResNodeList->u16ListSize)
        {
            if (C_WNC_RRM_PTTSRC_MAX_NUM == pstruPreempSelfResNodeList->u16ListSize)
            {
                ALARM(ALARM_ID_WNC_RRM_NODE_NUM_OUT_BOUND, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                continue;
            }

            if (bPtt == TRUE)
            {
                pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].bPtt = TRUE;
                pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u8PchType = 1;
                
                pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u16PttSrcId
                    = pstruPreempSelfBlkRecord->astPreempSelfInfo[u16I].struResUserInfo.u16PttSrcId;
                pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u16PttGroupId
                    = pstruPreempSelfBlkRecord->astPreempSelfInfo[u16I].struResUserInfo.u16PttGroupId;
                pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].enumServPri = pstruPreempSelfBlkRecord->astPreempSelfInfo[u16I].struResUserInfo.enumServPri;
                pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u8PriPttNode = pstruPreempSelfBlkRecord->astPreempSelfInfo[u16I].struResUserInfo.u8PriPttNode;      
                pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u8ServType = pstruPreempSelfBlkRecord->astPreempSelfInfo[u16I].struResUserInfo.u8ServType;

            }
            else
            {
                pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].bPtt = FALSE; 
                pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u8PchType = 0;                 
                
                pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u16LinkId = pstruPreempSelfBlkRecord->astPreempSelfInfo[u16I].struResUserInfo.u16LinkId;
                pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].enumServPri = pstruPreempSelfBlkRecord->astPreempSelfInfo[u16I].struResUserInfo.enumServPri;
                pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u8ServType = pstruPreempSelfBlkRecord->astPreempSelfInfo[u16I].struResUserInfo.u8ServType;
            }

            pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u16BlkNumLost = 1;
            pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].u16TsNumLost = pstruPreempSelfBlkRecord->astPreempSelfInfo[u16I].u16TsNum;
            pstruPreempSelfResNodeList->astuPreempSelfResNode[u16J].bRecover = TRUE;
            pstruPreempSelfResNodeList->u16ListSize++;
        }
    }

    return;
}

/****************************************************************************
* 功    能: 非PTT 业务资源被抢占
* 修改历史：
*001 2016/2/3    chenjj    create
*002 20170824    chenjj    modify  for  mutlinet
*****************************************************************************/
s32 RRM_PreempSelfSndProcNonPtt(u8 u8SubNetFlagInd, STRU_RRM_PREEMP_SELF_BLK_RECORD * pstruPreempSelfBlkRecord)
{
    s32 s32Ret = C_SYS_OK;
    u16 u16I = 0, u16DelTsNumAct = 0;
    STRU_RRM_PREEMP_SELF_RES_NODE_LIST struPreempSelfResNodeList;
    STRU_RRM_RES_DEL_PARA struDelPara;         
    
    struPreempSelfResNodeList.u8SubNetFlag = pstruPreempSelfBlkRecord->u8SubNetFlag;
    struPreempSelfResNodeList.u16ListSize = 0;
    
    RRM_SortPreempSelfResNodeList(pstruPreempSelfBlkRecord, &struPreempSelfResNodeList, FALSE);
    
    if (struPreempSelfResNodeList.u16ListSize > 0)
    {
        SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. u8SubNetFlagInd:%d, u8SubNetFlagPreemp:%d, RRM_PreempSelfSndProcNonPtt() -PreempListSize:%d!\n", 
            _FILE_, __LINE__, u8SubNetFlagInd, struPreempSelfResNodeList.u8SubNetFlag, struPreempSelfResNodeList.u16ListSize);
        
        for (u16I = 0; u16I < struPreempSelfResNodeList.u16ListSize; u16I++)
        {
            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,"%s, Line:%d. RRM_PreempSelfSndProcNonPtt() -No:%d, LinkId:%d, BlkNumLost:%d!\n", _FILE_, __LINE__,
                     u16I, struPreempSelfResNodeList.astuPreempSelfResNode[u16I].u16LinkId,struPreempSelfResNodeList.astuPreempSelfResNode[u16I].u16BlkNumLost);
        }
    }


    for (u16I = 0; u16I < struPreempSelfResNodeList.u16ListSize; u16I++)
    {
        if (TRUE != RRM_RecoverPreempSelfRes(struPreempSelfResNodeList.u8SubNetFlag, &struPreempSelfResNodeList.astuPreempSelfResNode[u16I]))
        {
            if(ENUM_HL_RRM_SERV_TYPE_FILE != struPreempSelfResNodeList.astuPreempSelfResNode[u16I].u8ServType)/*bgnend:20170113 chenjj modify for am file service*/
            {
                if(struPreempSelfResNodeList.astuPreempSelfResNode[u16I].u8ServType == (u8)ENUM_HL_RRM_SERV_TYPE_RTSINGAL)
                {
                    SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,"%s, Line:%d. Singnal Alloc res  Be Preemp Check \n", _FILE_, __LINE__);                     
                }

                struDelPara.u8ServType = struPreempSelfResNodeList.astuPreempSelfResNode[u16I].u8ServType;
                struDelPara.u8SubNetFlag = struPreempSelfResNodeList.u8SubNetFlag;
                struDelPara.u16SrcId = g_u16RrmNodeId;
                struDelPara.u16DstId = U16_INVALID;
                struDelPara.u8Pri = (u8) ENUM_HL_SERVICE_PRI_INVALID;
                struDelPara.u8bLink = TRUE;           
                struDelPara.u16LinkId = struPreempSelfResNodeList.astuPreempSelfResNode[u16I].u16LinkId;     
                struDelPara.u16DelTsNum = U16_INVALID;                    
                struDelPara.bExtProc = FALSE;                 
                s32Ret = RRM_ResDelProcDpch(struDelPara, &u16DelTsNumAct);
                if (C_SYS_OK != s32Ret)
                {
                    ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                    return C_SYS_ERR;
                }                
            }
            u16DelTsNumAct = u16DelTsNumAct + struPreempSelfResNodeList.astuPreempSelfResNode[u16I].u16TsNumLost;
            
            s32Ret = RRM_NotifyLinkMngResDel(struPreempSelfResNodeList.u8SubNetFlag, g_u16RrmNodeId, U16_INVALID, (u8) ENUM_HL_SERVICE_PRI_INVALID, TRUE\
                , struPreempSelfResNodeList.astuPreempSelfResNode[u16I].u16LinkId, u16DelTsNumAct,FALSE);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                return C_SYS_ERR;
            }   
        }
    }

    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 主要用于和本地" 邻居收"节点对状态的比对

* 修改历史：
*001 201709146   chenjj   create  for  multinet   
*****************************************************************************/
SYS_BOOL RRM_IfResOccupyInfoIsSame(STRU_RRM_RES_USER_INFO *pstruUserInfo, STRU_DPCH_USE_NTY *pstruDpchInfoNty)
{
    if(pstruDpchInfoNty->u8PchType != pstruUserInfo->u8PchType)
    {
        return FALSE;
    }
    else if(pstruDpchInfoNty->u8PchType == 1)
    {
        if(pstruDpchInfoNty->u8PriPttNode != pstruUserInfo->u8PriPttNode)
        {
            return FALSE;
        }
    }
    else
    {
        if(pstruDpchInfoNty->enumServPri != pstruDpchInfoNty->enumServPri)
        {
            return FALSE;
        }
    }

    return TRUE;
}

/****************************************************************************
* 功    能: 根据收到的空口资源通告消息内容, 
                    判断是否要删除本地其它子网根据该节点先前发送消息更新的节点对
* 修改历史：
*001 20170914    chenjj   create  对于RVSE 状态不作处理(包括自己发自己收)
*****************************************************************************/
SYS_BOOL RRM_IfPreRvseStateDiffNty(STRU_RRM_RES_USER_INFO *pstruRvseUserInfo, STRU_DPCH_USE_NTY *pstruDpchInfoNty)
{
    SYS_BOOL bDiffer = FALSE;

    switch (pstruDpchInfoNty->enumSlotNtyStateFreq1)
    {
        case ENUM_SLOT_NTY_IDLE:
        {
            bDiffer = TRUE;
            break;
        }
        
        case ENUM_SLOT_NTY_SF_Snd:
        case ENUM_SLOT_NTY_SF_Rcv:
        {
            if(pstruRvseUserInfo->enumSlotNodeState != ENUM_SLOT_ND_NOT_RcvSnd)
            {
                bDiffer = TRUE;
            }
            else if(pstruRvseUserInfo->u8PchType != pstruDpchInfoNty->u8PchType)
            {
                bDiffer = TRUE;
            }
            else if(pstruDpchInfoNty->u8PchType == 1)
            {
                if(pstruRvseUserInfo->u16DstIdInUse != C_RRM_NTY_DST_PTTDPCH_OCCUPY)
                {
                    ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, pstruRvseUserInfo->u16DstIdInUse, 0, 0, 0);                             
                }
                if(pstruRvseUserInfo->u8PriPttNode != pstruDpchInfoNty->u8PriPttNode)
                {
                    bDiffer = TRUE;
                }
            }
            else
            {
                if(pstruRvseUserInfo->u16DstIdInUse != C_RRM_NTY_DST_DPCH_OCCUPY)
                {
                    ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, pstruRvseUserInfo->u16DstIdInUse, 0, 0, 0); 
                }
                if(pstruRvseUserInfo->enumServPri != pstruDpchInfoNty->enumServPri)
                {
                    bDiffer = TRUE;
                }                
            }
            break;
        }   
        
        case ENUM_SLOT_NTY_NO_RcvSnd:
        {
            if(pstruRvseUserInfo->enumSlotNodeState != ENUM_SLOT_ND_NBR_Rcv)
            {
                bDiffer = TRUE;
            } 
            else if(pstruRvseUserInfo->u8PchType != pstruDpchInfoNty->u8PchType)
            {
                bDiffer = TRUE;
            }
            else if(pstruDpchInfoNty->u8PchType == 1)
            {
                if(pstruDpchInfoNty->u16NodeId != C_RRM_NTY_DST_PTTDPCH_OCCUPY)
                {
                    ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, pstruDpchInfoNty->u16NodeId, 0, 0, 0);                    
                }
                if(pstruRvseUserInfo->u8PriPttNode != pstruDpchInfoNty->u8PriPttNode)
                {
                    bDiffer = TRUE;
                }
            }
            else
            {
                if(pstruDpchInfoNty->u16NodeId != C_RRM_NTY_DST_DPCH_OCCUPY)
                {
                    ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, pstruDpchInfoNty->u16NodeId, 0, 0, 0);     
                }
                if(pstruRvseUserInfo->enumServPri != pstruDpchInfoNty->enumServPri)
                {
                    bDiffer = TRUE;
                }               
            }
            break;
        }     
        
        default:
        {
            ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, pstruDpchInfoNty->enumSlotNtyStateFreq1, 0, 0, 0);
            break;
        }                    
    }

    return bDiffer;
}
/****************************************************************************
* 功    能: 本地状态"不能发",空口状态"不能收发"
* 修改历史：
*001 20170829  chenjj   create   for  multinet
*****************************************************************************/
s32 RRM_NotSendRcvNtyNoRcvSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16Loop = 0, u16UserPairLoop = 0;
    u16 u16BlkIndex = 0;
    SYS_STATUS s32Ret = C_SYS_OK;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    STRU_RRM_RES_USER_INFO struUserPara;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL; 
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    SP_Memset(&struUserPara, 0, sizeof(struUserPara));

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;   
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);   
    
    for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum; u16Loop++)
    {
        if((pstruDpchInfoFreq->astruResUserInfo[u16Loop].enumSlotNodeState != ENUM_SLOT_ND_NOT_RcvSnd) 
            || (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == g_u16RrmNodeId))
        {
            ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16Loop, pstruDpchInfoFreq->astruResUserInfo[u16Loop].enumSlotNodeState);
            return C_SYS_ERR;            
        }
    }

     /* 跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop]; 
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if (((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                        && (TRUE == RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty))) 
                     || ((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId) 
                            && (TRUE != RRM_IfResOccupyInfoIsSame(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty))))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,C_RRM_NO_DELAY_EFFECT);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
            
            pstruDpchInfoFreqRvse->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreqRvse);
        }
    }
    
    /* 对本子网的影响*/
    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum;)
    {
        if (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == u16NodeId)
        {
            RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, 0, U16_INVALID, U16_INVALID, U8_INVALID,C_RRM_NO_DELAY_EFFECT);            
            s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16Loop);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                return C_SYS_ERR;
            }
        }
        else
        {
            u16Loop++;
        }
    }
	
	 /*20190418 zxl add for width and na combine*/
    struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别 
    struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识

    RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoNty->u8IsDelay);
    if(pstruDpchInfoNty->u8PchType == 1)
    {
        struUserPara.u8PchType = 1;
        struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
    }
    else
    {
        struUserPara.u8PchType = 0;
    }
    struUserPara.u16DstIdInUse = pstruDpchInfoNty->u16NodeId;
    if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
    {
        struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
    }  
    struUserPara.u8SendRvseNodeInfo = pstruDpchInfoNty->u8SendRvseNodeInfo;  
    if(pstruDpchInfoNty->u8SendRvseNodeInfo == 1)
    {
        struUserPara.u16DstIdRvseNet = pstruDpchInfoNty->u16DstIdRvseNet;
        struUserPara.u8DirctRvseNet = pstruDpchInfoNty->u8DirctRvseNet;        
    }    
    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_NOT_RcvSnd, ENUM_HL_CFG_TYPE_ADD, struUserPara, pstruDpchInfoFreq->u16NodeNum);
    if (C_SYS_OK != s32Ret)
    {
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, 0, 0);
        return C_SYS_ERR;
    }  

    pstruDpchInfoFreq->enumSlotState = ENUM_SLOT_STATE_NOT_SEND;      
    
    return C_SYS_OK;
}
/****************************************************************************
* 功    能: 本地状态"不能发",空口状态"删除"
* 修改历史：
*001 20170829  chenjj   create   for  multinet
*****************************************************************************/
s32 RRM_NotSendRcvNtyDelDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, 0, u16ResBlkIdx, u16NodeId, pstruDpchInfoNty->enumSlotNtyStateFreq1);
    return C_SYS_ERR;
}
/****************************************************************************
* 功    能: 本地状态"不能发",空口状态"邻居发"
* 修改历史：
*001 20170829  chenjj   create   for  multinet
*****************************************************************************/
s32 RRM_NotSendRcvNtyNbrSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{ 
    ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, 0, u16ResBlkIdx, u16NodeId, pstruDpchInfoNty->enumSlotNtyStateFreq1);
    return C_SYS_ERR;
}
/****************************************************************************
* 功    能: 本地状态"不能发",空口状态"自己收"
* 修改历史：
*001 20170829  chenjj   create   for  multinet
*****************************************************************************/
s32 RRM_NotSendRcvNtySfRcvDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16Loop = 0, u16UserPairLoop=0;
    u16 u16BlkIndex = 0;
    SYS_STATUS s32Ret = C_SYS_OK;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    STRU_RRM_RES_USER_INFO struUserPara;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    SP_Memset(&struUserPara, 0, sizeof(struUserPara));
    
    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);   

    for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum; u16Loop++)
    {
        if((pstruDpchInfoFreq->astruResUserInfo[u16Loop].enumSlotNodeState != ENUM_SLOT_ND_NOT_RcvSnd) 
            || (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == g_u16RrmNodeId))
        {
            ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16Loop, pstruDpchInfoFreq->astruResUserInfo[u16Loop].enumSlotNodeState);
            return C_SYS_ERR;            
        }
    }   
    
     /* 跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop]; 
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if (((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                        && (TRUE == RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty))) 
                    ||(pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
            
            pstruDpchInfoFreqRvse->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreqRvse);
        }
    }

    /* 对本子网的影响*/
    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum;)
    {
        if (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == u16NodeId)
        {
            RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, 0, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreq->astruResUserInfo[u16Loop].u8IsDelay);            
            s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16Loop);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                return C_SYS_ERR;
            }
        }
        else
        {
            u16Loop++;
        }
    }
	
	 /*bgn :20190418 zxl add for width and na combine*/
    struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别 
    struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识
    /*end :20190418 zxl add for width and na combine*/
    RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, pstruDpchInfoNty->u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoNty->u8IsDelay);
    if(pstruDpchInfoNty->u8PchType == 1)
    {
        struUserPara.u8PchType = 1;
        struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
    }
    else
    {
        struUserPara.u8PchType = 0;
    }
    if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
    {
        struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
    }    
    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_NBR_Rcv, ENUM_HL_CFG_TYPE_ADD, struUserPara, 0);
    if (C_SYS_OK != s32Ret)
    {
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, 0, 0);
        return C_SYS_ERR;
    }  

    pstruDpchInfoFreq->enumSlotState = ENUM_SLOT_STATE_NBR_RcvSnd;      
    
    return C_SYS_OK;
}
/****************************************************************************
* 功    能: 本地状态"不能发",空口状态"自己发"
* 修改历史：
*001 20170829  chenjj   create   for  multinet
*****************************************************************************/
s32 RRM_NotSendRcvNtySfSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16Loop = 0, u16UserPairLoop = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    u16 u16BlkIndex = 0;
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_RES_USER_INFO struUserPara;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    SP_Memset(&struUserPara, 0, sizeof(struUserPara));
    
    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);   
    
    for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum; u16Loop++)
    {
        if((pstruDpchInfoFreq->astruResUserInfo[u16Loop].enumSlotNodeState != ENUM_SLOT_ND_NOT_RcvSnd) 
            || (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == g_u16RrmNodeId))
        {
            ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16Loop, pstruDpchInfoFreq->astruResUserInfo[u16Loop].enumSlotNodeState);
            return C_SYS_ERR;            
        }
    } 
    
    /*跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if (((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                        && (TRUE == RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty))) 
                    ||(pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
            
            pstruDpchInfoFreqRvse->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreqRvse);
        }
    }
    
    /*对本子网的影响*/
    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum;)
    {
        if ((pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == u16NodeId))
        {
            RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, 0, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreq->astruResUserInfo[u16Loop].u8IsDelay);            
            s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16Loop);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                return C_SYS_ERR;
            }
        }
        else
        {
            u16Loop++;
        }
    }
	 /*bgn :20190418 zxl add for width and na combine*/
    struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别 
    struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识
    /*end :20190418 zxl add for width and na combine*/
    RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, pstruDpchInfoNty->u16GroupId, U8_INVALID,pstruDpchInfoNty->u8IsDelay);
    if(pstruDpchInfoNty->u8PchType == 1)
    {
        struUserPara.u8PchType = 1;
        struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
    }
    else
    {
        struUserPara.u8PchType = 0;
    }
    struUserPara.u16DstIdInUse = pstruDpchInfoNty->u16NodeIdInUse;
    if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
    {
        struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
    }    
    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_SF_Rcv, ENUM_HL_CFG_TYPE_ADD, struUserPara, 0);
    if (C_SYS_OK != s32Ret)
    {
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, 0, 0);
        return C_SYS_ERR;
    }  

    pstruDpchInfoFreq->enumSlotState = ENUM_SLOT_STATE_SF_Rcv;      

    /* 跨网节点重置其它子网上的时隙状态*/
    if((RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE) && (pstruDpchInfoFreq->enumSlotState == ENUM_SLOT_STATE_SF_Rcv))
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];

            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;
            
            if(C_SYS_OK != RRM_ResetRvseStateIfUpdateRcvSnd(pstruDpchInfoFreqRvse, C_RRM_CFG_TYPE_ADD, pstruDpchInfoFreq))
            {
	         ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, 0, 0);
	         return C_SYS_ERR;                        	
            }				
        }
    }

    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 本地状态"不能发",空口状态"空闲"
* 修改历史：
*001 20170829  chenjj   create   for  multinet
*****************************************************************************/
s32 RRM_NotSendRcvNtyIdleDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16Loop = 0, u16UserPairLoop = 0;
    u16 u16BlkIndex = 0;
    SYS_STATUS s32Ret = C_SYS_OK;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    STRU_RRM_RES_USER_INFO struUserPara;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL; 
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);   

    for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum; u16Loop++)
    {
        if((pstruDpchInfoFreq->astruResUserInfo[u16Loop].enumSlotNodeState != ENUM_SLOT_ND_NOT_RcvSnd) 
            || (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == g_u16RrmNodeId))
        {
            ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16Loop, pstruDpchInfoFreq->astruResUserInfo[u16Loop].enumSlotNodeState);
            return C_SYS_ERR;            
        }
    }
    
    SP_Memset(&struUserPara, 0, sizeof(struUserPara));    
    
     /* 跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
        
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if ((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                    ||(pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
            
            pstruDpchInfoFreqRvse->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreqRvse);
        }
    }
    
    /* 消除对本子网的影响*/
    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum;)
    {
        if (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == u16NodeId)
        {
            RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, 0, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreq->astruResUserInfo[u16Loop].u8IsDelay);            
            s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16Loop);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                return C_SYS_ERR;
            }
        }
        else
        {
            u16Loop++;
        }
    }

    if(pstruDpchInfoFreq->u16NodeNum == 0)
    {
        pstruDpchInfoFreq->enumSlotState = ENUM_SLOT_STATE_IDLE;
    }

    return C_SYS_OK;
}
/****************************************************************************
* 功    能: 本地状态"本节点不能收发",空口状态"不能收发"
* 修改历史：
*001 20170829  chenjj   create   for  multinet
*****************************************************************************/
s32 RRM_RvseUseRcvNtyNoRcvSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16Loop = 0, u16UserPair = 0;
    u16 u16BlkIndex = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;    
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_RES_USER_INFO struUserPara;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);

    SP_Memset(&struUserPara, 0, sizeof(struUserPara));

    //201803311740 add by chenjj
    if(pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse == C_RRM_NTY_DST_CPCH_OCCUPY)
    {
        //return C_SYS_OK;
    }

    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum;)
    {
        if ((pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == u16NodeId) 
            || ((pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16SrcId == u16NodeId) 
                   && (pstruDpchInfoFreq->astruResUserInfo[u16Loop].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv)))
        {
            RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, 0, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreq->astruResUserInfo[u16Loop].u8IsDelay);            
            s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16Loop);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                return C_SYS_ERR;
            }
        }
        else
        {
            u16Loop++;
        }
    }  

    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
    {
        u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];

        if((ENUM_HL_PCH_TYPE)pstruDpchInfoFreq->au8PchTypeRvse[u16Loop] != ENUM_PCH_TYPE_DPCH)
        {
            ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, u16BlkIndex, u8SubNetFlagRvse, pstruDpchInfoFreq->au8PchTypeRvse[u16Loop], u16NodeId); 
            return C_SYS_ERR;                            
        } 
        
        pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

        for(u16UserPair = 0; u16UserPair < pstruDpchInfoFreqRvse->u16NodeNum;)
        {
            if (((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPair].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv)
                     && (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPair].u16SrcId == u16NodeId) 
                     && (TRUE != RRM_IfResOccupyInfoIsSame(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPair], pstruDpchInfoNty))) 
                || ((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPair].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv) 
                        && (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPair].u16NtyId == u16NodeId) 
                        && (TRUE == RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPair], pstruDpchInfoNty))))
            {
                RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, 0, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPair].u8IsDelay);            
                s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPair);
                if (C_SYS_OK != s32Ret)
                {
                    ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                    return C_SYS_ERR;
                }
            } 
            else
            {
                u16UserPair++;
            }
        }
    }
     
    /* 添加"不能发"节点对*/
	/*20190418 zxl add for width and na combine*/
	struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别 
	struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识

    RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoNty->u8IsDelay);
    if(pstruDpchInfoNty->u8PchType == 1)
    {
        struUserPara.u8PchType = 1;
        struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
    }
    else
    {
        struUserPara.u8PchType = 0;
    }
    struUserPara.u16DstIdInUse = pstruDpchInfoNty->u16NodeId;
    if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
    {
        struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
    }
    struUserPara.u8SendRvseNodeInfo = pstruDpchInfoNty->u8SendRvseNodeInfo;  
    if(pstruDpchInfoNty->u8SendRvseNodeInfo == 1)
    {
        struUserPara.u16DstIdRvseNet = pstruDpchInfoNty->u16DstIdRvseNet;
        struUserPara.u8DirctRvseNet = pstruDpchInfoNty->u8DirctRvseNet;      
    }    
    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_NOT_RcvSnd, ENUM_HL_CFG_TYPE_ADD, struUserPara, 1);
    if (C_SYS_OK != s32Ret)
    {
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, 0, 0);
        return C_SYS_ERR;
    }
  
    return C_SYS_OK;
}
/****************************************************************************
* 功    能: 本地状态"本节点不能收发",空口状态"删除"
* 修改历史：
*001 20170829  chenjj   create   for  multinet
*****************************************************************************/
s32 RRM_RvseUseRcvNtyDelDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{   
    ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, 0, u16ResBlkIdx, u16NodeId, pstruDpchInfoNty->enumSlotNtyStateFreq1);
    return C_SYS_ERR;
}
/****************************************************************************
* 功    能: 本地状态"本节点不能收发",空口状态"邻居发"
* 修改历史：
*001 20170829  chenjj   create   for  multinet
*****************************************************************************/
s32 RRM_RvseUseRcvNtyNbrSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{   
    ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, 0, u16ResBlkIdx, u16NodeId, pstruDpchInfoNty->enumSlotNtyStateFreq1);
    return C_SYS_ERR;
}
/****************************************************************************
* 功    能: 本地状态"本节点不能收发",空口状态"自己收"
* 修改历史：
*001 20170829  chenjj   create   for  multinet
*****************************************************************************/
s32 RRM_RvseUseRcvNtySfRcvDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16UserPair = 0;
    u16 u16Loop = 0;
    u16 u16BlkIndex = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_RES_USER_INFO struUserPara;  
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    SP_Memset(&struUserPara, 0, sizeof(struUserPara));

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);
    
    if(pstruDpchInfoNty->u16NodeId == g_u16RrmNodeId)
    {
        return C_SYS_OK;
    }
    //201803311740 add by chenjj
    if(pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse == C_RRM_NTY_DST_CPCH_OCCUPY)
    {
        //201804092030 add by zxl
        //return C_SYS_OK;
    }
    
    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum;)
    {
        if ((pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16SrcId == u16NodeId) 
            || (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == u16NodeId))
        {
            RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, 0, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreq->astruResUserInfo[u16Loop].u8IsDelay);            
            s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16Loop);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                return C_SYS_ERR;
            }
        }
        else
        {
            u16Loop++;
        }
    }   

    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
    {
        u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];

        if((ENUM_HL_PCH_TYPE)pstruDpchInfoFreq->au8PchTypeRvse[u16Loop] != ENUM_PCH_TYPE_DPCH)
        {
            ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, u16BlkIndex, u8SubNetFlagRvse, pstruDpchInfoFreq->au8PchTypeRvse[u16Loop], u16NodeId); 
            return C_SYS_ERR;                            
        } 
        
        pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

        for(u16UserPair = 0; u16UserPair < pstruDpchInfoFreqRvse->u16NodeNum;)
        {
            if ((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPair].u16SrcId == u16NodeId) 
                || ((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPair].u16NtyId == u16NodeId) 
                        && (TRUE == RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPair], pstruDpchInfoNty))))
            {
                RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, 0, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPair].u8IsDelay);            
                s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPair);
                if (C_SYS_OK != s32Ret)
                {
                    ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                    return C_SYS_ERR;
                }
            } 
            else
            {
                u16UserPair++;
            }
        }

        pstruDpchInfoFreqRvse->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreqRvse);
    }
	 /*bgn :20190418 zxl add for width and na combine*/
    struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别
    struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识
    /*end :20190418 zxl add for width and na combine*/
    RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, pstruDpchInfoNty->u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoNty->u8IsDelay);
    if(pstruDpchInfoNty->u8PchType == 1)
    {
        struUserPara.u8PchType = 1;
        struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
    }
    else
    {
        struUserPara.u8PchType = 0;
    }
    if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
    {
        struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
    }    
    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_NBR_Rcv, ENUM_HL_CFG_TYPE_ADD, struUserPara, pstruDpchInfoFreq->u16NodeNum);
    if (C_SYS_OK != s32Ret)
    {
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, 0, 0);
        return C_SYS_ERR;
    }

    pstruDpchInfoFreq->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreq);


    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 本地状态"本节点不能收发",空口状态"自己发"
* 修改历史：
*001 20170829  chenjj   create   for  multinet
* 注意: 多跨网节点 如果跨网节点之间2 个子网上抢占通信需
               等待一个子网资源释放才能发起其它子网业务- 该限制以后可改
               当支持节点切换时, 普通节点也存在该问题( 均针对同等优先级抢占)
*002 20200815  Cjj modify 按融合波形协议文档,同优先级改成优先保证上级子网的资源占用
*****************************************************************************/
s32 RRM_RvseUseRcvNtySfSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16Pos = 0;
    u16 u16BlkIndex = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    u16 u16Loop = 0, u16UserPairLoop;
    SYS_BOOL bOccupySelf = FALSE;
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_RES_USER_INFO struUserPara;
    ENUM_HL_SERVICE_PRI enumPriLocal = ENUM_HL_SERVICE_PRI_INVALID;
    u8 u8PriPttNodeLocal = 0;      
    STRU_RRM_RES_USER_INFO stPreempInfoRecord;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;
    
    SP_Memset(&struUserPara, 0, sizeof(struUserPara));
    SP_Memcpy(&stPreempInfoRecord, &pstruDpchInfoFreq->astruResUserInfo[0], sizeof(stPreempInfoRecord));

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);

    /*20200821,mod bug*/
    if(pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId == g_u16RrmNodeId)
    {
        if((1 ==g_bPreempSamePriDpch) && (1 == pstruDpchInfoFreq->astruResUserInfo[0].au8Rsv[1]))
        {
            enumPriLocal =  ENUM_HL_SERVICE_PRI_3;
            u8PriPttNodeLocal = pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode;
            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
                     "%s, Line:%d. RRM_RvseUseRcvNtySfSndDpch() Self Is prompting PRI->ENUM_HL_SERVICE_PRI_3, u8SubNetFlag:%d BlkIdx:%d self_id:%d  notify_id:%d\n",
                     _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);        
        }
        else
        {
            enumPriLocal =  pstruDpchInfoFreq->astruResUserInfo[0].enumServPri;
            u8PriPttNodeLocal = pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode;        
        }        
    }
    else
    {
        enumPriLocal =  pstruDpchInfoFreq->astruResUserInfo[0].enumServPri;
        u8PriPttNodeLocal = pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode;          
    }
   

    //201803311740 add by chenjj
    if(pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse == C_RRM_NTY_DST_CPCH_OCCUPY)
    {
        //201804092030 add by zxl
       // return C_SYS_OK;
    }    

    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum;)
    {
        if ((pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == u16NodeId) 
            || ((pstruDpchInfoFreq->astruResUserInfo[u16Loop].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv) 
                   && (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16SrcId == u16NodeId) 
                   && (TRUE != RRM_IfResOccupyInfoIsSame(&pstruDpchInfoFreq->astruResUserInfo[u16Loop], pstruDpchInfoNty))))
        {
            RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, 0, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreq->astruResUserInfo[u16Loop].u8IsDelay);            
            s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16Loop);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                return C_SYS_ERR;
            }
        }
        else
        {
            u16Loop++;
        }
    }

    if(u16NodeId == pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId)
    {
        /*+++++++++++++++++++++++2017-10-12 add conflict tip info++++++++++++++++++++++++++ */
        SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
                 "%s, Line:%d. DPCH Service Update!(RvseUseRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d self_id:%d  selfntyid:%d, notify_id:%d\n",
                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId, u16NodeId);
	    AOM_DebugInfo("file:%s, Line:%d.DPCH Service Update!(RvseUseRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d self_id:%d  selfntyid:%d, notify_id:%d\n",
                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId, u16NodeId);
        /*+++++++++++++++++++++++2017-10-12 add conflict tip info++++++++++++++++++++++++++ */ 
        
        /* 后来的替换原有的*/
	    /*20190418 zxl add for width and na combine*/
	    struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别 
	    struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识

        RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, pstruDpchInfoNty->u16GroupId, U8_INVALID,pstruDpchInfoNty->u8IsDelay);           
        if(pstruDpchInfoNty->u8PchType == 1)
        {    
            struUserPara.u8PchType = 1;
            struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;         
        }
        else
        {
            struUserPara.u8PchType = 0;
        }
        struUserPara.u16DstIdInUse = pstruDpchInfoNty->u16NodeIdInUse;     
        if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
        {
            struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
        }
        s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_SF_Rcv, ENUM_HL_CFG_TYPE_RECFG, struUserPara, 0);
        if (C_SYS_OK != s32Ret)
        {
            ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, 0, 0);
            return C_SYS_ERR;
        }
        pstruDpchInfoFreq->enumSlotState = ENUM_SLOT_STATE_SF_Rcv;   

        for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for(u16UserPairLoop=0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId)
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, 0, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);            
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                        return C_SYS_ERR;
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
            
            pstruDpchInfoFreqRvse->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreqRvse);

            if(C_SYS_OK != RRM_ResetRvseStateIfUpdateRcvSnd(pstruDpchInfoFreqRvse, C_RRM_CFG_TYPE_ADD, pstruDpchInfoFreq))
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                return C_SYS_ERR;                       	
            }			
            
        }       
        
    }
    else
    {
        /*+++++++++++++++++++++++2017-10-12 add conflict tip info++++++++++++++++++++++++++ */
        SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
                 "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d self_id:%d  notify_id:%d\n",
                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);
        SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
                 "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend---) selfsrc:%d, selfdst:%d, selfServpri:%d, selfpttNodepri:%d, selfpchtype:%d, ntyidInUse:%d, ntyenumServPri:%d, ntypttNodepri:%d, ntypchtype:%d\n",
                 _FILE_, __LINE__, pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId
                 ,pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse
                 ,pstruDpchInfoFreq->astruResUserInfo[0].enumServPri
                 ,pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode
                 , pstruDpchInfoFreq->astruResUserInfo[0].u8PchType
                 ,pstruDpchInfoNty->u16NodeIdInUse
                 ,pstruDpchInfoNty->enumServPri
                 ,pstruDpchInfoNty->u8PriPttNode
                 ,pstruDpchInfoNty->u8PchType);

	    AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(RvseUseRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d self_id:%d  notify_id:%d\n",
                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);
		AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(RvseUseRcvSelfSend2-1) selfsrc:%d, selfdst:%d, selfServpri:%d, selfpttNodepri:%d, selfpchtype:%d\n",
                 _FILE_, __LINE__, pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId
                 ,pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse
                 ,pstruDpchInfoFreq->astruResUserInfo[0].enumServPri
                 ,pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode
                 , pstruDpchInfoFreq->astruResUserInfo[0].u8PchType);
		AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(RvseUseRcvSelfSend2-2) ntyidInUse:%d, ntyServpri:%d, ntypttNodepri:%d, ntypchtype:%d\n",
                 _FILE_, __LINE__,pstruDpchInfoNty->u16NodeIdInUse
                 ,pstruDpchInfoNty->enumServPri
                 ,pstruDpchInfoNty->u8PriPttNode
                 ,pstruDpchInfoNty->u8PchType);
   
        ALARM(ALARM_ID_WNC_RRM_DPCH_CONFLICT_IND, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);
        /*+++++++++++++++++++++++2017-10-12 add conflict tip info++++++++++++++++++++++++++ */          
        /* 冲突解决*/

        //if((C_ENUM_DOUBLE_LINK_STATUS == RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag)) 
        //|| (C_ENUM_DOUBLE_LINK_GOOD_STATUS == RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag))
        //|| (C_ENUM_DOUBLE_LINK_SINGLE_GOOD_STATUS == RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag)))
        //{
               /*该资源块本节点在其它子网上用作公传,不退避*/
            if(pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse == C_RRM_NTY_DST_CPCH_OCCUPY)
            {
                SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. RRM_RvseUseRcvNtySfSndDpch() RvseState Is CPCH OCCUPY, u8SubNetFlag:%d, u16ResBlkIdx:%d, u8NodeType:%d\n",
                    _FILE_,__LINE__, u8SubNetFlag, u16ResBlkIdx, RRM_GetNodeType());
				
	            AOM_DebugInfo("file:%s, Line:%d.RRM_RvseUseRcvNtySfSndDpch() RvseState Is CPCH OCCUPY, u8SubNetFlag:%d, u16ResBlkIdx:%d, u8NodeType:%d\n",
                    _FILE_,__LINE__, u8SubNetFlag, u16ResBlkIdx, RRM_GetNodeType());
		
                bOccupySelf = TRUE;
            }
            else if(pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse == C_RRM_NTY_DST_DPCH_OCCUPY)
            {
                 /*对跨网节点来说，优先级相同时本节点不退避->20200815修改条件*/
                if(enumPriLocal < pstruDpchInfoNty->enumServPri)
                {
                    if((C_ENUM_DOUBLE_LINK_STATUS == RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag)))
                    {
                    
                        bOccupySelf = TRUE;
                    }
                    else
                    {
                        if(pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId == g_u16RrmNodeId)
                        {
                            bOccupySelf = TRUE;      
                            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=TRUE\n",
                                _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);     
	                        AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=TRUE\n",
                                _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);
                        }
                        else 
                        {
                            bOccupySelf = FALSE;
                            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=FALSE\n",
                                _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);     
	                        AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=FALSE\n",
                                _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);
                        }
                    }

                }
                else if(enumPriLocal == pstruDpchInfoNty->enumServPri)
                {
                    /*20200815,按融合波形文档,优先级相同时改成优先保障上级子网的资源使用*/
                    if(C_RRM_NODE_TYPE_NET1 == u8SubNetFlag)
                    {
                        bOccupySelf = FALSE;
                    }
                    else
                    {
                        if((C_ENUM_DOUBLE_LINK_STATUS == RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag)))
                        {
                        
                            bOccupySelf = TRUE;
                        }
                        else
                        {
                            if(pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId == g_u16RrmNodeId)
                            {
                                bOccupySelf = TRUE;      
                                SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=TRUE\n",
                                    _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);     
    	                        AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=TRUE\n",
                                    _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);
                            }
                            else 
                            {
                                bOccupySelf = FALSE;
                                SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=FALSE\n",
                                    _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);     
    	                        AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=FALSE\n",
                                    _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);
                            }
                        }                   
                    }                
                }
                else
                {
                    bOccupySelf = FALSE;
                }
            }
            else if(pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse == C_RRM_NTY_DST_PTTDPCH_OCCUPY)
            {
                if(pstruDpchInfoNty->u8PchType == 1)
                {
                    /*对跨网节点来说，优先级相同时本节点不退避-20200815修改条件*/
                    if(pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode < pstruDpchInfoNty->u8PriPttNode)
                    {
                        if((C_ENUM_DOUBLE_LINK_STATUS == RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag))) 
                        {
                            bOccupySelf = TRUE;                       
                        }
                        else
                        {
                            //bOccupySelf = FALSE;      
                            //SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d\n",
                                //_FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag));  
                            if(pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId == g_u16RrmNodeId)
                            {
                                bOccupySelf = TRUE;      
                                SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=TRUE\n",
                                    _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);  
	                           AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=TRUE\n",
                                    _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);
                            }
                            else 
                            {
                                bOccupySelf = FALSE;
                                SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=FALSE\n",
                                    _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);    
	                           AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=FALSE\n",
                                    _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);
                            }                                
                        }
                    }
                    else if(pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode == pstruDpchInfoNty->u8PriPttNode)
                    {
                        /*20200815,按融合波形文档,优先级相同时改成优先保障上级子网的资源使用*/
                        if(C_RRM_NODE_TYPE_NET1 == u8SubNetFlag)
                        {
                            bOccupySelf = FALSE;
                        } 
                        else
                        {
                            if((C_ENUM_DOUBLE_LINK_STATUS == RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag))) 
                            {
                                bOccupySelf = TRUE;                       
                            }
                            else
                            {
                                //bOccupySelf = FALSE;      
                                //SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d\n",
                                    //_FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag));  
                                if(pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId == g_u16RrmNodeId)
                                {
                                    bOccupySelf = TRUE;      
                                    SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=TRUE\n",
                                        _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);  
    	                           AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=TRUE\n",
                                        _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);
                                }
                                else 
                                {
                                    bOccupySelf = FALSE;
                                    SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=FALSE\n",
                                        _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);    
    	                           AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=FALSE\n",
                                        _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);
                                }                                
                            }                            
                        }
                    }
                    else
                    {
                        bOccupySelf = FALSE;
                    }           
                }
                else
                {
                    /*对跨网节点来说，优先级相同时本节点不退避-20200815修改条件*/
                    if(enumPriLocal < pstruDpchInfoNty->enumServPri)
                    {
                        if((C_ENUM_DOUBLE_LINK_STATUS == RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag))) 
                        {
                            bOccupySelf = TRUE;                       
                        }
                        else
                        {
                            //bOccupySelf = FALSE;      
                            //SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d\n",
                                //_FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag));                            
                            if(pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId == g_u16RrmNodeId)
                            {
                                bOccupySelf = TRUE;      
                                SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=TRUE\n",
                                    _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);   
	                           AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=TRUE\n",
                                    _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);
                            }
                            else 
                            {
                                bOccupySelf = FALSE;
                                SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=FALSE\n",
                                    _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);   
	                           AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=FALSE\n",
                                    _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);
                            }
                          }
                        }
                        else if(enumPriLocal == pstruDpchInfoNty->enumServPri)
                        {
                            /*20200815,按融合波形文档,优先级相同时改成优先保障上级子网的资源使用*/
                            if(C_RRM_NODE_TYPE_NET1 == u8SubNetFlag)
                            {
                                bOccupySelf = FALSE;
                            }
                            else
                            {
                                if((C_ENUM_DOUBLE_LINK_STATUS == RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag))) 
                                {
                                    bOccupySelf = TRUE;                       
                                }
                                else
                                {
                                    //bOccupySelf = FALSE;      
                                    //SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d\n",
                                        //_FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag));                            
                                    if(pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId == g_u16RrmNodeId)
                                    {
                                        bOccupySelf = TRUE;      
                                        SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=TRUE\n",
                                            _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);   
        	                           AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=TRUE\n",
                                            _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);
                                    }
                                    else 
                                    {
                                        bOccupySelf = FALSE;
                                        SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=FALSE\n",
                                            _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);   
        	                           AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, u16SrcIdLocal:%d, bOccupySelf=FALSE\n",
                                            _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId);
                                    }
                                  }                               
                            }
                        }
                        else
                        {
                            bOccupySelf = FALSE;
                        }            
                }
            }
            else
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16NodeId, pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse);
                return C_SYS_ERR;        
            }           
        //}
        //else
        //{
            //bOccupySelf = FALSE;
            //SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(RvseUseRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d\n",
                    // _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag));             
        //}
  
        
        /*空口占用*/
        if(bOccupySelf != TRUE)
        {
			/*20190418 zxl add for width and na combine*/
			struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别 
			struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识

             RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, pstruDpchInfoNty->u16GroupId, U8_INVALID,pstruDpchInfoNty->u8IsDelay);           
            if(pstruDpchInfoNty->u8PchType == 1)
            {    
                struUserPara.u8PchType = 1;
                struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;         
            }
            else
            {
                struUserPara.u8PchType = 0;
            }
            struUserPara.u16DstIdInUse = pstruDpchInfoNty->u16NodeIdInUse;     
            if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
            {
                struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
            }
            s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_SF_Rcv, ENUM_HL_CFG_TYPE_RECFG, struUserPara, u16Pos);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, 0, 0);
                return C_SYS_ERR;
            }
            pstruDpchInfoFreq->enumSlotState = ENUM_SLOT_STATE_SF_Rcv;
            
            /*更新对称频点上的节点对状态*/
            for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
            {
                u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];

                if((ENUM_HL_PCH_TYPE)pstruDpchInfoFreq->au8PchTypeRvse[u16Loop] != ENUM_PCH_TYPE_DPCH)
                {
                    ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, u16BlkIndex, u8SubNetFlagRvse, pstruDpchInfoFreq->au8PchTypeRvse[u16Loop], u16NodeId); 
                    return C_SYS_ERR;                            
                } 
            
                pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;  

                /*记录被抢占的资源块*/
                if(pstruDpchInfoFreqRvse->enumSlotState == ENUM_SLOT_STATE_SF_Snd)
                {
                    if (pstruDpchInfoFreqRvse->astruResUserInfo[0].bLink == TRUE)
                    {
                        SP_Memcpy(&g_stPreempSelfBlkRecord[u8SubNetFlagRvse].astPreempSelfInfo[g_stPreempSelfBlkRecord[u8SubNetFlagRvse].u16BlkNum].struResUserInfo
                            , &pstruDpchInfoFreqRvse->astruResUserInfo[0], sizeof(pstruDpchInfoFreqRvse->astruResUserInfo[0]));
                        g_stPreempSelfBlkRecord[u8SubNetFlagRvse].astPreempSelfInfo[g_stPreempSelfBlkRecord[u8SubNetFlagRvse].u16BlkNum].bAlloc = TRUE;
                        g_stPreempSelfBlkRecord[u8SubNetFlagRvse].astPreempSelfInfo[g_stPreempSelfBlkRecord[u8SubNetFlagRvse].u16BlkNum].u16ResBlkIdx = u16ResBlkIdx;
                        g_stPreempSelfBlkRecord[u8SubNetFlagRvse].astPreempSelfInfo[g_stPreempSelfBlkRecord[u8SubNetFlagRvse].u16BlkNum].u16TsNum = pstruDpchInfoFreqRvse->u16TsNum;
                        g_stPreempSelfBlkRecord[u8SubNetFlagRvse].u16BlkNum++;
                    }
                    
                    if(pstruDpchInfoFreqRvse->astruResUserInfo[0].u8PchType == 1)
                    {
                        SP_Memcpy(&g_stPreempSelfBlkRecordPtt[u8SubNetFlagRvse].astPreempSelfInfo[g_stPreempSelfBlkRecordPtt[u8SubNetFlagRvse].u16BlkNum].struResUserInfo
                            , &pstruDpchInfoFreqRvse->astruResUserInfo[0], sizeof(pstruDpchInfoFreqRvse->astruResUserInfo[0]));
                        g_stPreempSelfBlkRecordPtt[u8SubNetFlagRvse].astPreempSelfInfo[g_stPreempSelfBlkRecordPtt[u8SubNetFlagRvse].u16BlkNum].bAlloc = TRUE;
                        g_stPreempSelfBlkRecordPtt[u8SubNetFlagRvse].astPreempSelfInfo[g_stPreempSelfBlkRecordPtt[u8SubNetFlagRvse].u16BlkNum].u16ResBlkIdx = u16ResBlkIdx;
                        g_stPreempSelfBlkRecordPtt[u8SubNetFlagRvse].astPreempSelfInfo[g_stPreempSelfBlkRecordPtt[u8SubNetFlagRvse].u16BlkNum].u16TsNum = pstruDpchInfoFreqRvse->u16TsNum;
                        g_stPreempSelfBlkRecordPtt[u8SubNetFlagRvse].u16BlkNum++;            
                    }               
                }

                RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, 0, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[0].u8IsDelay);            
                s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, 0);
                if (C_SYS_OK != s32Ret)
                {
                    ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                    return C_SYS_ERR;
                } 

                for(u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
                {
                    if((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId) 
                        || ((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                               && (TRUE != RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty))) 
                        || (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == stPreempInfoRecord.u16SrcId))
                    {
                        RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, 0, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);            
                        s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                        if (C_SYS_OK != s32Ret)
                        {
                            ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                            return C_SYS_ERR;
                        }                        
                    }
                    else
                    {
                        u16UserPairLoop++;
                    }
                }

                pstruDpchInfoFreqRvse->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreqRvse);

                if(C_SYS_OK != RRM_ResetRvseStateIfUpdateRcvSnd(pstruDpchInfoFreqRvse, C_RRM_CFG_TYPE_ADD, pstruDpchInfoFreq))
                {
                    ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                    return C_SYS_ERR;                     	
                }				
             
            }

        }
   }       
   return C_SYS_OK;
}

/****************************************************************************
* 功    能: 本地状态"本节点不能收发",空口状态"空闲"
* 修改历史：
*001 20170829  chenjj   create   for  multinet
*****************************************************************************/
s32 RRM_RvseUseRcvNtyIdleDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16Loop = 0;
    u16 u16BlkIndex = 0;
    u16 u16UserPair = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_RES_USER_INFO struUserPara;   
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);

    //201803311740 add by chenjj
    if(pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse == C_RRM_NTY_DST_CPCH_OCCUPY)
    {
         //201804092030 add by zxl
        //return C_SYS_OK;
    }    

    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
    {
        u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
    
        pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

        for(u16UserPair = 0; u16UserPair < pstruDpchInfoFreqRvse->u16NodeNum;)
        {
             if ((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPair].u16SrcId == u16NodeId) 
                || (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPair].u16NtyId == u16NodeId))
            {
                RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, 0, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPair].u8IsDelay);            
                s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPair);
                if (C_SYS_OK != s32Ret)
                {
                    ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                    return C_SYS_ERR;
                }
            }
            else
            {
                u16UserPair++;
            }           
        }
        pstruDpchInfoFreqRvse->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreqRvse); 
        
    }
      
    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum;)
    {
        if ((pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16SrcId == u16NodeId) 
            || (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == u16NodeId))
        {
            RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, 0, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreq->astruResUserInfo[u16Loop].u8IsDelay);            
            s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16Loop);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
                return C_SYS_ERR;
            }
        }
        else
        {
            u16Loop++;
        }
    }
    pstruDpchInfoFreq->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreq);
  
    return C_SYS_OK;
}
/****************************************************************************
* 功    能: 本地状态"邻居收发",空口状态"不能收发"
* 修改历史：
*001 20170829  chenjj   create   for  multinet
*****************************************************************************/
s32 RRM_NbrRcvSndRcvNtyNoRcvSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16Loop = 0, u16BlkIndex = 0, u16UserPairLoop = 0;
    u16 u16Pos = 0;
    SYS_STATUS s32Ret = C_SYS_OK;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    STRU_RRM_RES_USER_INFO struUserPara;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);    
    SP_Memset(&struUserPara, 0, sizeof(struUserPara));

     /* 跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if (((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                        && (TRUE == RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty))) 
                        || ((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId) 
                   && (TRUE != RRM_IfResOccupyInfoIsSame(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty))))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
            
            pstruDpchInfoFreqRvse->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreqRvse);
        }
    }
    
    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum;)
    {
        if ((pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == u16NodeId) 
            || (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16SrcId == u16NodeId))
        {
            RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreq->astruResUserInfo[u16Loop].u8IsDelay);
            s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16Loop);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16Loop, 0);
            }
        }
        else
        {
            u16Loop++;
        }
    }

    pstruDpchInfoFreq->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreq);

    if(pstruDpchInfoFreq->u16NodeNum == 0)
    {
        u16Pos = 0;    
        pstruDpchInfoFreq->enumSlotState = ENUM_SLOT_STATE_NOT_SEND;
    }
    else
    {
        u16Pos = 1;
    }

	/*zxl add for width and na combine*/
	struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别 
	struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识

    RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoNty->u8IsDelay);
    if(pstruDpchInfoNty->u8PchType == 1)
    {
        struUserPara.u8PchType = 1;
        struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
    }
    else
    {
        struUserPara.u8PchType = 0;
    }
    struUserPara.u16DstIdInUse = pstruDpchInfoNty->u16NodeId;
    if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
    {
        struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
    }
    struUserPara.u8SendRvseNodeInfo = pstruDpchInfoNty->u8SendRvseNodeInfo;  
    if(pstruDpchInfoNty->u8SendRvseNodeInfo == 1)
    {
        struUserPara.u16DstIdRvseNet = pstruDpchInfoNty->u16DstIdRvseNet;
        struUserPara.u8DirctRvseNet = pstruDpchInfoNty->u8DirctRvseNet;     
    }    
    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_NOT_RcvSnd, ENUM_HL_CFG_TYPE_ADD, struUserPara, u16Pos);
    if (C_SYS_OK != s32Ret)
    {
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, 0, 0);
        return C_SYS_ERR;
    }

    return C_SYS_OK;
}
/****************************************************************************
* 功    能: 本地时隙状态"邻居收发"，资源通告消息中状态为"删除"
* 修改历史：
*001 2015/12/9    chenjj   create
*002 2015/12/10   chenjj   业务删除过程通过NTY中"空闲"指示，"删除"暂不使用
*003 20170905      chenjj   modify  for  multinet
*****************************************************************************/
s32 RRM_NbrRcvSndRcvNtyDelDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{  
    ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, 0, u16ResBlkIdx, u16NodeId, pstruDpchInfoNty->enumSlotNtyStateFreq1);
    return C_SYS_ERR;
}

/****************************************************************************
* 功    能: 本地时隙状态"邻居收发"，资源通告消息中状态为"邻居发"
* 修改历史：
*001 2015/12/9    chenjj   create
*002 20170905      chenjj   modify  for  multinet
*****************************************************************************/
s32 RRM_NbrRcvSndRcvNtyNbrSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{  
    ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, 0, u16ResBlkIdx, u16NodeId, pstruDpchInfoNty->enumSlotNtyStateFreq1);
    return C_SYS_ERR;
}

/****************************************************************************
* 功    能: 本地时隙状态"邻居收发"，资源通告消息中状态为"自己收"
* 修改历史：
*001 2015/12/9    chenjj    create
*002 20170905      chenjj    modify  for  multinet
*****************************************************************************/
s32 RRM_NbrRcvSndRcvNtySfRcvDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16Pos = 0;
    u16 u16Loop = 0, u16UserPairLoop = 0;
    u16 u16BlkIndex = 0;
    SYS_STATUS s32Ret = C_SYS_OK;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    STRU_RRM_RES_USER_INFO struUserPara;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL; 
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);

     /* 跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if (((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                        && (TRUE == RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty))) 
                    ||((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv) 
                        && (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId)))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
            
            pstruDpchInfoFreqRvse->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreqRvse);
        }
    }
 
    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum;)
    {
        if ((pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == u16NodeId) 
            || (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16SrcId == u16NodeId))
        {
            RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreq->astruResUserInfo[u16Loop].u8IsDelay);
            s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16Loop);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16Loop, 0);
            }
        }
        else
        {
            u16Loop++;
        }
    }
    pstruDpchInfoFreq->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreq);

	/*bgn :20190418 zxl add for width and na combine*/
	struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别 
	struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识
	/*end :20190418 zxl add for width and na combine*/
    RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, pstruDpchInfoNty->u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoNty->u8IsDelay);
    if(pstruDpchInfoNty->u8PchType == 1)
    {
        struUserPara.u8PchType = 1;
        struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
    }
    else
    {
        struUserPara.u8PchType = 0;        
    }
    if((pstruDpchInfoFreq->enumSlotState == ENUM_SLOT_STATE_IDLE) || (pstruDpchInfoFreq->enumSlotState == ENUM_SLOT_STATE_NOT_SEND))
    {
        u16Pos = 0;
    }
    else if(pstruDpchInfoFreq->enumSlotState == ENUM_SLOT_STATE_NBR_RcvSnd)
    {
        u16Pos = pstruDpchInfoFreq->u16NodeNum;
    }
    if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
    {
        struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
    }    
    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_NBR_Rcv, ENUM_HL_CFG_TYPE_ADD, struUserPara, u16Pos);
    if (C_SYS_OK != s32Ret)
    {
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16NodeId, 0);
        return C_SYS_ERR;
    }  
    pstruDpchInfoFreq->enumSlotState = ENUM_SLOT_STATE_NBR_RcvSnd;
    
    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 本地时隙状态"邻居收发"，资源通告消息中状态为"自己发"
* 修改历史：
*001 2015/12/9    chenjj    create
*002 20170905      chenjj    modify  for  multinet - 本子网可能少删除了以后考虑添加
*****************************************************************************/
s32 RRM_NbrRcvSndRcvNtySfSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    ENUM_HL_CFG_TYPE enumHlCfgType = ENUM_HL_CFG_TYPE_INVALID;
    u16 u16Pos = 0;
    u16 u16Loop = 0, u16UserPairLoop = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    u16 u16BlkIndex = 0;
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_RES_USER_INFO struUserPara;
    STRU_RRM_RES_USER_INFO stPreempInfoRecord;    
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    SP_Memset(&stPreempInfoRecord, 0, sizeof(stPreempInfoRecord));

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);

     /* 跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if (((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                        && (TRUE == RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty))) 
                    ||((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv) 
                        && (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId)))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
            
            pstruDpchInfoFreqRvse->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreqRvse);
        }
    }
   
    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum;)
    {
        if ((pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == u16NodeId) 
            || ((pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16SrcId == u16NodeId) 
                   && (TRUE != RRM_IfResOccupyInfoIsSame(&pstruDpchInfoFreq->astruResUserInfo[u16Loop], pstruDpchInfoNty))))
        {
            RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreq->astruResUserInfo[u16Loop].u8IsDelay);
            s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16Loop);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16Loop, 0);
            }
        }
        else
        {
            u16Loop++;
        }
    }

    pstruDpchInfoFreq->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreq);

    if((pstruDpchInfoFreq->enumSlotState == ENUM_SLOT_STATE_IDLE) 
        || (pstruDpchInfoFreq->enumSlotState == ENUM_SLOT_STATE_NOT_SEND))
    {
        u16Pos = 0;
        enumHlCfgType = ENUM_HL_CFG_TYPE_ADD;  
    }
    else
    {
        u16Pos = 0;
        enumHlCfgType = ENUM_HL_CFG_TYPE_RECFG;
        SP_Memcpy(&stPreempInfoRecord, &pstruDpchInfoFreq->astruResUserInfo[0], sizeof(stPreempInfoRecord));        
    }
	/*bgn :20190418 zxl add for width and na combine*/
    struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别 
    struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识
    /*end :20190418 zxl add for width and na combine*/
    RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, pstruDpchInfoNty->u16GroupId, U8_INVALID,pstruDpchInfoNty->u8IsDelay);
    if(pstruDpchInfoNty->u8PchType == 1)
    {
        struUserPara.u8PchType = 1;
        struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
    }
    else
    {
        struUserPara.u8PchType = 0;        
    }
    struUserPara.u16DstIdInUse = pstruDpchInfoNty->u16NodeIdInUse;
    if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
    {
        struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
    }    
    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_SF_Rcv, enumHlCfgType, struUserPara, u16Pos);
    if (C_SYS_OK != s32Ret)
    {
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16NodeId, 0);
        return C_SYS_ERR;
    }  
    pstruDpchInfoFreq->enumSlotState = ENUM_SLOT_STATE_SF_Rcv;
    
    if(enumHlCfgType == ENUM_HL_CFG_TYPE_RECFG)
    {
		/*bgn :20190418 zxl add for width and na combine*/
	    struUserPara.au8Rsv[3] = stPreempInfoRecord.au8Rsv[3]; //宽窄带标识别 
	    struUserPara.u8ShortorLongCp = stPreempInfoRecord.u8ShortorLongCp; //长短cp标示
	    /*end :20190418 zxl add for width and na combine*/
        RRM_SetUserPara(&struUserPara, stPreempInfoRecord.enumServPri, stPreempInfoRecord.u16SrcId, stPreempInfoRecord.u16DstId, stPreempInfoRecord.u16NtyId, U16_INVALID, U16_INVALID, U8_INVALID,stPreempInfoRecord.u8IsDelay);
        struUserPara.u8PchType = stPreempInfoRecord.u8PchType;
        struUserPara.u8PriPttNode = stPreempInfoRecord.u8PriPttNode;
        struUserPara.u16DstIdInUse = stPreempInfoRecord.u16DstIdInUse;
        if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
        {
            struUserPara.u8Tfi = stPreempInfoRecord.u8Tfi;             
        }          
        s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_NBR_Rcv, ENUM_HL_CFG_TYPE_ADD, struUserPara, pstruDpchInfoFreq->u16NodeNum);
        if (C_SYS_OK != s32Ret)
        {
            ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16NodeId, 0);
            return C_SYS_ERR;
        }        
    }
   
    /* 跨网节点重置对应的其它子网上的时隙块状态*/
    if((pstruDpchInfoFreq->enumSlotState == ENUM_SLOT_STATE_SF_Rcv) && (RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE))
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            if(C_SYS_OK != RRM_ResetRvseStateIfUpdateRcvSnd(pstruDpchInfoFreqRvse, C_RRM_CFG_TYPE_ADD, pstruDpchInfoFreq))
            {
	         ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16NodeId, 0);
	         return C_SYS_ERR;                  	
            }				
        }
    }
    
    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 本地时隙状态"邻居收发"，资源通告消息中状态为"空闲"
* 修改历史：
*001 2015/12/9    chenjj   create
*002 20170905      chenjj   modify  for  multinet
*****************************************************************************/
s32 RRM_NbrRcvSndRcvNtyIdleDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    SYS_STATUS s32Ret = C_SYS_OK;
    u16 u16Loop = 0, u16UserPairLoop = 0;
    u16 u16BlkIndex = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    STRU_RRM_RES_USER_INFO struUserPara;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL; 
    STRU_RRM_DPCH_INFO_A *pstruDpchInfoAFreq = &pstruDpchInfoA[u8Freq];
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoAFreq->struDpchInfo;

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);    

     /* 跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop]; 
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if ((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                    ||((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv) 
                        && (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId)))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
            
            pstruDpchInfoFreqRvse->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreqRvse);
        }
    }
 
    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum;)
    {
        if ((pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16SrcId == u16NodeId) 
            || (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == u16NodeId))
        {
            RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreq->astruResUserInfo[u16Loop].u8IsDelay);
            s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16Loop);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16Loop, 0);
            }
        }
        else
        {
            u16Loop++;
        }
    }

    pstruDpchInfoFreq->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreq);
    
    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 本地状态"自己收",空口状态"不能收发"
* 修改历史：
*001 20170829    chenjj   create  for  multinet
*****************************************************************************/
s32 RRM_SfRcvRcvNtyNoRcvSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16Loop = 0, u16UserPairLoop = 0;
    u16 u16BlkIndex = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    u16 u16Pos = U16_INVALID;
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_RES_USER_INFO struUserPara;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);
    SP_Memset(&struUserPara, 0, sizeof(struUserPara));

     /* 跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if (((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                        && (TRUE == RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty))) 
                    ||((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv) 
                        && (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId) 
                        && (TRUE != RRM_IfResOccupyInfoIsSame(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty))))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
        }
    }
    

    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum;)
    {
        if ((pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16SrcId == u16NodeId) 
            || (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == u16NodeId))
        {
            RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreq->astruResUserInfo[u16Loop].u8IsDelay);
            s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16Loop);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16Loop, 0);
            }
        }
        else
        {
            u16Loop++;
        }
    }

    if(pstruDpchInfoFreq->u16NodeNum == 0)
    {
        u16Pos = 0;
    }
    else
    {
        u16Pos = 1;
    }
    /*20190418 zxl add for width and na combine*/
	struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别
	struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识

    RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoNty->u8IsDelay);
    if(pstruDpchInfoNty->u8PchType == 1)
    {
        struUserPara.u8PchType = 1;
        struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
    }
    else
    {
        struUserPara.u8PchType = 0;        
    }
    struUserPara.u16DstIdInUse = pstruDpchInfoNty->u16NodeId;
    if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
    {
        struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
    }
    struUserPara.u8SendRvseNodeInfo = pstruDpchInfoNty->u8SendRvseNodeInfo;         
    if(pstruDpchInfoNty->u8SendRvseNodeInfo == 1)
    {
        struUserPara.u16DstIdRvseNet = pstruDpchInfoNty->u16DstIdRvseNet;
        struUserPara.u8DirctRvseNet = pstruDpchInfoNty->u8DirctRvseNet;  
    }    
    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_NOT_RcvSnd, ENUM_HL_CFG_TYPE_ADD, struUserPara, u16Pos);
    if (C_SYS_OK != s32Ret)
    {
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, 0, 0);
        return C_SYS_ERR;
    }

    pstruDpchInfoFreq->enumSlotState =RRM_GetCurrSlotState(pstruDpchInfoFreq);    

    /* 跨网节点重置对应的其它子网上的时隙块状态*/
    if((RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE) && (pstruDpchInfoFreq->enumSlotState != ENUM_SLOT_STATE_SF_Rcv))
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];   
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;
                
            if(C_SYS_OK != RRM_ResetRvseStateIfUpdateRcvSnd(pstruDpchInfoFreqRvse, C_RRM_CFG_TYPE_DEL, pstruDpchInfoFreq))
            {
	        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, 0, 0);
	        return C_SYS_ERR;                 	
            }			
        }
    }

    return C_SYS_OK;
}    
/****************************************************************************
* 功    能:  本地时隙状态"自己收"，资源通告消息中状态为"删除"，处理过程
* 修改历史：
*001 2015/12/9    chenjj    create
*002 2015/12/10  chenjj    业务删除过程通过NTY中"空闲"指示，"删除"暂不使用
*003 20170905      chenjj    modify  for  multinet
*****************************************************************************/
s32 RRM_SfRcvRcvNtyDelDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{ 
    ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, 0, u16ResBlkIdx, u16NodeId, pstruDpchInfoNty->enumSlotNtyStateFreq1);
    return C_SYS_ERR;
}

/****************************************************************************
* 功    能: 本地时隙状态"自己收"，资源通告消息中状态为"邻居发"
* 修改历史：
*001 2015/12/9    chenjj    create
*002 20170905      chenjj    modify  for  multinet
*****************************************************************************/
s32 RRM_SfRcvRcvNtyNbrSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{   
    ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, 0, u16ResBlkIdx, u16NodeId, pstruDpchInfoNty->enumSlotNtyStateFreq1);
    return C_SYS_ERR;
}

/****************************************************************************
* 功    能:  本地时隙状态"自己收"，资源通告消息中状态为"自己收"，处理过程
* 修改历史：
*001 2015/12/9    chenjj   create
*           注:       本地"自己收"节点对的目的是广播，导致的本节点邻居的"自己收"，
            不再在本地添加节点状态
*002 20170905      chenjj   modify  for  multinet
*****************************************************************************/
s32 RRM_SfRcvRcvNtySfRcvDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16Loop = 0, u16UserPairLoop = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    u16 u16BlkIndex = 0;
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_RES_USER_INFO struUserPara;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);

     /* 跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop]; 
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if (((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                        && (TRUE == RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty))) 
                    ||((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv) 
                        && (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId)))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
        }
    }
    
    
    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum;)
    {
        if ((pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16SrcId == u16NodeId) 
            || (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == u16NodeId))
        {
            RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreq->astruResUserInfo[u16Loop].u8IsDelay);
            s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16Loop);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16Loop, 0);
            }
        }
        else
        {
            u16Loop++;
        }
    }

     /*添加时隙状态" 邻居收" */
	 /*bgn :20190418 zxl add for width and na combine*/
	 struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别 
     struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识
	 /*end :20190418 zxl add for width and na combine*/
    RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, pstruDpchInfoNty->u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoNty->u8IsDelay);    
    if(pstruDpchInfoNty->u8PchType == 1)
    {
        struUserPara.u8PchType = 1;
        struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
    }
    else
    {
        struUserPara.u8PchType = 0;
    }
    if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
    {
        struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
    }    
    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_NBR_Rcv, ENUM_HL_CFG_TYPE_ADD, struUserPara, pstruDpchInfoFreq->u16NodeNum);
    if (C_SYS_OK != s32Ret)
    {
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
        return C_SYS_ERR;
    }

    pstruDpchInfoFreq->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreq);

    /* 跨网节点重置对应的其它子网上的时隙块状态*/
    if((RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE) && (pstruDpchInfoFreq->enumSlotState != ENUM_SLOT_STATE_SF_Rcv))
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
        
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;
  
            if(C_SYS_OK != RRM_ResetRvseStateIfUpdateRcvSnd(pstruDpchInfoFreqRvse, C_RRM_CFG_TYPE_DEL, pstruDpchInfoFreq))
            {
	        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
	        return C_SYS_ERR;             	
            }			
        }
    }

    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 本地时隙状态"自己收"，资源通告消息中状态为"自己发"
* 修改历史：
*001 2015/12/10    chenjj    create
*002 20170905        chenjj    modify  for  multinet - 本地记录的" 邻居收"且源和u16NodeId 相同但是其它
                                                                             信息不一致的, 也应该删除( 暂时未考虑) - 已考虑
*****************************************************************************/
s32 RRM_SfRcvRcvNtySfSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    SYS_BOOL bResetRvseState = FALSE;
    SYS_BOOL bOccupySelf = FALSE;
    u16 u16Loop = 0, u16UserPairLoop = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    u16 u16BlkIndex = 0;
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_RES_USER_INFO struUserPara;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);

     /*跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if (((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                        && (TRUE == RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty))) 
                    ||((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv) 
                        && (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId)))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
        }
    }
   
    if(pstruDpchInfoFreq->astruResUserInfo[0].u16NtyId == u16NodeId)
    {        
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum;)
        {
            if((pstruDpchInfoFreq->astruResUserInfo[u16Loop].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv) 
                && (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16SrcId == u16NodeId) 
                && (TRUE != RRM_IfResOccupyInfoIsSame(&pstruDpchInfoFreq->astruResUserInfo[u16Loop], pstruDpchInfoNty)))
            {
                RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreq->astruResUserInfo[u16Loop].u8IsDelay);
                s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16Loop);
                if (C_SYS_OK != s32Ret)
                {
                    ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16Loop, 0);
                }                
            }
            else
            {
                u16Loop++;
            }
        }
        
        if(pstruDpchInfoFreq->astruResUserInfo[0].u8PchType != pstruDpchInfoNty->u8PchType)
        {
            bResetRvseState = TRUE;
            /*20210311,增加离线log*/
	        SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
	                 "%s, Line:%d. DPCH Service Differ PchType!(SelfRecvRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d pchlocal:%d pchnty:%d\n",
	                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx,pstruDpchInfoFreq->astruResUserInfo[0].u8PchType,pstruDpchInfoNty->u8PchType);
            AOM_DebugInfo("file:%s, Line:%d.DPCH Service Differ PchType!(SelfRecvRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d pchlocal:%d pchnty:%d\n",
	                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, pstruDpchInfoFreq->astruResUserInfo[0].u8PchType,pstruDpchInfoNty->u8PchType);            
            /*20210311,增加离线log*/
        }
        else if(pstruDpchInfoNty->u8PchType == 1)
        {
            if(pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode != pstruDpchInfoNty->u8PriPttNode)
            {
                bResetRvseState = TRUE;
                /*20210311,增加离线log*/
	            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
	                 "%s, Line:%d. DPCH Service Differ u8PriPttNode,PchType=1!(SelfRecvRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d u8PriPttNodelocal:%d u8PriPttNodenty:%d\n",
	                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx,pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode,pstruDpchInfoNty->u8PriPttNode);
                AOM_DebugInfo("file:%s, Line:%d.DPCH Service Differ u8PriPttNode,PchType=1!(SelfRecvRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d u8PriPttNodelocal:%d u8PriPttNodenty:%d\n",
	                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx,pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode,pstruDpchInfoNty->u8PriPttNode);            
                /*20210311,增加离线log*/               
            }
        }
        else if((pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse != pstruDpchInfoNty->u16NodeIdInUse)
            || (pstruDpchInfoFreq->astruResUserInfo[0].enumServPri != pstruDpchInfoNty->enumServPri))
        {
            bResetRvseState = TRUE;
            /*20210311,增加离线log*/
            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
                 "%s, Line:%d. DPCH Service Differ dstidInuse or enumpri!(SelfRecvRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d DstIdInUselocal:%d DstIdInUsenty:%d,enumprilocal:%d,enumprinty:%d\n",
                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx,pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse,pstruDpchInfoNty->u16NodeIdInUse,pstruDpchInfoFreq->astruResUserInfo[0].enumServPri,pstruDpchInfoNty->enumServPri);
            AOM_DebugInfo("file:%s, Line:%d.DPCH Service Differ dstidInuse or enumpri!(SelfRecvRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d DstIdInUselocal:%d DstIdInUsenty:%d,enumprilocal:%d,enumprinty:%d\n",
                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx,pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse,pstruDpchInfoNty->u16NodeIdInUse,pstruDpchInfoFreq->astruResUserInfo[0].enumServPri,pstruDpchInfoNty->enumServPri);            
            /*20210311,增加离线log*/            
        }
        /*20200728,add by cjj*/
        else if((pstruDpchInfoNty->u8WidthType != pstruDpchInfoFreq->astruResUserInfo[0].au8Rsv[3]) \
            || (pstruDpchInfoNty->u8ShortorLongCp != pstruDpchInfoFreq->astruResUserInfo[0].u8ShortorLongCp))
        {
            bResetRvseState = TRUE; 
            /*20210311,增加离线log*/
            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
                 "%s, Line:%d. DPCH Service Differ WidthType or Cp!(SelfRecvRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d WidthTypelocal:%d WidthTypenty:%d,Cplocal:%d,Cpnty:%d\n",
                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx,pstruDpchInfoFreq->astruResUserInfo[0].au8Rsv[3],pstruDpchInfoNty->u8WidthType,pstruDpchInfoFreq->astruResUserInfo[0].u8ShortorLongCp,pstruDpchInfoNty->u8ShortorLongCp);
            AOM_DebugInfo("file:%s, Line:%d.DPCH Service Differ WidthType or Cp!(SelfRecvRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d WidthTypelocal:%d WidthTypenty:%d,Cplocal:%d,Cpnty:%d\n",
                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx,pstruDpchInfoFreq->astruResUserInfo[0].au8Rsv[3],pstruDpchInfoNty->u8WidthType,pstruDpchInfoFreq->astruResUserInfo[0].u8ShortorLongCp,pstruDpchInfoNty->u8ShortorLongCp);            
            /*20210311,增加离线log*/            
        }

        if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
        {
            #ifdef C_RRM_V3_COMBINED_WAVE_PREEMP

            #else
            if(pstruDpchInfoFreq->astruResUserInfo[0].u8Tfi != pstruDpchInfoNty->au8Reserved[0])
            {
                bResetRvseState = TRUE;
            }
            #endif
        }

        pstruDpchInfoFreq->enumSlotState = ENUM_SLOT_STATE_SF_Rcv;

		/*bgn :20190418 zxl add for width and na combine*/
	    struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别 
	    struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识
	    /*end :20190418 zxl add for width and na combine*/
	    
        RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, pstruDpchInfoNty->u16GroupId, U8_INVALID,pstruDpchInfoNty->u8IsDelay);
        if(pstruDpchInfoNty->u8PchType == 1)
        {
            struUserPara.u8PchType = 1;
            struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
        }
        else
        {
            struUserPara.u8PchType = 0;        
        }
        struUserPara.u16DstIdInUse = pstruDpchInfoNty->u16NodeIdInUse;
        if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
        {
            struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
        }        
        s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_SF_Rcv, ENUM_HL_CFG_TYPE_RECFG, struUserPara, 0);
        if (C_SYS_OK != s32Ret)
        {
            ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16NodeId, 0);
            return C_SYS_ERR;
        }

	  if(bResetRvseState == TRUE)
	  {
	        /*+++++++++++++++++++++++2017-10-12 add conflict tip info++++++++++++++++++++++++++ */
	        SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
	                 "%s, Line:%d. DPCH Service Update!(SelfRecvRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d self_id:%d  selfntyid:%d, notify_id:%d\n",
	                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, pstruDpchInfoFreq->astruResUserInfo[0].u16NtyId, u16NodeId);
		  /*bgn 20190326 zxl add for debug write to log*/
           AOM_DebugInfo("file:%s, Line:%d.DPCH Service Update!(SelfRecvRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d self_id:%d  selfntyid:%d, notify_id:%d\n",
	                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, pstruDpchInfoFreq->astruResUserInfo[0].u16NtyId, u16NodeId);
	      /*end 20190326 zxl add for debug write to log*/
	        /*+++++++++++++++++++++++2017-10-12 add conflict tip info++++++++++++++++++++++++++ */	  	
	  }
        
    }
    else /*资源冲突*/
    {
        /*+++++++++++++++++++++++2017-10-12 add conflict tip info++++++++++++++++++++++++++ */
        SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
                 "%s, Line:%d. DPCH Conflict!(SelfRecvRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d self_id:%d  notify_id:%d\n",
                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);
        SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
                 "%s, Line:%d. DPCH Conflict!(SelfRecvRcvSelfSend---) selfsrc:%d, selfdst:%d, selfServpri:%d, selfpttNodepri:%d, selfpchtype:%d, ntyidInUse:%d, ntyServpri:%d, ntypttNodepri:%d, ntypchtype:%d\n",
                 _FILE_, __LINE__, pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId
                 ,pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse
                 ,pstruDpchInfoFreq->astruResUserInfo[0].enumServPri
                 ,pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode
                 , pstruDpchInfoFreq->astruResUserInfo[0].u8PchType
                 ,pstruDpchInfoNty->u16NodeIdInUse
                 ,pstruDpchInfoNty->enumServPri
                 ,pstruDpchInfoNty->u8PriPttNode
                 ,pstruDpchInfoNty->u8PchType);

		 /*bgn 20190326 zxl add for debug write to log*/
	 AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(SelfRecvRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d self_id:%d  notify_id:%d\n",
                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);
	 AOM_DebugInfo("file:%s, Line:%d.  DPCH Conflict!(SelfRecvRcvSelfSend2-1) selfsrc:%d, selfdst:%d, selfServpri:%d, selfpttNodepri:%d, selfpchtype:%d\n",
                 _FILE_, __LINE__, pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId
                 ,pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse
                 ,pstruDpchInfoFreq->astruResUserInfo[0].enumServPri
                 ,pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode
                 , pstruDpchInfoFreq->astruResUserInfo[0].u8PchType);
	 AOM_DebugInfo("file:%s, Line:%d. DPCH Conflict!(SelfRecvRcvSelfSend2-2) ntyidInUse:%d, ntyServpri:%d, ntypttNodepri:%d, ntypchtype:%d\n",
                 _FILE_, __LINE__,pstruDpchInfoNty->u16NodeIdInUse,pstruDpchInfoNty->enumServPri
                 ,pstruDpchInfoNty->u8PriPttNode
                 ,pstruDpchInfoNty->u8PchType);
	  /*end 20190326 zxl add for debug write to log*/
   
        ALARM(ALARM_ID_WNC_RRM_DPCH_CONFLICT_IND, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);
        /*+++++++++++++++++++++++2017-10-12 add conflict tip info++++++++++++++++++++++++++ */          
        for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum;)
        {
            if ((pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == u16NodeId) 
                || ((pstruDpchInfoFreq->astruResUserInfo[u16Loop].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv) 
                && (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16SrcId == u16NodeId) 
                && (TRUE != RRM_IfResOccupyInfoIsSame(&pstruDpchInfoFreq->astruResUserInfo[u16Loop], pstruDpchInfoNty))))
            {
                RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreq->astruResUserInfo[u16Loop].u8IsDelay);
                s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16Loop);
                if (C_SYS_OK != s32Ret)
                {
                    ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16Loop, 0);
                }
            }
            else
            {
                u16Loop++;
            }
        } 

        if((C_ENUM_DOUBLE_LINK_STATUS == RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag)))
        {
            if((pstruDpchInfoNty->u8PchType == pstruDpchInfoFreq->astruResUserInfo[0].u8PchType) && (pstruDpchInfoNty->u8PchType == 1))
            {
                 if((pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode < pstruDpchInfoNty->u8PriPttNode) 
                    || ((pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode == pstruDpchInfoNty->u8PriPttNode) 
                            && (pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId < u16NodeId)))
                {
                    bOccupySelf = TRUE;
                    bResetRvseState = FALSE;                
                }
                else
                {
                    bOccupySelf = FALSE;
                    bResetRvseState = TRUE;
                }           
            }
            else
            {
                if((pstruDpchInfoFreq->astruResUserInfo[0].enumServPri < pstruDpchInfoNty->enumServPri) 
                    || ((pstruDpchInfoFreq->astruResUserInfo[0].enumServPri == pstruDpchInfoNty->enumServPri) 
                            && (pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId < u16NodeId)))
                {
                    bOccupySelf = TRUE;
                    bResetRvseState = FALSE;
                }
                else
                {
                    bOccupySelf = FALSE;
                    bResetRvseState = TRUE;
                }
            }            
        }
        else
        {
            bResetRvseState = TRUE;/*20200728,add by cjj*/
            
            bOccupySelf = FALSE;
            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(SelfRecvRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d\n",
                     _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag));   
	        AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(SelfRecvRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d\n",
                     _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag));
        }


        if(bOccupySelf != TRUE)
        {
            pstruDpchInfoFreq->enumSlotState = ENUM_SLOT_STATE_SF_Rcv;

			/*20190418 zxl add for width and na combine*/
	        struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别
	        struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识
            RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, pstruDpchInfoNty->u16GroupId, U8_INVALID,pstruDpchInfoNty->u8IsDelay);
            if(pstruDpchInfoNty->u8PchType == 1)
            {
                struUserPara.u8PchType = 1;
                struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
            }
            else
            {
                struUserPara.u8PchType = 0;        
            }
            struUserPara.u16DstIdInUse = pstruDpchInfoNty->u16NodeIdInUse;
            if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
            {
                struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
            }            
            s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_SF_Rcv, ENUM_HL_CFG_TYPE_RECFG, struUserPara, 0);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16NodeId, 0);
                return C_SYS_ERR;
            }             
        }
        
    }

    /*跨网节点重置对应的其它子网上的时隙块状态*/
    if((bResetRvseState == TRUE) && (RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE))
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop]; 
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            if(C_SYS_OK != RRM_ResetRvseStateIfUpdateRcvSnd(pstruDpchInfoFreqRvse, C_RRM_CFG_TYPE_UPDATE, pstruDpchInfoFreq))
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16NodeId, 0);
                return C_SYS_ERR;           	
            }			
        }
    }
    
    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 本地时隙状态"自己收"，资源通告消息中状态为"空闲"
* 修改历史：
*001 2015/12/8    chenjj    create
*002 20170905      chenjj    modify  for  multinet
*****************************************************************************/
s32 RRM_SfRcvRcvNtyIdleDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16Loop = 0, u16UserPairLoop = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    u16 u16BlkIndex = 0;
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_RES_USER_INFO struUserPara;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;
    
    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);

     /* 跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if ((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                    ||((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv) 
                        && (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId)))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
        }
    }
      
    for (u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16NodeNum;)
    {
        if ((pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16SrcId == u16NodeId) 
            || (pstruDpchInfoFreq->astruResUserInfo[u16Loop].u16NtyId == u16NodeId))
        {
            RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreq->astruResUserInfo[u16Loop].u8IsDelay);
            s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16Loop);
            if (C_SYS_OK != s32Ret)
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16Loop, 0);
            }
        }
        else
        {
            u16Loop++;
        }
    }

    pstruDpchInfoFreq->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreq);

    /* 跨网节点重置对应的其它子网上的时隙块状态*/
    if((RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE) && (pstruDpchInfoFreq->enumSlotState != ENUM_SLOT_STATE_SF_Rcv))
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            if(C_SYS_OK != RRM_ResetRvseStateIfUpdateRcvSnd(pstruDpchInfoFreqRvse, C_RRM_CFG_TYPE_DEL, pstruDpchInfoFreq))
            {
                ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16Loop, 0);
                return C_SYS_ERR;           	
            }			
        }
    }

    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 本地状态"自己发",空口状态"不能收发"
* 修改历史：
*001   20170829   chenjj   create  for  multinet
*002 20200817  Cjj modify 按融合波形协议文档,同优先级改成优先保证上级子网的资源占用
*****************************************************************************/
s32 RRM_SfSndRcvNtyNoRcvSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16Loop = 0, u16UserPairLoop = 0, u16FindIndex = 0, u16BlkRspIndex = 0;
    u16 u16BlkIndex = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    SYS_BOOL bOccupySelf = FALSE;
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_RES_USER_INFO struUserPara;
    ENUM_HL_SERVICE_PRI enumPriLocal = ENUM_HL_SERVICE_PRI_INVALID;
    u8 u8PriPttNodeLocal = 0;       
    STRU_RRM_RES_USER_INFO stPreempInfoRecord;  
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);
    SP_Memset(&struUserPara, 0, sizeof(struUserPara));
    
    if(pstruDpchInfoFreq->u16NodeNum != 1)
    {
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, pstruDpchInfoFreq->u16NodeNum, 0);
        return C_SYS_ERR;           
    }  
    
    /*备份本地"自己发" 的用户对*/
    SP_Memcpy(&stPreempInfoRecord, &pstruDpchInfoFreq->astruResUserInfo[0], sizeof(stPreempInfoRecord));

    /*20200821,mod bug*/
    if((1 ==g_bPreempSamePriDpch) && (1 == pstruDpchInfoFreq->astruResUserInfo[0].au8Rsv[1]))
    {
        enumPriLocal =  ENUM_HL_SERVICE_PRI_3;
        u8PriPttNodeLocal = pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode;
        SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
                 "%s, Line:%d. RRM_SfSndRcvNtyNoRcvSndDpch() Self Is prompting PRI->ENUM_HL_SERVICE_PRI_3, u8SubNetFlag:%d BlkIdx:%d self_id:%d  notify_id:%d\n",
                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);        
    }
    else
    {
        enumPriLocal =  pstruDpchInfoFreq->astruResUserInfo[0].enumServPri;
        u8PriPttNodeLocal = pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode;        
    }    

     /*跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if ((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                    && (TRUE == RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty)))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
        }
    }    

    /*+++++++++++++++++++++++2017-10-12 add conflict tip info++++++++++++++++++++++++++ */
    SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
             "%s, Line:%d. DPCH Conflict!(SelfSendRcvNoRcvSnd) u8SubNetFlag:%d BlkIdx:%d self_id:%d  notify_id:%d\n",
             _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);
    SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
             "%s, Line:%d. DPCH Conflict!(SelfSendRcvNoRcvSnd---) selfsrc:%d, selfdst:%d, selfServpri:%d, selfpttNodepri:%d, selfpchtype:%d, ntyid:%d, ntyServpri:%d, ntypttnodepri:%d, ntypchtype:%d\n",
             _FILE_, __LINE__, pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId
             ,pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse
             ,pstruDpchInfoFreq->astruResUserInfo[0].enumServPri
             ,pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode
             , pstruDpchInfoFreq->astruResUserInfo[0].u8PchType
             ,pstruDpchInfoNty->u16NodeId
             ,pstruDpchInfoNty->enumServPri
             ,pstruDpchInfoNty->u8PriPttNode
             ,pstruDpchInfoNty->u8PchType);

	  AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(SelfSendRcvNoRcvSnd) u8SubNetFlag:%d BlkIdx:%d self_id:%d  notify_id:%d\n",
              _FILE_, __LINE__,u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);
	  AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(SelfSendRcvNoRcvSnd2-1) selfsrc:%d, selfdst:%d, selfServpri:%d, selfpttNodepri:%d, selfpchtype:%d, ntyid:%d, ntyServpri:%d, ntypttnodepri:%d, ntypchtype:%d\n",
               _FILE_, __LINE__,pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId
             ,pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse
             ,pstruDpchInfoFreq->astruResUserInfo[0].enumServPri
             ,pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode
             , pstruDpchInfoFreq->astruResUserInfo[0].u8PchType);

	  AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(SelfSendRcvNoRcvSnd2-2) ntyid:%d, ntyServpri:%d, ntypttnodepri:%d, ntypchtype:%d\n",
              _FILE_, __LINE__,pstruDpchInfoNty->u16NodeId
             ,pstruDpchInfoNty->enumServPri
             ,pstruDpchInfoNty->u8PriPttNode
             ,pstruDpchInfoNty->u8PchType);
		 
        u16FindIndex = RRM_GetDelayCfgMacIndex(u8SubNetFlag, pstruDpchInfoFreq->enumPchType, u16ResBlkIdx);     
        if(TRUE != g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].bValid)
        {
            u16BlkRspIndex = g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].u16BlkRspIndex;
            if(u16BlkRspIndex >= (u16)g_struRrmDpchInfoList[u8SubNetFlag].u32ResNum)
            {
                u16BlkRspIndex = 0;
            }
            
            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
                     "%s, Line:%d. Check DPCH Conflict!(SelfSendRcvNoRcvSnd) u8SubNetFlag:%d, u16ResBlkIdx:%d bWaitRsp:%d  u8Delay:%d u16BlkRspIndex:%d u16MaxWaitSlot:%d\n"
                     , _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].bWaitRsp
                     , g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].u8Delay
                     , g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].u16BlkRspIndex
                     ,g_astruRrmDelayCfgDpchRspInfo[u16BlkRspIndex][u8SubNetFlag].u16MaxWaitSlot);     

	        AOM_DebugInfo("file:%s, Line:%d.Check DPCH Conflict!(SelfSendRcvNoRcvSnd) u8SubNetFlag:%d, u16ResBlkIdx:%d bWaitRsp:%d  u8Delay:%d u16BlkRspIndex:%d u16MaxWaitSlot:%d\n"
                      ,_FILE_, __LINE__,u8SubNetFlag, u16ResBlkIdx, g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].bWaitRsp
                     , g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].u8Delay
                     , g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].u16BlkRspIndex
                     ,g_astruRrmDelayCfgDpchRspInfo[u16BlkRspIndex][u8SubNetFlag].u16MaxWaitSlot);
	  
        }   
        
    ALARM(ALARM_ID_WNC_RRM_DPCH_CONFLICT_IND, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);
    /*+++++++++++++++++++++++2017-10-12 add conflict tip info++++++++++++++++++++++++++ */   
    if((C_ENUM_DOUBLE_LINK_STATUS == RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag))) 
    {
         /*其它频点用作公传-无条件退避*/
        if(pstruDpchInfoNty->u16NodeId == C_RRM_NTY_DST_CPCH_OCCUPY)
        {
            bOccupySelf = FALSE;
        }
        /*其它频点在进行业务收发*/
        else if(pstruDpchInfoNty->u16NodeId == C_RRM_NTY_DST_DPCH_OCCUPY)
        {
            /*20200821,mod bug*/
            //if(pstruDpchInfoFreq->astruResUserInfo[0].enumServPri < pstruDpchInfoNty->enumServPri)
            if(enumPriLocal < pstruDpchInfoNty->enumServPri)
            {
                bOccupySelf = TRUE;
            }
            /*20200817,按融合波形文档,优先级相同时改成优先保障上级子网的资源使用*/
            else if(enumPriLocal == pstruDpchInfoNty->enumServPri)
            {
                #if 0
                if(C_RRM_NODE_TYPE_NET1 == u8SubNetFlag)
                {
                    bOccupySelf = TRUE;
                }
                else
                {
                    bOccupySelf = FALSE;
                }
                #endif
            }
            else
            {
                bOccupySelf = FALSE;
            }
        }
        /*其它频点在进行PTT 业务收发*/
        else if(pstruDpchInfoNty->u16NodeId == C_RRM_NTY_DST_PTTDPCH_OCCUPY)
        {
            if(pstruDpchInfoFreq->astruResUserInfo[0].u8PchType == 1)
            {
                if(pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode < pstruDpchInfoNty->u8PriPttNode)
                {
                    bOccupySelf = TRUE;
                }
                /*20200817,按融合波形文档,优先级相同时改成优先保障上级子网的资源使用*/
                else if(pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode == pstruDpchInfoNty->u8PriPttNode)
                {
                    #if 0
                    if(C_RRM_NODE_TYPE_NET1 == u8SubNetFlag)
                    {
                        bOccupySelf = TRUE;
                    }
                    else
                    {
                        bOccupySelf = FALSE;
                    } 
                    #endif
                }
                else
                {
                    bOccupySelf = FALSE;
                }
            }
            else
            {
                //if(pstruDpchInfoFreq->astruResUserInfo[0].enumServPri < pstruDpchInfoNty->enumServPri)
                if(enumPriLocal < pstruDpchInfoNty->enumServPri)
                {
                    bOccupySelf = TRUE;
                }
                /*20200817,按融合波形文档,优先级相同时改成优先保障上级子网的资源使用*/
                else if(enumPriLocal == pstruDpchInfoNty->enumServPri)
                {
                    #if 0
                    if(C_RRM_NODE_TYPE_NET1 == u8SubNetFlag)
                    {
                        bOccupySelf = TRUE;
                    }
                    else
                    {
                        bOccupySelf = FALSE;
                    }    
                    #endif
                }
                else
                {
                    bOccupySelf = FALSE;
                }
            }   
        }
        else
        {
            ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16NodeId, pstruDpchInfoNty->u16NodeId);
            return C_SYS_ERR;        
        }       
    }
    else
    {
        bOccupySelf = TRUE;
        SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(SelfSendRcvNoRcvSnd) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, NtyId:%d, bOccupy=TRUE\n",
                 _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoNty->u16NodeId);   
	    AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(SelfSendRcvNoRcvSnd) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, NtyId:%d, bOccupy=TRUE\n",
                 _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoNty->u16NodeId);
    }

    /*本地时隙块被抢占*/
    if(bOccupySelf != TRUE)
    { 
		/*20190418 zxl add for width and na combine*/
	    struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别 
	    struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识

        RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoNty->u8IsDelay);
        if(pstruDpchInfoNty->u8PchType == 1)
        {
            struUserPara.u8PchType = 1;
            struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
        }
        else
        {
            struUserPara.u8PchType = 0;            
        }
        struUserPara.u16DstIdInUse = pstruDpchInfoNty->u16NodeId;
        if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
        {
            struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
        }
        struUserPara.u8SendRvseNodeInfo = pstruDpchInfoNty->u8SendRvseNodeInfo;         
        if(pstruDpchInfoNty->u8SendRvseNodeInfo == 1)
        {
            struUserPara.u16DstIdRvseNet = pstruDpchInfoNty->u16DstIdRvseNet;
            struUserPara.u8DirctRvseNet = pstruDpchInfoNty->u8DirctRvseNet;      
        }        
        s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_NOT_RcvSnd, ENUM_HL_CFG_TYPE_RECFG, struUserPara, 0);
        if (C_SYS_OK != s32Ret)
        {
            ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, 0, 0);
            return C_SYS_ERR;
        }      
        
        pstruDpchInfoFreq->enumSlotState = ENUM_SLOT_STATE_NOT_SEND;   

        /*跨网节点置对应的其它子网上的时隙块状态*/
        if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
        {
            for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
            {
                u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
                
                pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;
 
                if(C_SYS_OK != RRM_ResetRvseStateIfUpdateRcvSnd(pstruDpchInfoFreqRvse, C_RRM_CFG_TYPE_DEL, pstruDpchInfoFreq))
                {
	            ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, 0, 0);
	            return C_SYS_ERR;         	
                }				
            }
        }
        
        /*记录被抢占资源块*/
        if (stPreempInfoRecord.bLink == TRUE)
        {
            SP_Memcpy(&g_stPreempSelfBlkRecord[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecord[u8SubNetFlag].u16BlkNum].struResUserInfo, &stPreempInfoRecord,
                      sizeof(stPreempInfoRecord));
            g_stPreempSelfBlkRecord[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecord[u8SubNetFlag].u16BlkNum].bAlloc = TRUE;
            g_stPreempSelfBlkRecord[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecord[u8SubNetFlag].u16BlkNum].u16ResBlkIdx = u16ResBlkIdx;
            g_stPreempSelfBlkRecord[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecord[u8SubNetFlag].u16BlkNum].u16TsNum = pstruDpchInfoFreq->u16TsNum;
            g_stPreempSelfBlkRecord[u8SubNetFlag].u16BlkNum++;
        }
        
        if(stPreempInfoRecord.u8PchType == 1)
        {
            SP_Memcpy(&g_stPreempSelfBlkRecordPtt[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecordPtt[u8SubNetFlag].u16BlkNum].struResUserInfo, &stPreempInfoRecord,
                      sizeof(stPreempInfoRecord));
            g_stPreempSelfBlkRecordPtt[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecordPtt[u8SubNetFlag].u16BlkNum].bAlloc = TRUE;
            g_stPreempSelfBlkRecordPtt[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecordPtt[u8SubNetFlag].u16BlkNum].u16ResBlkIdx = u16ResBlkIdx;
            g_stPreempSelfBlkRecordPtt[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecordPtt[u8SubNetFlag].u16BlkNum].u16TsNum = pstruDpchInfoFreq->u16TsNum;
            g_stPreempSelfBlkRecordPtt[u8SubNetFlag].u16BlkNum++;            
        } 
        
    }

    return C_SYS_OK;
}    
/****************************************************************************
* 功    能: 本地时隙状态"自己发"，资源通告消息中状态为"删除"，处理过程
* 修改历史：
*001 2015/12/8    chenjj    create
*002 2015/12/10  chenjj     业务删除过程通过NTY中"空闲"指示，"删除"暂不使用
*003 20170905      chenjj     modify  for  multinet
*****************************************************************************/
s32 RRM_SfSndRcvNtyDelDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{ 
    ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, 0, u16ResBlkIdx, u16NodeId, pstruDpchInfoNty->enumSlotNtyStateFreq1);
    return C_SYS_ERR;
}

/****************************************************************************
* 功    能: 本地时隙状态"自己发"，资源通告消息中状态为"邻居发"
* 修改历史：
*001 2015/12/8    chenjj   create
*          注意:     空口"邻居发"，携带最高优先级的"源"
           (主要用于和本地的"自己发"比较优先级,在本地存储时，仍按"源未知""目的未知")
*002 2015-12-26    chenjj   修改为: 空口自己发不携带源/目的ID，本地记录为邻居收
                                          且源目的未知(只用来申请时使用)，本函数更新
                                          原则为: 空口NTYID不允许收
                                          会出现 自己发 邻居发  邻居收(源/目的未知)共存
*003 201606024     chenjj   note:   现在处理自己发时 不再携带优先级
*004 20170905       chenjj   modify  for  multinet
*****************************************************************************/
s32 RRM_SfSndRcvNtyNbrSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{  
    ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, 0, u16ResBlkIdx, u16NodeId, pstruDpchInfoNty->enumSlotNtyStateFreq1);
    return C_SYS_ERR;
}

/****************************************************************************
* 功    能: 本地时隙状态"自己发"，资源通告消息中状态为"自己收"
* 修改历史：
*001 2015/12/8    chenjj    create
*002 20170905      chenjj    modify  for  multinet
*****************************************************************************/
s32 RRM_SfSndRcvNtySfRcvDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16Loop = 0, u16UserPairLoop = 0, u16FindIndex = 0, u16BlkRspIndex = 0;
    u16 u16BlkIndex = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    SYS_BOOL bOccupySelf = FALSE;
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_RES_USER_INFO stPreempInfoRecord;
    STRU_RRM_RES_USER_INFO struUserPara;
    ENUM_HL_SERVICE_PRI enumPriLocal = ENUM_HL_SERVICE_PRI_INVALID;
    u8 u8PriPttNodeLocal = 0;     
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);
    
    if(pstruDpchInfoFreq->u16NodeNum != 1)
    {
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, pstruDpchInfoFreq->u16NodeNum, 0);
        return C_SYS_ERR;           
    }
    /*备份本地"自己发" 的用户对*/
    SP_Memcpy(&stPreempInfoRecord, &pstruDpchInfoFreq->astruResUserInfo[0], sizeof(stPreempInfoRecord));
    /*20200821,mod bug*/
    if((1 ==g_bPreempSamePriDpch) && (1 == pstruDpchInfoFreq->astruResUserInfo[0].au8Rsv[1]))
    {
        enumPriLocal =  ENUM_HL_SERVICE_PRI_3;
        u8PriPttNodeLocal = pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode;
        SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
                 "%s, Line:%d. RRM_SfSndRcvNtySfRcvDpch() Self Is prompting PRI->ENUM_HL_SERVICE_PRI_3, u8SubNetFlag:%d BlkIdx:%d self_id:%d  notify_id:%d\n",
                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);        
    }
    else
    {
        enumPriLocal =  pstruDpchInfoFreq->astruResUserInfo[0].enumServPri;
        u8PriPttNodeLocal = pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode;        
    }
    

    /*跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if (((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                        && (TRUE == RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty))) 
                    ||((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv) 
                        && (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId)))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
        }
    }   

    if(pstruDpchInfoNty->u16NodeId == g_u16RrmNodeId)
    {
        return C_SYS_OK;
    }

    /*+++++++++++++++++++++++2017-10-12 add conflict tip info++++++++++++++++++++++++++ */
    SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
             "%s, Line:%d. DPCH Conflict!(SelfSendRcvSelfRecv) u8SubNetFlag:%d BlkIdx:%d self_id:%d  notify_id:%d\n",
             _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);
    SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
             "%s, Line:%d. DPCH Conflict!(SelfSendRcvSelfRecv---) selfsrc:%d, selfdst:%d, selfServpri:%d, selfpttNodepri:%d, selfpchtype:%d, ntyid:%d, ntyServpri:%d, ntypttNodepri:%d, ntypchtype:%d\n",
             _FILE_, __LINE__, pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId
             ,pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse
             ,pstruDpchInfoFreq->astruResUserInfo[0].enumServPri
             ,pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode
             , pstruDpchInfoFreq->astruResUserInfo[0].u8PchType
             ,pstruDpchInfoNty->u16NodeId
             ,pstruDpchInfoNty->enumServPri
             ,pstruDpchInfoNty->u8PriPttNode
             ,pstruDpchInfoNty->u8PchType);
	
     /*bgn 20190326 zxl add for debug write to log*/
	 AOM_DebugInfo("file:%s, Line:%d. DPCH Conflict!(SelfSendRcvSelfRecv) u8SubNetFlag:%d BlkIdx:%d self_id:%d  notify_id:%d\n",\
	              _FILE_, __LINE__,u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);
	 AOM_DebugInfo("file:%s, Line:%d.  DPCH Conflict!(SelfSendRcvSelfRecv2-1) selfsrc:%d, selfdst:%d, selfServpri:%d, selfpttNodepri:%d, selfpchtype:%d\n",
              _FILE_, __LINE__,pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId
             ,pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse
             ,pstruDpchInfoFreq->astruResUserInfo[0].enumServPri
             ,pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode
             , pstruDpchInfoFreq->astruResUserInfo[0].u8PchType);
	 AOM_DebugInfo("file:%s, Line:%d.  DPCH Conflict!(SelfSendRcvSelfRecv2-2) ntyid:%d, ntyServpri:%d, ntypttNodepri:%d, ntypchtype:%d\n",
              _FILE_, __LINE__,pstruDpchInfoNty->u16NodeId,pstruDpchInfoNty->enumServPri
             ,pstruDpchInfoNty->u8PriPttNode
             ,pstruDpchInfoNty->u8PchType);
	  /*end 20190326 zxl add for debug write to log*/
	 
        u16FindIndex = RRM_GetDelayCfgMacIndex(u8SubNetFlag, pstruDpchInfoFreq->enumPchType, u16ResBlkIdx);     
        if(TRUE != g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].bValid)
        {
            u16BlkRspIndex = g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].u16BlkRspIndex;
            if(u16BlkRspIndex >= (u16)g_struRrmDpchInfoList[u8SubNetFlag].u32ResNum)
            {
                u16BlkRspIndex = 0;
            }
            
            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
                     "%s, Line:%d. Check DPCH Conflict!(SelfSendRcvSelfRecv) u8SubNetFlag:%d, u16ResBlkIdx:%d bWaitRsp:%d  u8Delay:%d u16BlkRspIndex:%d u16MaxWaitSlot:%d\n"
                     , _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].bWaitRsp
                     , g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].u8Delay
                     , g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].u16BlkRspIndex
                     ,g_astruRrmDelayCfgDpchRspInfo[u16BlkRspIndex][u8SubNetFlag].u16MaxWaitSlot);               
           /*bgn 20190326 zxl add for debug write to log*/
			AOM_DebugInfo("file:%s, Line:%d.Check DPCH Conflict!(SelfSendRcvSelfRecv) u8SubNetFlag:%d, u16ResBlkIdx:%d bWaitRsp:%d  u8Delay:%d u16BlkRspIndex:%d u16MaxWaitSlot:%d\n",\
                      _FILE_, __LINE__,u8SubNetFlag, u16ResBlkIdx, g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].bWaitRsp
                     , g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].u8Delay
                     , g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].u16BlkRspIndex
                     ,g_astruRrmDelayCfgDpchRspInfo[u16BlkRspIndex][u8SubNetFlag].u16MaxWaitSlot);
           /*end 20190326 zxl add for debug write to log*/
		}   
        
    ALARM(ALARM_ID_WNC_RRM_DPCH_CONFLICT_IND, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);
    /*+++++++++++++++++++++++2017-10-12 add conflict tip info++++++++++++++++++++++++++ */     

    if((C_ENUM_DOUBLE_LINK_STATUS == RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag))) 
    {
         /* 判定本地和空口优先级高低*/
        if((pstruDpchInfoNty->u8PchType == pstruDpchInfoFreq->astruResUserInfo[0].u8PchType) && (pstruDpchInfoNty->u8PchType == 1))
        {
            if((pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode < pstruDpchInfoNty->u8PriPttNode) ||
                ((pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode == pstruDpchInfoNty->u8PriPttNode) && (g_u16RrmNodeId < pstruDpchInfoNty->u16NodeId)))
            {
                bOccupySelf = TRUE;
            }
        }
        else
        {
            /*20200821,mod bug*/
            //if((pstruDpchInfoFreq->astruResUserInfo[0].enumServPri < pstruDpchInfoNty->enumServPri) ||
                //((pstruDpchInfoFreq->astruResUserInfo[0].enumServPri == pstruDpchInfoNty->enumServPri) && (g_u16RrmNodeId < pstruDpchInfoNty->u16NodeId)))
            if((enumPriLocal < pstruDpchInfoNty->enumServPri) || ((enumPriLocal == pstruDpchInfoNty->enumServPri) && (g_u16RrmNodeId < pstruDpchInfoNty->u16NodeId)))
            {
                bOccupySelf = TRUE;
            }
        }        
    }
    else
    {
        bOccupySelf = FALSE;
        SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(SelfSendRcvSelfRecv) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d\n",
                 _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag));  
         /*bgn 20190326 zxl add for debug write to log*/
		 AOM_DebugInfo("file:%s, Line:%d.DPCH Conflict!(SelfSendRcvSelfRecv) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d\n",
                  _FILE_, __LINE__,RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag));
		 /*end 20190326 zxl add for debug write to log*/
		 
    }


    /*本地被抢占*/
    if(bOccupySelf != TRUE)
    {
		 /*bgn :20190418 zxl add for width and na combine*/
	    struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别 
	    struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识
	    /*end :20190418 zxl add for width and na combine*/
        RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, pstruDpchInfoNty->u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoNty->u8IsDelay);
        if(pstruDpchInfoNty->u8PchType == 1)
        {
            struUserPara.u8PchType = 1;
            struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
        }
        else
        {
            struUserPara.u8PchType = 0;
        }
        if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
        {
            struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
        }        
        s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_NBR_Rcv, ENUM_HL_CFG_TYPE_RECFG, struUserPara, 0);
        if (C_SYS_OK != s32Ret)
        {
            ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
            return C_SYS_ERR;
        }  
        
        pstruDpchInfoFreq->enumSlotState = ENUM_SLOT_STATE_NBR_RcvSnd;     

        /*跨网节点置对应的其它子网上的时隙块状态*/
        if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
        {
            for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
            {
                u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
                
                pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

                if(C_SYS_OK != RRM_ResetRvseStateIfUpdateRcvSnd(pstruDpchInfoFreqRvse, C_RRM_CFG_TYPE_DEL, pstruDpchInfoFreq))
                {
	            ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
	            return C_SYS_ERR;       	
                }				
            }
        }

       /*记录被抢占资源块*/
        if (stPreempInfoRecord.bLink == TRUE)
        {
            SP_Memcpy(&g_stPreempSelfBlkRecord[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecord[u8SubNetFlag].u16BlkNum].struResUserInfo, &stPreempInfoRecord,
                      sizeof(stPreempInfoRecord));
            g_stPreempSelfBlkRecord[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecord[u8SubNetFlag].u16BlkNum].bAlloc = TRUE;
            g_stPreempSelfBlkRecord[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecord[u8SubNetFlag].u16BlkNum].u16ResBlkIdx = u16ResBlkIdx;
            g_stPreempSelfBlkRecord[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecord[u8SubNetFlag].u16BlkNum].u16TsNum = pstruDpchInfoFreq->u16TsNum;
            g_stPreempSelfBlkRecord[u8SubNetFlag].u16BlkNum++;
        }

        if(stPreempInfoRecord.u8PchType == 1)
        {
            SP_Memcpy(&g_stPreempSelfBlkRecordPtt[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecordPtt[u8SubNetFlag].u16BlkNum].struResUserInfo, &stPreempInfoRecord,
                      sizeof(stPreempInfoRecord));
            g_stPreempSelfBlkRecordPtt[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecordPtt[u8SubNetFlag].u16BlkNum].bAlloc = TRUE;
            g_stPreempSelfBlkRecordPtt[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecordPtt[u8SubNetFlag].u16BlkNum].u16ResBlkIdx = u16ResBlkIdx;
            g_stPreempSelfBlkRecordPtt[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecordPtt[u8SubNetFlag].u16BlkNum].u16TsNum = pstruDpchInfoFreq->u16TsNum;
            g_stPreempSelfBlkRecordPtt[u8SubNetFlag].u16BlkNum++;            
        }
         
    }
    
    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 本地时隙状态"自己发"，资源通告消息中状态为"自己发"
* 修改历史：
*001 2015/12/8    chenjj   create
*002 20170905      chenjj   modify  for  multinet
*****************************************************************************/
s32 RRM_SfSndRcvNtySfSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16Loop = 0, u16UserPairLoop = 0, u16FindIndex = 0, u16BlkRspIndex = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    u16 u16BlkIndex = 0;
    SYS_BOOL bOccupySelf = FALSE;
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_RES_USER_INFO stPreempInfoRecord;
    STRU_RRM_RES_USER_INFO struUserPara;
    ENUM_HL_SERVICE_PRI enumPriLocal = ENUM_HL_SERVICE_PRI_INVALID;
    u8 u8PriPttNodeLocal = 0;    
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;
    
    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;    
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);
    
    if(pstruDpchInfoFreq->u16NodeNum != 1)
    {
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, pstruDpchInfoFreq->u16NodeNum, 0);
        return C_SYS_ERR;           
    }
    /*备份本地"自己发" 的用户对*/
    SP_Memcpy(&stPreempInfoRecord, &pstruDpchInfoFreq->astruResUserInfo[0], sizeof(stPreempInfoRecord));

    /*20200821,mod bug*/
    if((1 ==g_bPreempSamePriDpch) && (1 == pstruDpchInfoFreq->astruResUserInfo[0].au8Rsv[1]))
    {
        enumPriLocal =  ENUM_HL_SERVICE_PRI_3;
        u8PriPttNodeLocal = pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode;
        SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
                 "%s, Line:%d. SelfSendRcvSelfSend() Self Is prompting PRI->ENUM_HL_SERVICE_PRI_3, u8SubNetFlag:%d BlkIdx:%d self_id:%d  notify_id:%d\n",
                 _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);        
    }
    else
    {
        enumPriLocal =  pstruDpchInfoFreq->astruResUserInfo[0].enumServPri;
        u8PriPttNodeLocal = pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode;        
    }

    /* 跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if (((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                        && (TRUE == RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty))) 
                    ||((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv) 
                        && (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId)))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
        }
    }

    /*+++++++++++++++++++++++2017-10-12 add conflict tip info++++++++++++++++++++++++++ */
    SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
             "%s, Line:%d. DPCH Conflict!(SelfSendRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d self_id:%d  notify_id:%d\n",
             _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);
    SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
             "%s, Line:%d. DPCH Conflict!(SelfSendRcvSelfSend---) selfsrc:%d, selfdst:%d, selfServpri:%d, selfpttnodepri:%d, selfpchtype:%d, ntyid:%d, ntyServpri:%d, ntypttnodepri:%d, ntypchtype:%d\n",
             _FILE_, __LINE__, pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId
             ,pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse
             ,pstruDpchInfoFreq->astruResUserInfo[0].enumServPri
             ,pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode
             , pstruDpchInfoFreq->astruResUserInfo[0].u8PchType
             ,pstruDpchInfoNty->u16NodeIdInUse
             ,pstruDpchInfoNty->enumServPri
             ,pstruDpchInfoNty->u8PriPttNode
             ,pstruDpchInfoNty->u8PchType);

	 AOM_DebugInfo("file:%s, Line:%d. DPCH Conflict!(SelfSendRcvSelfSend) u8SubNetFlag:%d BlkIdx:%d self_id:%d  notify_id:%d\n",_FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);
	 AOM_DebugInfo("file:%s, Line:%d. DPCH Conflict!(SelfSendRcvSelfSend2-1) selfsrc:%d, selfdst:%d, selfServpri:%d, selfpttnodepri:%d, selfpchtype:%d\n",\
	 	     _FILE_, __LINE__, pstruDpchInfoFreq->astruResUserInfo[0].u16SrcId
             ,pstruDpchInfoFreq->astruResUserInfo[0].u16DstIdInUse
             ,pstruDpchInfoFreq->astruResUserInfo[0].enumServPri
             ,pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode
             ,pstruDpchInfoFreq->astruResUserInfo[0].u8PchType);
	 AOM_DebugInfo("file:%s, Line:%d. DPCH Conflict!(SelfSendRcvSelfSend2-2) ntyid:%d, ntyServpri:%d, ntypttnodepri:%d, ntypchtype:%d\n",\
	 	     _FILE_, __LINE__,pstruDpchInfoNty->u16NodeIdInUse,pstruDpchInfoNty->enumServPri
             ,pstruDpchInfoNty->u8PriPttNode
             ,pstruDpchInfoNty->u8PchType);
	
    u16FindIndex = RRM_GetDelayCfgMacIndex(u8SubNetFlag, pstruDpchInfoFreq->enumPchType, u16ResBlkIdx);     
    if(TRUE != g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].bValid)
    {
        u16BlkRspIndex = g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].u16BlkRspIndex;
        if(u16BlkRspIndex >= (u16)g_struRrmDpchInfoList[u8SubNetFlag].u32ResNum)
        {
            u16BlkRspIndex = 0;
        }
        
        SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,
                 "%s, Line:%d. Check DPCH Conflict!(SelfSendRcvSelfSend) u8SubNetFlag:%d, u16ResBlkIdx:%d bWaitRsp:%d  u8Delay:%d u16BlkRspIndex:%d u16MaxWaitSlot:%d\n"
                 , _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].bWaitRsp
                 , g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].u8Delay
                 , g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].u16BlkRspIndex
                 ,g_astruRrmDelayCfgDpchRspInfo[u16BlkRspIndex][u8SubNetFlag].u16MaxWaitSlot);     

		 AOM_DebugInfo("file:%s, Line:%d. Check DPCH Conflict!(SelfSendRcvSelfSend) u8SubNetFlag:%d, u16ResBlkIdx:%d bWaitRsp:%d  u8Delay:%d u16BlkRspIndex:%d u16MaxWaitSlot:%d\n",\
 	             _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx, g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].bWaitRsp
                 , g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].u8Delay
                 , g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].u16BlkRspIndex
                 ,g_astruRrmDelayCfgDpchRspInfo[u16BlkRspIndex][u8SubNetFlag].u16MaxWaitSlot);

    }      

    ALARM(ALARM_ID_WNC_RRM_DPCH_CONFLICT_IND, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, g_u16RrmNodeId, u16NodeId);
    /*+++++++++++++++++++++++2017-10-12 add conflict tip info++++++++++++++++++++++++++ */  

    if((C_ENUM_DOUBLE_LINK_STATUS == RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag)) )
    {
        /* 判定本地和空口优先级高低*/
        if((pstruDpchInfoNty->u8PchType == pstruDpchInfoFreq->astruResUserInfo[0].u8PchType) && (pstruDpchInfoNty->u8PchType == 1))
        {
            if((pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode < pstruDpchInfoNty->u8PriPttNode) ||
                ((pstruDpchInfoFreq->astruResUserInfo[0].u8PriPttNode == pstruDpchInfoNty->u8PriPttNode) && (g_u16RrmNodeId < u16NodeId)))
            {
                bOccupySelf = TRUE;
            }
        }
        else
        {
            /*20200821,mod bug*/
            //if((pstruDpchInfoFreq->astruResUserInfo[0].enumServPri < pstruDpchInfoNty->enumServPri) ||
                //((pstruDpchInfoFreq->astruResUserInfo[0].enumServPri == pstruDpchInfoNty->enumServPri) && (g_u16RrmNodeId < u16NodeId)))
            if((enumPriLocal < pstruDpchInfoNty->enumServPri) || ((enumPriLocal == pstruDpchInfoNty->enumServPri) && (g_u16RrmNodeId < u16NodeId)))                
            {
                bOccupySelf = TRUE;
            }
        }        
    }
    else
    {
        if((pstruDpchInfoNty->u16NodeIdInUse == C_HL_NBR_BRDCST_ADDR) || (pstruDpchInfoNty->u16NodeIdInUse == g_u16RrmNodeId))
        {
            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(SelfSendRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, NtyDstId=%d, bSelfOccupy=FALSE\n",
                     _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoNty->u16NodeIdInUse);             
            bOccupySelf = FALSE;
        }
        else
        {
            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. DPCH Conflict!(SelfSendRcvSelfSend) Single Link, u8LinkStaus:%d, s16AvgSinr[%d][%d]:%d, NtyDstId=%d, bSelfOccupy=TRUE\n",
                     _FILE_, __LINE__, RRM_QueryLinkStatusGiveOnNode(u16NodeId, u8SubNetFlag), u16NodeId, u8SubNetFlag, RRM_GetAvgSinr(u16NodeId, u8SubNetFlag), pstruDpchInfoNty->u16NodeIdInUse);                
            bOccupySelf = TRUE;
        }
    }
    

    /*本地被抢占*/
    if(bOccupySelf != TRUE)
    {
	    /*20190418 zxl add for width and na combine*/
	    struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别 
	    struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识
        RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, pstruDpchInfoNty->u16GroupId, U8_INVALID,pstruDpchInfoNty->u8IsDelay);
        if(pstruDpchInfoNty->u8PchType == 1)
        {
            struUserPara.u8PchType = 1;
            struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
        }
        else
        {
            struUserPara.u8PchType = 0;
        }
        struUserPara.u16DstIdInUse = pstruDpchInfoNty->u16NodeIdInUse;

        if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
        {
            struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
        }
        s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_SF_Rcv, ENUM_HL_CFG_TYPE_RECFG, struUserPara, 0);
        if (C_SYS_OK != s32Ret)
        {
            ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
            return C_SYS_ERR;
        }  
        
        pstruDpchInfoFreq->enumSlotState = ENUM_SLOT_STATE_SF_Rcv;        


        /*跨网节点置对应的其它子网上的时隙块状态*/
        if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
        {
            for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
            {
                u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop]; 
                
                pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

                if(C_SYS_OK != RRM_ResetRvseStateIfUpdateRcvSnd(pstruDpchInfoFreqRvse, C_RRM_CFG_TYPE_UPDATE, pstruDpchInfoFreq))
                {
	            ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
	            return C_SYS_ERR;      	
                }				
            }
        }

        /*记录被抢占资源块*/
        if (stPreempInfoRecord.bLink == TRUE)
        {
            SP_Memcpy(&g_stPreempSelfBlkRecord[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecord[u8SubNetFlag].u16BlkNum].struResUserInfo, &stPreempInfoRecord,
                      sizeof(stPreempInfoRecord));
            g_stPreempSelfBlkRecord[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecord[u8SubNetFlag].u16BlkNum].bAlloc = TRUE;
            g_stPreempSelfBlkRecord[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecord[u8SubNetFlag].u16BlkNum].u16ResBlkIdx = u16ResBlkIdx;
            g_stPreempSelfBlkRecord[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecord[u8SubNetFlag].u16BlkNum].u16TsNum = pstruDpchInfoFreq->u16TsNum;
            g_stPreempSelfBlkRecord[u8SubNetFlag].u16BlkNum++;
        }
        
        if(stPreempInfoRecord.u8PchType == 1)
        {
            SP_Memcpy(&g_stPreempSelfBlkRecordPtt[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecordPtt[u8SubNetFlag].u16BlkNum].struResUserInfo, &stPreempInfoRecord,
                      sizeof(stPreempInfoRecord));
            g_stPreempSelfBlkRecordPtt[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecordPtt[u8SubNetFlag].u16BlkNum].bAlloc = TRUE;
            g_stPreempSelfBlkRecordPtt[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecordPtt[u8SubNetFlag].u16BlkNum].u16ResBlkIdx = u16ResBlkIdx;
            g_stPreempSelfBlkRecordPtt[u8SubNetFlag].astPreempSelfInfo[g_stPreempSelfBlkRecordPtt[u8SubNetFlag].u16BlkNum].u16TsNum = pstruDpchInfoFreq->u16TsNum;
            g_stPreempSelfBlkRecordPtt[u8SubNetFlag].u16BlkNum++;            
        }        
       
    }
 
    return C_SYS_OK;
}    

/****************************************************************************
* 功    能: 本地时隙状态"自己发"，资源通告消息中状态为"空闲"，处理过程
* 修改历史：
*001 2015/12/8    chenjj    create
*002 20170905      chenjj    modify  for  multinet
*****************************************************************************/
s32 RRM_SfSndRcvNtyIdleDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    SYS_STATUS s32Ret = C_SYS_OK;    
    STRU_RRM_RES_USER_INFO struUserPara;
    u16 u16Loop = 0, u16UserPairLoop = 0;
    u16 u16BlkIndex = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;   
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);
    
    if(pstruDpchInfoFreq->u16NodeNum != 1)
    {
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, pstruDpchInfoFreq->u16NodeNum, 0);
        return C_SYS_ERR;       
    }
    /* 跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop]; 
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if ((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                    ||((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv) 
                        && (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId)))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
        }
    }
    
    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 本地"空闲",空口状态"不能收发"
* 修改历史：
*001 20170829   chenjj   create for multinet
*****************************************************************************/
s32 RRM_IdleRcvNtyNoRcvSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_RES_USER_INFO struUserPara;
    u16 u16Loop = 0, u16UserPairLoop = 0;
    u16 u16BlkIndex = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;    
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);

    SP_Memset(&struUserPara, 0, sizeof(struUserPara));

    /* 跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop]; 
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if ((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                    && (TRUE == RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty)))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
            
            pstruDpchInfoFreqRvse->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreqRvse);
        }
    }    

    /*bgn :20190418 zxl add for width and na combine*/
	struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别 
	struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识
	
    RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoNty->u8IsDelay);
    if(pstruDpchInfoNty->u8PchType == 1)
    {
        struUserPara.u8PchType = 1;
        struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
    }
    else
    {
        struUserPara.u8PchType = 0;
    }
    struUserPara.u16DstIdInUse = pstruDpchInfoNty->u16NodeId;
    if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
    {
        struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
    }  
    struUserPara.u8SendRvseNodeInfo = pstruDpchInfoNty->u8SendRvseNodeInfo;
    if(pstruDpchInfoNty->u8SendRvseNodeInfo == 1)
    {
        struUserPara.u16DstIdRvseNet = pstruDpchInfoNty->u16DstIdRvseNet;
        struUserPara.u8DirctRvseNet = pstruDpchInfoNty->u8DirctRvseNet;  
    }
    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_NOT_RcvSnd, ENUM_HL_CFG_TYPE_ADD, struUserPara, 0);
    if (C_SYS_OK != s32Ret)
    {
        AOM_DebugInfo("file:%s, Line:%d.RRM_IdleRcvNtyNoRcvSndDpch!(RRM_ModifyUser2ResDpch ERR ) u8SubNetFlag:%d, u16ResBlkIdx:%d\n",
	         _FILE_, __LINE__, u8SubNetFlag, u16ResBlkIdx);
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, 0, 0);
        return C_SYS_ERR;
    }    
    pstruDpchInfoFreq->enumSlotState = ENUM_SLOT_STATE_NOT_SEND;
    
    return C_SYS_OK;
}    
/****************************************************************************
* 功    能: 本地时隙状态"空闲"，资源通告消息中状态为"删除"，不作处理
* 修改历史：
*001 2015/12/8     chenjj    create
*002 20170905       chenjj    modify  for  multinet
*****************************************************************************/
s32 RRM_IdleRcvNtyDelDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, 0, u16ResBlkIdx, u16NodeId, pstruDpchInfoNty->enumSlotNtyStateFreq1);
    return C_SYS_ERR;
}

/****************************************************************************
* 功    能: 本地时隙状态"空闲"，资源通告消息中状态为"邻居发"，处理过程
* 修改历史：
*001 2015/12/8    chenjj   create
*002 20170905      chenjj   modify  for  multinet
*****************************************************************************/
s32 RRM_IdleRcvNtyNbrSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, u16ResBlkIdx, u16NodeId, pstruDpchInfoNty->enumSlotNtyStateFreq1);    
    return C_SYS_ERR;
}

/****************************************************************************
* 功    能: 本地时隙状态"空闲"，资源通告消息中状态为"自己收"，处理过程
* 修改历史：
*001 2015/12/8    chenjj    create
*002 20170905      chenjj    modify  for  multinet
*****************************************************************************/
s32 RRM_IdleRcvNtySfRcvDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    SYS_STATUS s32Ret = C_SYS_OK;    
    u16 u16Loop = 0, u16UserPairLoop = 0;
    u16 u16BlkIndex = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;
    STRU_RRM_RES_USER_INFO struUserPara;    
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);

    /* 跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop]; 
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if (((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                        && (TRUE == RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty))) 
                    ||((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv) 
                        && (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId)))
                {
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }
                }
                else
                {
                    u16UserPairLoop++;
                }                   
            }
            
            pstruDpchInfoFreqRvse->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreqRvse);
        }
    }

      /* 空口状态的源是自己, 不处理 */
    if (g_u16RrmNodeId == pstruDpchInfoNty->u16NodeId)
    {   
        return C_SYS_OK;
    }  
    /* 添加时隙状态" 邻居收" */
    /*bgn :20190418 zxl add for width and na combine*/
	struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别 
	struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识
	/*end :20190418 zxl add for width and na combine*/
    RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, pstruDpchInfoNty->u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoNty->u8IsDelay);    
    if(pstruDpchInfoNty->u8PchType == 1)
    {
        struUserPara.u8PchType = 1;
        struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
    }
    else
    {
        struUserPara.u8PchType = 0;
    }
    if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
    {
        struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
    }      
    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_NBR_Rcv, ENUM_HL_CFG_TYPE_ADD, struUserPara, 0);
    if (C_SYS_OK != s32Ret)
    {
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
        return C_SYS_ERR;
    }
    pstruDpchInfoFreq->enumSlotState = ENUM_SLOT_STATE_NBR_RcvSnd;
    
    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 本地时隙状态"空闲"，资源通告消息中状态为"自己发"，处理过程
* 修改历史：
*001 2015/12/8    chenjj   create
*002 20170905      chenjj   modify  for  multinet
*****************************************************************************/
s32 RRM_IdleRcvNtySfSndDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16Loop = 0, u16UserPairLoop = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    u16 u16BlkIndex = 0;
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_RES_USER_INFO struUserPara;    
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    u8SubNetFlag = pstruDpchInfoFreq->u8SubNetFlag;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);

    /* 跨网节点清除本次消息对其他子网的影响*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop]; 
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
            {
                if(((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId) 
                        && (TRUE == RRM_IfPreRvseStateDiffNty(&pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop], pstruDpchInfoNty))) 
                    ||((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].enumSlotNodeState == ENUM_SLOT_ND_NBR_Rcv) 
                        && (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId)))
                {
                   RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u8IsDelay);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                    }                     
                }
                else
                {
                    u16UserPairLoop++;
                }
            }
            
            pstruDpchInfoFreqRvse->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreqRvse);
        }
    }

    /*添加"自己收" 时隙状态*/
	//20190418 zxl add for width and na combine
	struUserPara.au8Rsv[3] = pstruDpchInfoNty->u8WidthType; //宽窄带标识别 
	struUserPara.u8ShortorLongCp = pstruDpchInfoNty->u8ShortorLongCp; //长短cp标识

    RRM_SetUserPara(&struUserPara, pstruDpchInfoNty->enumServPri, u16NodeId, C_HL_NBR_BRDCST_ADDR, u16NodeId, U16_INVALID, pstruDpchInfoNty->u16GroupId, U8_INVALID,pstruDpchInfoNty->u8IsDelay);
    if(pstruDpchInfoNty->u8PchType == 1)
    {
        struUserPara.u8PchType = 1;
        struUserPara.u8PriPttNode = pstruDpchInfoNty->u8PriPttNode;
    }
    else
    {
        struUserPara.u8PchType = 0;        
    }
    struUserPara.u16DstIdInUse = pstruDpchInfoNty->u16NodeIdInUse;
    if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc  
    {
        struUserPara.u8Tfi = pstruDpchInfoNty->au8Reserved[0];             
    }      
    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreq, ENUM_SLOT_ND_SF_Rcv, ENUM_HL_CFG_TYPE_ADD, struUserPara, 0);
    if (C_SYS_OK != s32Ret)
    {
        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16NodeId, 0);
        return C_SYS_ERR;
    }  
    pstruDpchInfoFreq->enumSlotState = ENUM_SLOT_STATE_SF_Rcv;
    

    /*跨网节点重置对应的其它子网的资源块状态*/
    if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
    {
        for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
        {
            u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
            
            pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

            if(C_SYS_OK != RRM_ResetRvseStateIfUpdateRcvSnd(pstruDpchInfoFreqRvse, C_RRM_CFG_TYPE_ADD, pstruDpchInfoFreq))
            {
	        ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16NodeId, 0);
	        return C_SYS_ERR;    	
            }			
        }
    }

    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 本地时隙状态"空闲"，资源通告消息中时隙状态为"空闲"，不作处理
* 修改历史：

*****************************************************************************/
s32 RRM_IdleRcvNtyIdleDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    u16 u16Loop = 0, u16UserPairLoop = 0;
    u8 u8SubNetFlag, u8SubNetFlagRvse;
    u16 u16BlkIndex = 0;
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_RES_USER_INFO struUserPara;    
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreqRvse = C_SYS_NULL;    
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;

    u8SubNetFlag = pstruDpchInfoFreq->;
    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);

    /* 跨网节点清除本次消息对其他子网的影响*/
    for(u16Loop = 0; u16Loop < pstruDpchInfoFreq->u16ResIdxNumRvse; u16Loop++)
    {
        u16BlkIndex = pstruDpchInfoFreq->au16ResIdxRvse[u16Loop];
       
        pstruDpchInfoFreqRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

        for (u16UserPairLoop = 0; u16UserPairLoop < pstruDpchInfoFreqRvse->u16NodeNum;)
        {
            if((pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16NtyId == u16NodeId)
                || (pstruDpchInfoFreqRvse->astruResUserInfo[u16UserPairLoop].u16SrcId == u16NodeId))
            {
               RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, u16NodeId, U16_INVALID, U16_INVALID, U8_INVALID,C_RRM_NO_DELAY_EFFECT);
                s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfoFreqRvse, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL,struUserPara, u16UserPairLoop);
                if (C_SYS_OK != s32Ret)
                {
                    ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, u16ResBlkIdx, u16UserPairLoop, u16BlkIndex);
                }                     
            }
            else
            {
                u16UserPairLoop++;
            }
        }
        
        pstruDpchInfoFreqRvse->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfoFreqRvse);
    }
   
    
    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 资源通告消息中时隙状态为"冲突"，告警
* 修改历史：
*001 2015/12/8    chenjj    create
*002 20170905      chenjj    modify  for  multinet
*****************************************************************************/
s32 RRM_OtherRcvConfliDiscDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{ 
    ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, 0, u16ResBlkIdx, pstruDpchInfoNty->enumSlotNtyStateFreq1, u16NodeId);
    return C_SYS_ERR;
}

/****************************************************************************
* 功    能: 本地资源块状态是"冲突" 告警
* 修改历史：
*001 2015/12/8    chenjj    create
*002 20170905      chenjj    modify  for  multinet
*****************************************************************************/
s32 RRM_ConfliRcvOtherDiscDpch
    (u16 u16ResBlkIdx,
     u8 u8Freq, u16 u16NodeId, STRU_DPCH_USE_NTY * pstruDpchInfoNty, STRU_RRM_DPCH_INFO_A * pstruDpchInfoA)
{
    STRU_RRM_DPCH_INFO *pstruDpchInfoFreq = &pstruDpchInfoA[u8Freq].struDpchInfo;
    
    ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, 0, u16ResBlkIdx, pstruDpchInfoFreq->enumSlotState, u16NodeId);
    return C_SYS_ERR;
}

/****************************************************************************
* 功    能:  处理资源通告消息中的业务信道
* 修改历史：
*****************************************************************************/
s32 RRM_ProcNtyMsgDpch(u16 u16ResBlkIdx, u16 u16NodeId, void *pvDpchInfoNty, void *pvDpchInfo)
{
    u16 u16Loop = 0;
    SYS_STATUS s32Ret = C_SYS_OK;
    STRU_RRM_DPCH_INFO_A *pstruDpchInfoA = C_SYS_NULL;
    STRU_DPCH_USE_NTY *pstruDpchInfoNty = C_SYS_NULL;
    ENUM_SLOT_NTY_STATE enumSlotNtyState = ENUM_SLOT_NTY_INVALID;
    ENUM_SLOT_OCCUPY_STATE enumSlotState = ENUM_SLOT_STATE_INVALID;

    pstruDpchInfoA = (STRU_RRM_DPCH_INFO_A *) pvDpchInfo;
    pstruDpchInfoNty = (STRU_DPCH_USE_NTY *) pvDpchInfoNty;

    enumSlotState = pstruDpchInfoA[0].struDpchInfo.enumSlotState;
    enumSlotNtyState = pstruDpchInfoNty->enumSlotNtyStateFreq1;

    if ((enumSlotState >= ENUM_SLOT_STATE_INVALID) || (enumSlotNtyState >= ENUM_SLOT_NTY_INVALID))
    {
        AOM_DebugInfo("RRM_ProcNtyMsgDpch slotstate err,slotstate=%d,ntystate=%d,blkidx=%d,nodeid=%d\n", enumSlotState, enumSlotNtyState,u16ResBlkIdx, u16NodeId);
        return C_SYS_ERR;
    }



    s32Ret =
        g_apfDpchStateMaintainList[enumSlotState][enumSlotNtyState] (u16ResBlkIdx, 0, u16NodeId,
                                                                     pstruDpchInfoNty, pstruDpchInfoA);
    if (C_SYS_OK != s32Ret)
    {
        AOM_DebugInfo("g_apfDpchStateMaintainList err,blkidx=%d,nodeid=%d\n", u16ResBlkIdx, u16NodeId);
    }



    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 处理资源通告消息中的业务信道
* 修改历史：
*****************************************************************************/
s32 RRM_ResNtyProcDpchMain(STRU_WNC_PDU_RES_NTY * pstruResNtyPdu)
{
    u8 u8Loop = 0;
    u16 u16I = 0;
    SYS_STATUS s32Ret = C_SYS_OK;
    u16 u16MinBlk = 0;
    u16 u16MaxBlk = 0;
    u8 u8SubNetFlag = pstruResNtyPdu->u8NetFlag;

    u16MinBlk = 0;
    u16MaxBlk = (u16) g_struRrmDpchInfoList[u8SubNetFlag].u32ResNum;


    RRM_InitPreempBlkPara();

    for (u16I = u16MinBlk; u16I < u16MaxBlk; u16I++)
    {
        s32Ret = RRM_ProcNtyMsgDpch(u16I, pstruResNtyPdu->u16NodeId, &pstruResNtyPdu->astruDpchUseNty[u16I],
                                    &g_struRrmDpchInfoList[u8SubNetFlag].aastruResUserInfo[u16I]);
        if (C_SYS_OK != s32Ret)
        {
            AOM_DebugInfo("RRM_ProcNtyMsgDpch err!u8SubNetFlag=%d,blknum=%d\n", u8SubNetFlag, u16I);
        }
    }


    /*本次申请的节点全部处理完毕,试着恢复被抢占业务 */


    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 业务资源状态生存时间维护函数
* 修改历史：
*001 2015/12/14    chenjj    create
*002 20160627        chenjj     modify  修改为生存期超时后,立即配置mac
*003 20170828        chenjj     modify  for  multinet
*****************************************************************************/
s32 RRM_LiveTimeUpdateDpch(u32 u32SlotCnt)
{
    SYS_STATUS s32Ret = C_SYS_OK;
    u32 u32I = 0;
    u32 u32K = 0;
    u8 u8Loop = 0, u8SubNetFlagRvse = 0;
    u16 u16BlkIndex = 0;
    STRU_RRM_DPCH_INFO *pstruDpchInfo = C_SYS_NULL, *pstruDpchInfoRvse = C_SYS_NULL;
    STRU_RRM_RES_USER_INFO *pstruUserInfo = C_SYS_NULL;
    STRU_RRM_DPCH_INFO struDpchInfoBak;
    //STRU_RRM_WNCMAC_DYN_RESOURCE_CFG stWncMacDynResourceCfg;
    STRU_RRM_RES_USER_INFO struUserPara;
    
    memset(&struUserPara, 0, sizeof(struUserPara));

    /* AVG 模式不维护生存期*/
    if (C_WNC_RRM_EXT_PROC_MODE_AVG == g_struWncRrmExtProcMode.u8Mode)
    {
        return C_SYS_OK;
    }

    for(u8Loop = 0; u8Loop < C_RRM_SUBNET_LEVEL_NUM; u8Loop++)
    {
        RRM_CfgWncMacResStInit(&g_struDyn_DpchTimeout); 
        
        u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8Loop);
        
        for (u32I = 0; u32I < g_struRrmDpchInfoList[u8Loop].u32ResNum; u32I++)
        {
            pstruDpchInfo = &g_struRrmDpchInfoList[u8Loop].aastruResUserInfo[u32I][0].struDpchInfo;
            
            SP_Memset(&struDpchInfoBak, 0, sizeof(struDpchInfoBak));
            
            if(pstruDpchInfo->enumSlotState == ENUM_SLOT_STATE_SF_Rcv)
            {
                SP_Memcpy(&struDpchInfoBak, &g_struRrmDpchInfoList[u8Loop].aastruResUserInfo[u32I][0].struDpchInfo,
                      sizeof(struDpchInfoBak));            
            }

            for (u32K = 0; u32K < pstruDpchInfo->u16NodeNum;)
            {
                pstruUserInfo = &pstruDpchInfo->astruResUserInfo[u32K];

                if ((ENUM_SLOT_ND_SF_Snd == pstruUserInfo->enumSlotNodeState)
                    || ((ENUM_SLOT_ND_NOT_RcvSnd == pstruUserInfo->enumSlotNodeState)
                        && (g_u16RrmNodeId == pstruUserInfo->u16NtyId)))
                {
                    u32K++;
                    continue;
                }
                else
                {
                    if (pstruUserInfo->u32MaxLiveTime >= u32SlotCnt)
                    {
                        pstruUserInfo->u32MaxLiveTime -= u32SlotCnt;
                    }
                    else
                    {
                        pstruUserInfo->u32MaxLiveTime = 0;
                    }
                }

                if (pstruUserInfo->u32MaxLiveTime == 0)
                {
                    SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. RRM_LiveTimeUpdateDpch() LiveTime Timerout!  u8SubNetFlag:%d, u16BlkIndex:%d, enumNodeState:%d, u16NtyId:%d, u16SrcId:%d, u16DstIdInUse:%d,u32UsrPair:%d!\n"
                        , _FILE_, __LINE__, u8Loop, u32I, pstruUserInfo->enumSlotNodeState, pstruUserInfo->u16NtyId, pstruUserInfo->u16SrcId, pstruUserInfo->u16DstIdInUse,u32K);    
                    RRM_SetUserPara(&struUserPara, ENUM_HL_SERVICE_PRI_INVALID, 0, 0, 0, U16_INVALID, U16_INVALID, U8_INVALID,C_RRM_NO_DELAY_EFFECT);
                    s32Ret = RRM_ModifyUser2ResDpch(pstruDpchInfo, ENUM_SLOT_ND_INVALID, ENUM_HL_CFG_TYPE_DEL, struUserPara, (u16) u32K);
                    if (C_SYS_OK != s32Ret)
                    {
                        ALARM(ALARM_ID_WNC_RRM_LIVETIME_TIMEOUT, ALARM_LEVEL_MINOR, u8Loop, u32I, u32K, pstruUserInfo->enumSlotNodeState);
                        return C_SYS_ERR;
                    }
                }
                else
                {
                    u32K++;
                }
            }

            pstruDpchInfo->enumSlotState = RRM_GetCurrSlotState(pstruDpchInfo);

            if ((struDpchInfoBak.enumSlotState == ENUM_SLOT_STATE_SF_Rcv) && (pstruDpchInfo->enumSlotState != ENUM_SLOT_STATE_SF_Rcv))
            {
                struDpchInfoBak.astruResUserInfo[0].au8Rsv[0]=struDpchInfoBak.u8SubNetFlag;
                g_stDynCfgIsrtPreempRcvDpch.astruDpchCfg[C_RRM_PCH_DYN_CFG_NUM].struSlotResChannelInfo.u16LinkId = U16_INVALID;
                RRM_FillDynResCfgToMacSt(C_SYS_NULL, struDpchInfoBak.u8SubNetFlag, struDpchInfoBak.u16ResIdx, &struDpchInfoBak.astruResUserInfo[0], &g_struDyn_DpchTimeout
                    , ENUM_WNCMAC_SLOT_CFG_DEL, ENUM_SERVICE_DIRECTION_RX, FALSE, U8_INVALID);

                ALARM(ALARM_ID_WNC_RRM_LIVETIME_TIMEOUT, ALARM_LEVEL_MINOR, u8Loop, struDpchInfoBak.u16ResIdx,
                      struDpchInfoBak.astruResUserInfo[0].u16SrcId, struDpchInfoBak.astruResUserInfo[0].u16NtyId);

                /* 重置对应的其它子网上资源块的时隙状态*/
                if(RRM_GetNodeType() == C_RRM_NODE_TYPE_BRIDGE)
                {
                    for(u32K = 0; u32K < (u32)pstruDpchInfo->u16ResIdxNumRvse; u32K++)
                    {
                        u16BlkIndex = pstruDpchInfo->au16ResIdxRvse[(u16)u32K];

                        if((ENUM_HL_PCH_TYPE)pstruDpchInfo->au8PchTypeRvse[(u16)u32K] != ENUM_PCH_TYPE_DPCH)
                        {
                            ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, u16BlkIndex, u8SubNetFlagRvse, pstruDpchInfo->au8PchTypeRvse[(u16)u32K], 0); 
                            return C_SYS_ERR;                            
                        } 
                        
                        pstruDpchInfoRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;

    		            if(C_SYS_OK != RRM_ResetRvseStateIfUpdateRcvSnd(pstruDpchInfoRvse, C_RRM_CFG_TYPE_DEL, pstruDpchInfo))
    		            {
                            ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, u16BlkIndex, u8SubNetFlagRvse, pstruDpchInfo->au8PchTypeRvse[(u16)u32K], 0); 
                            return C_SYS_ERR;    	
    		            }						
                    }
                }
            }

        }

        s32Ret = RRM_SndMsg2MacResCfg(&g_struDyn_DpchTimeout, O_WNCMAC_DYN_RESOURCE_CFG);
        if (C_SYS_OK != s32Ret)
        {
            ALARM(ALARM_ID_WNC_RRM_FUN_RET_ERR, ALARM_LEVEL_MINOR, 0, 0, 0, 0);
            return C_SYS_ERR;
        }
        /* 备份资源表*/
        //SP_Memcpy(&g_struRrmDpchInfoListBak[u8Loop], &g_struRrmDpchInfoList[u8Loop], sizeof(g_struRrmDpchInfoListBak[u8Loop]));       
    }

    for(u8Loop = 0; u8Loop < C_RRM_SUBNET_LEVEL_NUM; u8Loop++)
    {
        /* 备份资源表*/
        SP_Memcpy(&g_struRrmDpchInfoListBak[u8Loop], &g_struRrmDpchInfoList[u8Loop], sizeof(g_struRrmDpchInfoListBak[u8Loop]));     	
    }

    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 填写HasConfirmRcv
* 修改历史：
*001 20200914   create    by    cjj
*****************************************************************************/
void RRM_UpdateValueHasConfirmRcv(u8 u8SubNetFlag, u32 u32ResIdx)
{
    STRU_RRM_DPCH_INFO *pstDpchInfo = C_SYS_NULL;
    u16 u16FindIndex=0;

    pstDpchInfo = &g_struRrmDpchInfoList[u8SubNetFlag].aastruResUserInfo[u32ResIdx][0].struDpchInfo;

    /*查该资源块在延迟配MAC结构中的位置*/
    u16FindIndex = RRM_GetDelayCfgMacIndex(u8SubNetFlag, ENUM_PCH_TYPE_DPCH, u32ResIdx); 

    if(ENUM_SLOT_STATE_SF_Rcv != pstDpchInfo->enumSlotState)
    {
        return;
    }

    if(TRUE != g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].bValid)
    {
        return;    
    }

    if((ENUM_WNCMAC_SLOT_CFG_DEL == g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].struCfgInfo.enumSlotConfigType) \
        || (ENUM_WNCMAC_SLOT_CFG_INVALID == g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].struCfgInfo.enumSlotConfigType))
    {
        return;        
    }

    if(ENUM_SERVICE_DIRECTION_RX != g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].struCfgInfo.struSlotResCommonInfo.enumSlotStatus)
    {
        return;
    }    

    if(1 == pstDpchInfo->astruResUserInfo[0].u8PchType)
    {
        if(ENUM_PCH_TYPE_PTTDPCH != g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].struCfgInfo.struSlotResCommonInfo.enumPchType)
        {
            return;
        }
        
        if((pstDpchInfo->astruResUserInfo[0].u16SrcId == g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].struCfgInfo.struSlotResChannelInfo.u16DstId) \
            && (pstDpchInfo->astruResUserInfo[0].u8PriPttNode == g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].struCfgInfo.struSlotResChannelInfo.u8PttPriNode))
        {
            g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].u8HasConfirmedRcv = 0xfd;

            SP_Memcpy(&g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].struCfgInfoConfirmRcv, &g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].struCfgInfo, sizeof(g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].struCfgInfoConfirmRcv));
        }
    
    }
    else
    {
        if(ENUM_PCH_TYPE_DPCH != g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].struCfgInfo.struSlotResCommonInfo.enumPchType)
        {
            return;
        }  

        if((pstDpchInfo->astruResUserInfo[0].u16SrcId == g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].struCfgInfo.struSlotResChannelInfo.u16DstId) \
            && (pstDpchInfo->astruResUserInfo[0].enumServPri == g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].struCfgInfo.struSlotResChannelInfo.au8Reserved[1]))
        {
            g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].u8HasConfirmedRcv = 0xfd;
            SP_Memcpy(&g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].struCfgInfoConfirmRcv, &g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].struCfgInfo, sizeof(g_astruRrmDelayCfgMac[u16FindIndex][u8SubNetFlag].struCfgInfoConfirmRcv));            
        }
       
    }
   
    return;
}
/****************************************************************************
* 功    能: 资源通告消息中业务资源使用情况填写
* pstNtyInfoDpch 业务信息结构
* u32Size     业务结构的最大长度
* 修改历史：
*001 2015/12/24   chenjj    create
*002 20200914     Cjj    每次发送资源通告消息时,如果时隙是接收且在延迟配置过程中,记录是否回复了肯定确认
*****************************************************************************/
s32 RRM_SetRESNtyPduInfoOneFreqDpch(u8 u8SubNetFlag, STRU_DPCH_USE_NTY * pstNtyInfoDpch)
{
    u8 u8Tfi;
    u8 u8SubNetFlagRvse = 0;
    u16 u16LoopInner = 0, u16BlkIndex = 0;
    u32 u32I = 0;
    u32 u32J = 0;
    STRU_RRM_DPCH_INFO *pstDpchInfo = C_SYS_NULL;
    STRU_RRM_DPCH_INFO *pstruDpchInfoRvse = C_SYS_NULL;

    u8SubNetFlagRvse = RRM_GetSubNetFlagRvse(u8SubNetFlag);

    for (u32I = 0; u32I < g_struRrmDpchInfoList[u8SubNetFlag].u32ResNum; u32I++)
    {
        pstDpchInfo = &g_struRrmDpchInfoList[u8SubNetFlag].aastruResUserInfo[u32I][0].struDpchInfo;

        if (ENUM_SLOT_STATE_IDLE == pstDpchInfo->enumSlotState)
        {
            pstNtyInfoDpch[u32I].enumSlotNtyStateFreq1 = ENUM_SLOT_NTY_IDLE;
            pstNtyInfoDpch[u32I].enumSlotNtyStateFreq2 = ENUM_SLOT_NTY_INVALID;
            pstNtyInfoDpch[u32I].enumServPri = ENUM_HL_SERVICE_PRI_0;
            pstNtyInfoDpch[u32I].u16NodeId = 0;
            pstNtyInfoDpch[u32I].u8PchType = 0;  
        }
        else if (ENUM_SLOT_STATE_SF_Snd == pstDpchInfo->enumSlotState)
        {
            pstNtyInfoDpch[u32I].enumSlotNtyStateFreq1 = ENUM_SLOT_NTY_SF_Snd;
            pstNtyInfoDpch[u32I].enumSlotNtyStateFreq2 = ENUM_SLOT_NTY_INVALID;
            pstNtyInfoDpch[u32I].enumServPri = pstDpchInfo->astruResUserInfo[0].enumServPri;
            pstNtyInfoDpch[u32I].u16NodeId = pstDpchInfo->astruResUserInfo[0].u16DstIdInUse;          
            pstNtyInfoDpch[u32I].u8PchType = pstDpchInfo->astruResUserInfo[0].u8PchType;  
            pstNtyInfoDpch[u32I].u16PttSrcId = pstDpchInfo->astruResUserInfo[0].u16PttSrcId;         
            pstNtyInfoDpch[u32I].u16GroupId = pstDpchInfo->astruResUserInfo[0].u16PttGroupId; 
			pstNtyInfoDpch[u32I].u8WidthType = pstDpchInfo->astruResUserInfo[0].au8Rsv[3];  //宽窄带业务块标识
            /*20190520 zxl add for cfg mac delay*/
			pstNtyInfoDpch[u32I].u8IsDelay= pstDpchInfo->astruResUserInfo[0].u8IsDelay;
			pstNtyInfoDpch[u32I].u8ShortorLongCp = pstDpchInfo->astruResUserInfo[0].u8ShortorLongCp;
			/*20190520 zxl add for cfg mac delay*/
            if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc
            {
                pstNtyInfoDpch[u32I].au8Reserved[0] = pstDpchInfo->astruResUserInfo[0].u8Tfi;
            }
            if(pstNtyInfoDpch[u32I].u8PchType == 1)
            {
                pstNtyInfoDpch[u32I].enumServPri = (ENUM_HL_SERVICE_PRI)pstDpchInfo->astruResUserInfo[0].u8PriPttNode;   

                if((g_bPreempSamePriDpch == 1) && (pstDpchInfo->astruResUserInfo[0].au8Rsv[1] == 1)) // add by cjj 20180813
                {
                    if(pstDpchInfo->astruResUserInfo[0].u8PriPttNode == ENUM_HL_SERVICE_PRI_0)
                    {
                        pstNtyInfoDpch[u32I].enumServPri = ENUM_HL_SERVICE_PRI_0;
                        if(100 == g_WNU_u8AlarmSwitch)
                        {
                             SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. RRM_SetRESNtyPduInfoOneFreqDpch() Ptt Prompt u8PriPttNode pri 0-->0, u8SubNetFlag:%d, u16BlkIdx:%d, boolflag:%d, timeleft:%d\n", _FILE_,
                                     __LINE__, pstDpchInfo->u16FreqSeq, pstDpchInfo->u16ResIdx, pstDpchInfo->astruResUserInfo[0].au8Rsv[1], pstDpchInfo->astruResUserInfo[0].au8Rsv[2]);                             
                        }                          
                    }
                    else
                    {
                        pstNtyInfoDpch[u32I].enumServPri = pstDpchInfo->astruResUserInfo[0].u8PriPttNode-1;  
                        if(100 == g_WNU_u8AlarmSwitch)
                        {
                            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. RRM_SetRESNtyPduInfoOneFreqDpch() Ptt Prompt u8PriPttNode pri %d-->%d, u8SubNetFlag:%d, u16BlkIdx:%d, boolflag:%d, timeleft:%d\n", _FILE_,
                                     __LINE__, pstDpchInfo->astruResUserInfo[0].u8PriPttNode, pstDpchInfo->astruResUserInfo[0].u8PriPttNode-1, pstDpchInfo->u16FreqSeq, pstDpchInfo->u16ResIdx, pstDpchInfo->astruResUserInfo[0].au8Rsv[1], pstDpchInfo->astruResUserInfo[0].au8Rsv[2]);                             
                        }
                    }
                    
                    if(pstDpchInfo->astruResUserInfo[0].au8Rsv[2] != 0)
                    {
                        pstDpchInfo->astruResUserInfo[0].au8Rsv[2]--;
                    }
                    if(pstDpchInfo->astruResUserInfo[0].au8Rsv[2] == 0)
                    {
                        pstDpchInfo->astruResUserInfo[0].au8Rsv[1] = 0;
                    }
                }                    
            }
            else 
            {
                if((g_bPreempSamePriDpch == 1) && (pstDpchInfo->astruResUserInfo[0].au8Rsv[1] == 1))
                {
                    if(pstDpchInfo->astruResUserInfo[0].enumServPri == ENUM_HL_SERVICE_PRI_0)
                    {
                        pstNtyInfoDpch[u32I].enumServPri = ENUM_HL_SERVICE_PRI_0;
                        if(100 == g_WNU_u8AlarmSwitch)
                        {
                            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. RRM_SetRESNtyPduInfoOneFreqDpch() Service Prompt enumServPri  0-->0, u8SubNetFlag:%d, u16BlkIdx:%d, boolflag:%d, timeleft:%d\n", _FILE_,
                                     __LINE__, pstDpchInfo->u16FreqSeq, pstDpchInfo->u16ResIdx, pstDpchInfo->astruResUserInfo[0].au8Rsv[1], pstDpchInfo->astruResUserInfo[0].au8Rsv[2]);                                 
                        }
                    }
                    else
                    {
                        /*20200815,cjj mod 融合波形,临时提升到优先级3*/
                        //pstNtyInfoDpch[u32I].enumServPri = pstDpchInfo->astruResUserInfo[0].enumServPri-1;  
                        pstNtyInfoDpch[u32I].enumServPri = ENUM_HL_SERVICE_PRI_3;  
                        //if(100 == g_WNU_u8AlarmSwitch)
                        {
                            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. RRM_SetRESNtyPduInfoOneFreqDpch()-ENUM_SLOT_STATE_SF_Snd Service Prompt enumServPri  %d-->%d, u8SubNetFlag:%d, u16BlkIdx:%d, boolflag:%d, timeleft:%d\n", _FILE_,
                                     __LINE__, pstDpchInfo->astruResUserInfo[0].enumServPri, pstNtyInfoDpch[u32I].enumServPri, pstDpchInfo->u16FreqSeq, pstDpchInfo->u16ResIdx, pstDpchInfo->astruResUserInfo[0].au8Rsv[1], pstDpchInfo->astruResUserInfo[0].au8Rsv[2]);                               
                        }
                    }

                    if(pstDpchInfo->astruResUserInfo[0].au8Rsv[2] != 0)
                    {
                        pstDpchInfo->astruResUserInfo[0].au8Rsv[2]--;
                    }
                    if(pstDpchInfo->astruResUserInfo[0].au8Rsv[2] == 0)
                    {
                        pstDpchInfo->astruResUserInfo[0].au8Rsv[1] = 0;
                    }
                } 
                
            }
        }
        else if (ENUM_SLOT_STATE_SF_Rcv == pstDpchInfo->enumSlotState)
        {
            pstNtyInfoDpch[u32I].enumSlotNtyStateFreq1 = ENUM_SLOT_NTY_SF_Rcv;
            pstNtyInfoDpch[u32I].enumSlotNtyStateFreq2 = ENUM_SLOT_NTY_INVALID;
            pstNtyInfoDpch[u32I].enumServPri = pstDpchInfo->astruResUserInfo[0].enumServPri;
            pstNtyInfoDpch[u32I].u16NodeId = pstDpchInfo->astruResUserInfo[0].u16SrcId;
            pstNtyInfoDpch[u32I].u8PchType = pstDpchInfo->astruResUserInfo[0].u8PchType;       
            pstNtyInfoDpch[u32I].u16PttSrcId = pstDpchInfo->astruResUserInfo[0].u16PttSrcId;     
            pstNtyInfoDpch[u32I].u16GroupId = pstDpchInfo->astruResUserInfo[0].u16PttGroupId;  
            pstNtyInfoDpch[u32I].u8WidthType = pstDpchInfo->astruResUserInfo[0].au8Rsv[3];  //宽窄带业务块标识
            /*20190520 zxl add for cfg mac delay*/
			pstNtyInfoDpch[u32I].u8IsDelay= pstDpchInfo->astruResUserInfo[0].u8IsDelay;
			pstNtyInfoDpch[u32I].u8ShortorLongCp = pstDpchInfo->astruResUserInfo[0].u8ShortorLongCp;
			/*20190520 zxl add for cfg mac delay*/
            if(pstNtyInfoDpch[u32I].u8PchType == 1)
            {
                pstNtyInfoDpch[u32I].enumServPri = (ENUM_HL_SERVICE_PRI)pstDpchInfo->astruResUserInfo[0].u8PriPttNode;                
            }  
            if(g_bPreempSamePriDpch == 1)// 20181031 cjj add for res avg cnd. amc
            {
                pstNtyInfoDpch[u32I].au8Reserved[0] = pstDpchInfo->astruResUserInfo[0].u8Tfi;
            } 

            /*延迟配置变量中的待延迟配置接收和当前资源表的接收一致,认为回复了肯定确认,记录下来*/
            RRM_UpdateValueHasConfirmRcv(u8SubNetFlag, u32I);
            
        }
        else if(ENUM_SLOT_STATE_RVSEUSE == pstDpchInfo->enumSlotState)/*跨网节点才有该状态*/
        {
            pstNtyInfoDpch[u32I].enumSlotNtyStateFreq1 = ENUM_SLOT_NTY_NO_RcvSnd;
            pstNtyInfoDpch[u32I].enumSlotNtyStateFreq2 = ENUM_SLOT_NTY_INVALID;
            pstNtyInfoDpch[u32I].enumServPri = pstDpchInfo->astruResUserInfo[0].enumServPri;
            pstNtyInfoDpch[u32I].u16NodeId = pstDpchInfo->astruResUserInfo[0].u16DstIdInUse;
            pstNtyInfoDpch[u32I].u8PchType = pstDpchInfo->astruResUserInfo[0].u8PchType;  
            pstNtyInfoDpch[u32I].u16PttSrcId = pstDpchInfo->astruResUserInfo[0].u16PttSrcId;       
            pstNtyInfoDpch[u32I].u16GroupId = pstDpchInfo->astruResUserInfo[0].u16PttGroupId;  
			pstNtyInfoDpch[u32I].u8WidthType = pstDpchInfo->astruResUserInfo[0].au8Rsv[3];  //宽窄带业务块标识
			/*20190520 zxl add for cfg mac delay*/
			pstNtyInfoDpch[u32I].u8IsDelay= pstDpchInfo->astruResUserInfo[0].u8IsDelay;
			pstNtyInfoDpch[u32I].u8ShortorLongCp = pstDpchInfo->astruResUserInfo[0].u8ShortorLongCp;
			/*20190520 zxl add for cfg mac delay*/            
            if((g_bPreempSamePriDpch == 1) && (pstNtyInfoDpch[u32I].u16NodeId != C_RRM_NTY_DST_CPCH_OCCUPY)) // 20181031 cjj add for res avg cnd. amc
            {
                for(u16LoopInner= 0; u16LoopInner < pstDpchInfo->u16ResIdxNumRvse; u16LoopInner++)
                {
                    u16BlkIndex = pstDpchInfo->au16ResIdxRvse[u16LoopInner];

                    if((ENUM_HL_PCH_TYPE)pstDpchInfo->au8PchTypeRvse[u16LoopInner] != ENUM_PCH_TYPE_DPCH)
                    {
                        ALARM(ALARM_ID_WNC_RRM_ABNRMAL_RES_STATE, ALARM_LEVEL_MINOR, u16BlkIndex, u8SubNetFlag, pstDpchInfo->au8PchTypeRvse[u16LoopInner], u32I); 
                        return C_SYS_ERR;                            
                    }  
                    
                    pstruDpchInfoRvse = &g_struRrmDpchInfoList[u8SubNetFlagRvse].aastruResUserInfo[u16BlkIndex][0].struDpchInfo;
                    if(pstruDpchInfoRvse->enumSlotState == ENUM_SLOT_STATE_SF_Snd) 
                    {

                        pstNtyInfoDpch[u32I].au8Reserved[0] = pstruDpchInfoRvse->astruResUserInfo[0].u8Tfi;

                    }
                    else if(pstruDpchInfoRvse->enumSlotState == ENUM_SLOT_STATE_SF_Rcv)   
                    {
                        pstNtyInfoDpch[u32I].au8Reserved[0] = pstruDpchInfoRvse->astruResUserInfo[0].u8Tfi; 
                                      
                        if(pstNtyInfoDpch[u32I].au8Reserved[0] != pstDpchInfo->astruResUserInfo[0].u8Tfi)
                        {
                            SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,"%s, Line:%d. Check enumState u8SubNetFlag:%d, u16BlkIdxRvse:%d, u16BlkIdxRvse:%d, Tfi:%d, TfiRvse:%d, u32I:%d.\n"\
                                , _FILE_, __LINE__, u8SubNetFlag, pstDpchInfo->u16ResIdx, pstruDpchInfoRvse->u16ResIdx, pstDpchInfo->astruResUserInfo[0].u8Tfi, pstNtyInfoDpch[u32I].au8Reserved[0], u32I);                                         
                        }                        
                    }
                    else
                    {
                        SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE,"%s, Line:%d. Check enumState u8SubNetFlag:%d, pstDpchInfo->u16ResIdxNumRvse:%d, u16LoopInner:%d, u16BlkIndex:%d, pstruDpchInfoRvse->enumSlotState:%d, u32I:%d.\n"\
                            , _FILE_, __LINE__, u8SubNetFlag, pstDpchInfo->u16ResIdxNumRvse, u16LoopInner, u16BlkIndex, pstruDpchInfoRvse->enumSlotState, u32I);                        
                    }
                }

            } 

            if((g_bSendRvseNodeInfo == 1) && (pstNtyInfoDpch[u32I].u16NodeId != C_RRM_NTY_DST_CPCH_OCCUPY)) 
            {
                pstNtyInfoDpch[u32I].au8Reserved[0] = pstDpchInfo->astruResUserInfo[0].u8Tfi;
                pstNtyInfoDpch[u32I].u16DstIdRvseNet = pstDpchInfo->astruResUserInfo[0].u16DstIdRvseNet;   
                pstNtyInfoDpch[u32I].u8DirctRvseNet = pstDpchInfo->astruResUserInfo[0].u8DirctRvseNet;     
            }
            if(pstNtyInfoDpch[u32I].u8PchType == 1)
            {
                pstNtyInfoDpch[u32I].enumServPri = (ENUM_HL_SERVICE_PRI)pstDpchInfo->astruResUserInfo[0].u8PriPttNode; 
                /*20200821,mod bug*/
                if(pstDpchInfo->astruResUserInfo[0].u16SrcId == g_u16RrmNodeId)
                {
                    /*本子网RVSE,只有另外一个子网用作自己发时,才通告提升优先级*/
                    if((g_bPreempSamePriDpch == 1) && (pstDpchInfo->astruResUserInfo[0].au8Rsv[1] == 1))
                    {
                        if(pstDpchInfo->astruResUserInfo[0].u8PriPttNode == ENUM_HL_SERVICE_PRI_0)
                        {
                            pstNtyInfoDpch[u32I].enumServPri = ENUM_HL_SERVICE_PRI_0;
                            if(100 == g_WNU_u8AlarmSwitch)
                            {
                                 SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. RRM_SetRESNtyPduInfoOneFreqDpch() Ptt Prompt u8PriPttNode pri 0-->0, u8SubNetFlag:%d, u16BlkIdx:%d, boolflag:%d, timeleft:%d\n", _FILE_,
                                         __LINE__, pstDpchInfo->u16FreqSeq, pstDpchInfo->u16ResIdx, pstDpchInfo->astruResUserInfo[0].au8Rsv[1], pstDpchInfo->astruResUserInfo[0].au8Rsv[2]);                             
                            }                          
                        }
                        else
                        {
                            pstNtyInfoDpch[u32I].enumServPri = pstDpchInfo->astruResUserInfo[0].u8PriPttNode-1;  
                            if(100 == g_WNU_u8AlarmSwitch)
                            {
                                SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. RRM_SetRESNtyPduInfoOneFreqDpch() Ptt Prompt u8PriPttNode pri %d-->%d, u8SubNetFlag:%d, u16BlkIdx:%d, boolflag:%d, timeleft:%d\n", _FILE_,
                                         __LINE__, pstDpchInfo->astruResUserInfo[0].u8PriPttNode, pstDpchInfo->astruResUserInfo[0].u8PriPttNode-1, pstDpchInfo->u16FreqSeq, pstDpchInfo->u16ResIdx, pstDpchInfo->astruResUserInfo[0].au8Rsv[1], pstDpchInfo->astruResUserInfo[0].au8Rsv[2]);                             
                            }
                        }
                        
                        if(pstDpchInfo->astruResUserInfo[0].au8Rsv[2] != 0)
                        {
                            pstDpchInfo->astruResUserInfo[0].au8Rsv[2]--;
                        }
                        if(pstDpchInfo->astruResUserInfo[0].au8Rsv[2] == 0)
                        {
                            pstDpchInfo->astruResUserInfo[0].au8Rsv[1] = 0;
                        }
                    }               
                }
                
            } 
            else 
            {
                if(pstDpchInfo->astruResUserInfo[0].u16SrcId == g_u16RrmNodeId)
                {
                    if((g_bPreempSamePriDpch == 1) && (pstDpchInfo->astruResUserInfo[0].au8Rsv[1] == 1))
                    {
                        if(pstDpchInfo->astruResUserInfo[0].enumServPri == ENUM_HL_SERVICE_PRI_0)
                        {
                            pstNtyInfoDpch[u32I].enumServPri = ENUM_HL_SERVICE_PRI_0;
                            if(100 == g_WNU_u8AlarmSwitch)
                            {
                                SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. RRM_SetRESNtyPduInfoOneFreqDpch() Service Prompt enumServPri  0-->0, u8SubNetFlag:%d, u16BlkIdx:%d, boolflag:%d, timeleft:%d\n", _FILE_,
                                         __LINE__, pstDpchInfo->u16FreqSeq, pstDpchInfo->u16ResIdx, pstDpchInfo->astruResUserInfo[0].au8Rsv[1], pstDpchInfo->astruResUserInfo[0].au8Rsv[2]);                                 
                            }
                        }
                        else
                        {
                            /*20200815,cjj mod 融合波形,临时提升到优先级3*/
                            //pstNtyInfoDpch[u32I].enumServPri = pstDpchInfo->astruResUserInfo[0].enumServPri-1;  
                            pstNtyInfoDpch[u32I].enumServPri = ENUM_HL_SERVICE_PRI_3;  
                            //if(100 == g_WNU_u8AlarmSwitch)
                            {
                                SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. RRM_SetRESNtyPduInfoOneFreqDpch()-ENUM_SLOT_STATE_RVSEUSE Service Prompt enumServPri  %d-->%d, u8SubNetFlag:%d, u16BlkIdx:%d, boolflag:%d, timeleft:%d\n", _FILE_,
                                         __LINE__, pstDpchInfo->astruResUserInfo[0].enumServPri, pstNtyInfoDpch[u32I].enumServPri, pstDpchInfo->u16FreqSeq, pstDpchInfo->u16ResIdx, pstDpchInfo->astruResUserInfo[0].au8Rsv[1], pstDpchInfo->astruResUserInfo[0].au8Rsv[2]);                               
                            }
                        }

                        if(pstDpchInfo->astruResUserInfo[0].au8Rsv[2] != 0)
                        {
                            pstDpchInfo->astruResUserInfo[0].au8Rsv[2]--;
                        }
                        if(pstDpchInfo->astruResUserInfo[0].au8Rsv[2] == 0)
                        {
                            pstDpchInfo->astruResUserInfo[0].au8Rsv[1] = 0;
                        }
                    }                
                }  
            }
            /*20200821,mod bug*/
            
        }        
        else if (ENUM_SLOT_STATE_NBR_RcvSnd == pstDpchInfo->enumSlotState)
        {          
            /*查看是否有邻居发或者邻居收发 */
            for (u32J = 0; u32J < pstDpchInfo->u16NodeNum; u32J++)
            {
                if ((ENUM_SLOT_ND_NBR_Snd == pstDpchInfo->astruResUserInfo[u32J].enumSlotNodeState)
                    || (ENUM_SLOT_ND_NBR_RcvSnd == pstDpchInfo->astruResUserInfo[u32J].enumSlotNodeState))
                {
                    pstNtyInfoDpch[u32I].enumSlotNtyStateFreq1 = ENUM_SLOT_NTY_NBR_Snd;
                    pstNtyInfoDpch[u32I].enumSlotNtyStateFreq2 = ENUM_SLOT_NTY_INVALID;
                    pstNtyInfoDpch[u32I].enumServPri = ENUM_HL_SERVICE_PRI_0;
                    pstNtyInfoDpch[u32I].u16NodeId = 0;
                    pstNtyInfoDpch[u32I].u8PchType = 0;
			        pstNtyInfoDpch[u32I].u8WidthType = pstDpchInfo->astruResUserInfo[0].au8Rsv[3];  //宽窄带业务块标识
			        pstNtyInfoDpch[u32I].u8ShortorLongCp = pstDpchInfo->astruResUserInfo[0].u8ShortorLongCp;  //宽窄带业务块标识
                    SP_Print(C_MODULE_ID_WNL_WNC, DEBUG_LEVEL_MODULE, "%s, Line:%d. Check enumSlotNodeState:%d u8SubNetFlag:%d !\n", _FILE_, __LINE__
                        , pstDpchInfo->astruResUserInfo[u32J].enumSlotNodeState, u8SubNetFlag);
                    break;
                }
            }
            if (u32J == pstDpchInfo->u16NodeNum)
            {
                pstNtyInfoDpch[u32I].enumSlotNtyStateFreq1 = ENUM_SLOT_NTY_IDLE;
                pstNtyInfoDpch[u32I].enumSlotNtyStateFreq2 = ENUM_SLOT_NTY_INVALID;
                pstNtyInfoDpch[u32I].enumServPri = ENUM_HL_SERVICE_PRI_0;
                pstNtyInfoDpch[u32I].u16NodeId = 0;
                pstNtyInfoDpch[u32I].u8PchType = 0;
            }
        }
        else if(ENUM_SLOT_STATE_NOT_SEND == pstDpchInfo->enumSlotState)
	    {
            pstNtyInfoDpch[u32I].enumSlotNtyStateFreq1 = ENUM_SLOT_NTY_IDLE;
            pstNtyInfoDpch[u32I].enumSlotNtyStateFreq2 = ENUM_SLOT_NTY_INVALID;
            pstNtyInfoDpch[u32I].enumServPri = ENUM_HL_SERVICE_PRI_0;
            pstNtyInfoDpch[u32I].u16NodeId = 0;
            pstNtyInfoDpch[u32I].u8PchType = 0;  	 	
	    }
        else
        {
            ALARM(ALRAM_ID_WNC_RRM_OTHER_ERR, ALARM_LEVEL_MINOR, u8SubNetFlag, pstDpchInfo->enumSlotState, 0, 0);
        }
    }
    return C_SYS_OK;
}

/****************************************************************************
* 功    能: 资源通告消息中业务资源使用情况填写
* pstNtyInfoDpch 业务信息结构
* u32Size     业务结构的最大长度
* 修改历史：

*****************************************************************************/
s32 RRM_ClusterSetRESNtyPduInfoDpch(u8 u8SubNetFlag, STRU_DPCH_USE_NTY * pstNtyInfoDpch)
{
    if (C_SYS_OK != RRM_SetRESNtyPduInfoOneFreqDpch(u8SubNetFlag, pstNtyInfoDpch))
    {

        return C_SYS_ERR;
    }

    return C_SYS_OK;
}

#endif
/**************************** 源文件结束 *******************************/

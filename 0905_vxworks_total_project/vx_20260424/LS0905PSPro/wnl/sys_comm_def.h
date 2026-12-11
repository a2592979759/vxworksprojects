/*******************************************************************************
* COPYRIGHT GKRC
********************************************************************************
* 文件名称: sys_comm_def.h
*
* 功能说明: 定义软件模块ID、任务名、任务优先级、堆栈大小等公共宏定义
*
* 修改历史: 
* 编号    日期          修改人               内容描述
* 001   20230531    liujisheng      创建基础版本
*******************************************************************************/
#ifndef SYS_COMM_DEF_H
#define SYS_COMM_DEF_H

#define AOM_DEBUG_INFO_LOG_PATH     "debuginfo"

/* AP软件模块ID宏定义 */
#define C_MODULE_ID_AP_BASE                 (10)                                /* BCP处理器模块ID定义起始          */
#define C_MODULE_ID_AP_DATA                 (C_MODULE_ID_AP_BASE + 1)  
/***************高层软件模块ID宏定义*****************************/
#define C_MODULE_ID_BASE                   30
#define C_MODULE_ID_MAC_SEND               (C_MODULE_ID_BASE+1)
#define C_MODULE_ID_MAC_RECV               (C_MODULE_ID_BASE+2)
#define C_MODULE_ID_WNL_WNC                (C_MODULE_ID_BASE+3)
#define C_MODULE_ID_WNL_WNU                (C_MODULE_ID_BASE+4)
#define C_MODULE_ID_CCM_SEND                (C_MODULE_ID_BASE+5)

/***************DSP模块ID宏定义*****************************/
#define C_MODULE_ID_DSP_BASE                   60
#define C_MODULE_ID_DSP_BCM                   (C_MODULE_ID_DSP_BASE+1)
#define C_MODULE_ID_DSP_CCDL                  (C_MODULE_ID_DSP_BASE+2)
#define C_MODULE_ID_DSP_CCUL                  (C_MODULE_ID_DSP_BASE+3)

#define C_HL_TASKNAME_tMACSEND                 ("tMACSEND")
#define C_HL_TASKPRIO_tMACSEND                   (60)
#define C_HL_TASKSTACK_tMACSEND                 (100000)

#define C_HL_TASKNAME_tMACRECV                 ("tMACRECV")
#define C_HL_TASKPRIO_tMACRECV                   (115)
#define C_HL_TASKSTACK_tMACRECV                 (100000)

#define C_HL_TASKNAME_tWNC                 ("tWNC")
#define C_HL_TASKPRIO_tWNC                   (120)
#define C_HL_TASKSTACK_tWNC                 (100000)

#define C_HL_TASKNAME_tWNU                 ("tWNU")
#define C_HL_TASKPRIO_tWNU                   (130)
#define C_HL_TASKSTACK_tWNU                 (100000)

#define O_DDMAC_MICRO_SLOT_IND              1000
#define O_DDMACRECV_MICRO_SLOT_IND              1001
#define O_PLMAC_DATA_IND                    1002
#define O_MACPL_DATA_IND                    1003
#define O_MACPL_SLOT_CONFIG                 1004

#define O_DDWNC_MICRO_SLOT_IND              2000

#define O_DDWNU_MICRO_SLOT_IND              3000

/***********MAC->WNC之间的消息流(300-399)************/
#define O_MACWNC_BASE                      (300)
#define O_MACWNC_DATA_IND                      (O_MACWNC_BASE+1) /*MAC给WNC上报控制帧数据体*/

/***********WNC->MAC之间的消息流(400-499)************/
#define O_WNCMAC_BASE                      (400)
#define O_WNCMAC_TM_DATA_IND                      (O_WNCMAC_BASE+1) /*WNC给MAC下发控制帧数据体*/
/***********MAC->WNU之间的消息流(500-599)************/
#define O_MACWNU_BASE                      (500)
#define O_MACWNU_DATA_IND                      (O_MACWNU_BASE+1) /*MAC给WNU上报数据帧数据包*/
/***********WNU->MAC之间的消息流(600-699)************/
#define O_WNUMAC_BASE                      (600)
#define O_WNUMAC_SDU_DATA                      (O_WNUMAC_BASE+1) /*WNU给MAC下发SDU的数据包*/
/***********WNC->WNU之间的消息流(700-799)************/

/***********WNU->WNC之间的消息流(800-899)************/

/***********WNC内部之间的消息流(900-999)************/

/*********MCM和WNU之间的消息流***********/
#define O_MCMWNU_BASE   (0)
#define O_MCMWNU_IP_DATA_REQ          (O_MCMWNU_BASE + 1)    /* MCM给WNU下发消息 */
#define O_WNUMCM_IP_DATA_IND          (O_MCMWNU_BASE + 2)    /* WNU给MCM上报消息 */

/*宏定义公共变量*/
#define U8_INVALID                   (0xFF)
#define U16_INVALID                   (0xFFFF)
#define U32_INVALID                   (0xFFFFFFFF)
#define S16_INVALID                   (0x7FFF)


/*定义首地址置位值*/
#define C_WORK_PARA_VALUE       0
#define C_TIME_SET_AND_ADJUST_VALUE       1
#define C_SEND_DATA_VALUE       2
#define C_PARA_CONFIG_VALUE       3
#define C_TIME_VALUE       4


#endif /*SYS_COMM_DEF_H*/

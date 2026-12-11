#ifndef _REMOTEUPDATE_H_
#define _REMOTEUPDATE_H_

extern unsigned int ctrlRemoteUpdate;
extern int UpdateStart;  //升级开始:1->创建发送参数处理任务
extern int UpdateReset;  //升级复位:1->从第一包开始发
extern int FileSelect;

//从main.c copy至此
#define VERSION_BUF_LEN 32
extern unsigned char QDPsVersion[VERSION_BUF_LEN];
extern unsigned char QDPlVersion[VERSION_BUF_LEN];
extern unsigned char QDFpgaF1Version[VERSION_BUF_LEN];
extern unsigned char QDFpgaF3Version[VERSION_BUF_LEN];


extern TASK_ID RuRecvFiberTask_TaskID;   /*接收光纤 参数处理任务ID*/
extern TASK_ID RuSendFiberProc_TaskID;   /*发送光纤 参数处理任务ID*/
extern TASK_ID RuSendFiberTask_TaskID;   /*发送光纤任务ID*/

#define RUFIBER_ISR_NUM    86   /* 接收中断号,主机使用86号 */
#define CHUNKSIZE      (16364)         //数据长度       
#define RUMAXMSGLEN    (16384)         //一条光纤的最大消息长度

#define BRAM_W_BASE    (0x48000000) //主机写
#define BRAM_R_BASE    (0x48030000) //主机读
/*
 * @Author: zhouyu 
 * @Date:2024-01-30
 * @Description: 远程更新初始化函数
 * @param
 * 		无
 * @return
 * 		无
 * */
void RemoteUpdateInit(void);

/*
 * @Author: zhouyu 
 * @Date:2024-02-21
 * @Description: 发送数据至光纤处理任务函数，处理要更新的文件数据，如文件校验、数据读取、参数设置、封包等等
 * @param
 * 		无
 * @return
 * 		无
 * */
void RuSendFibreProcTask();
void RuRecvFiberTask();


void RuVersionCheck(char* filename,char* lastversion);




#endif

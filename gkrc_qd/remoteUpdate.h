#ifndef _REMOTEUPDATE_H_
#define _REMOTEUPDATE_H_


extern int UpdateStart;  //升级开始:1->创建发送参数处理任务
extern int UpdateReset;  //升级复位:1->从第一包开始发

#define  RUFIBER_ISR_NUM    84   /* 接收中断号,前端使用84 */
#define CHUNKSIZE      (16364)         //数据长度
#define RUMAXMSGLEN    (16384)         //一条光纤的最大消息长度

#define BRAM_W_BASE    (0x48030000) //前端写
#define BRAM_R_BASE    (0x48000000) //前端读

#define PS_FILE_PATH_LAST       "/mmc0:1/qdsz-app_last.out"
#define PL_FPGA_FILE_PATH_LAST  "/mmc0:1/TX017_QDSZ_Z7_TOP_last.bit"
#define F1_FPGA_FILE_PATH_LAST  "/mmc0:1/TX017_QDSZ_V7_TOP_last.bit"
#define F3_FPGA_FILE_PATH_LAST  "/mmc0:1/TX017_QDSZ_K7_TOP_last.bit"

#define PS_FILE_PATH_TEMP       "/mmc0:1/qdsz-app_temp.out"
#define PL_FPGA_FILE_PATH_TEMP  "/mmc0:1/TX017_QDSZ_Z7_TOP_temp.bit"
#define F1_FPGA_FILE_PATH_TEMP  "/mmc0:1/TX017_QDSZ_V7_TOP_temp.bit"
#define F3_FPGA_FILE_PATH_TEMP  "/mmc0:1/TX017_QDSZ_K7_TOP_temp.bit"

#define PS_FILE_PATH       "/mmc0:1/qdsz-app.out"
#define PL_FPGA_FILE_PATH  "/mmc0:1/TX017_QDSZ_Z7_TOP.bit"
#define F1_FPGA_FILE_PATH  "/mmc0:1/TX017_QDSZ_V7_TOP.bit"
#define F3_FPGA_FILE_PATH  "/mmc0:1/TX017_QDSZ_K7_TOP.bit"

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



#endif

#ifndef _BRAM_H_
#define _BRAM_H_

/*
 * 函数名：BramStatusWrite
 * 功     能：bram1写函数
 * 输入参数：offset		偏移地址
 * 			value		写入值
 * 返回参数：无
 */

void BramUDPWrite(unsigned int offset, unsigned int value);

/*
 * 函数名：BramStatusRead
 * 功     能：bram1读函数
 * 输入参数：offset		偏移地址
 * 返回参数：value		读出值
 */
unsigned int BramUDPRead(unsigned int offset);

/*
 * 函数名：BramCtrlWrite
 * 功     能：bram0写函数
 * 输入参数：offset		偏移地址
 * 			value		写入值
 * 返回参数：无
 */
void BramCtrlWrite(unsigned int offset, unsigned int value);

/*
 * 函数名：BramCtrlRead
 * 功     能：bram0读函数
 * 输入参数：offset		偏移地址
 * 返回参数：value		读出值
 */
unsigned int BramCtrlRead(unsigned int offset);

/*
 * 函数名：BramStatusWrite
 * 功     能：bram1写函数
 * 输入参数：offset		偏移地址
 * 			value		写入值
 * 返回参数：无
 */
void BramStatusWrite(unsigned int offset, unsigned int value);

/*
 * 函数名：BramStatusRead
 * 功     能：bram1读函数
 * 输入参数：offset		偏移地址
 * 返回参数：value		读出值
 */
unsigned int BramStatusRead(unsigned int offset);

/*
 * 函数名：	BramStatusWrite
 * 功     能：	infoBram写函数
 * 输入参数： base 		基地址
 * 			offset		偏移地址
 * 			value		写入值
 * 返回参数：无
 */

void BramInfoWrite(unsigned int base, unsigned int offset, unsigned int value);

/*
 * 函数名：	BramStatusRead
 * 功     能：	infoBram读函数
 * 输入参数： base 		基地址
 * 			offset		偏移地址
 * 返回参数:	value		读出值
 */
unsigned int BramInfoRead(unsigned int base,unsigned int offset);

#define BRAM_A_BASE		(0x42000000)
#define BRAM_B_BASE		(0x40040000)
#define BRAM_C_BASE		(0x42000000)
#define BRAM_D_BASE		(0x44000000)

#define BRAM_A_FAST_CTRL	(0x000)			//下发快速数据状态标志
#define BRAM_A_DEVCTRL_CHA	(0x100)			//设备控制指令（A路）
#define BRAM_A_DEVCTRL_CHB	(0x120)			//设备控制指令（B路）
#define BRAM_A_DEVCTRL_CHC	(0x140)			//设备控制指令（C路）
#define BRAM_A_DEVCTRL_CHD	(0x160)			//设备控制指令（D路）

#define BRAM_A_DEVCLR_CHA	(0x180)			//统计清零指令（A路）
#define BRAM_A_DEVCLR_CHB	(0x1A0)			//统计清零指令（B路）
#define BRAM_A_DEVCLR_CHC	(0x1C0)			//统计清零指令（C路）
#define BRAM_A_DEVCLR_CHD	(0x1E0)			//统计清零指令（D路）

#define BRAM_A_WORKPARA_CHA	(0x200)			//工作参数（A路）
#define BRAM_A_WORKPARA_CHB	(0x600)			//工作参数（B路）
#define BRAM_A_WORKPARA_CHC	(0xA00)			//工作参数（C路）
#define BRAM_A_WORKPARA_CHD	(0xE00)			//工作参数（D路）

#define BRAM_B_NORMAL_CTRL	(0x000)			//下发普通数据状态标志
#define BRAM_B_TIMESET_CHA	(0x100)			//时间设置与调整（A路）
#define BRAM_B_TIMESET_CHB	(0x140)			//时间设置与调整（B路）
#define BRAM_B_TIMESET_CHC	(0x180)			//时间设置与调整（C路）
#define BRAM_B_TIMESET_CHD	(0x1c0)			//时间设置与调整（D路）

#define BRAM_B_RECVPARA_CHA	(0x200)			//接收参数配置（A路）
#define BRAM_B_RECVPARA_CHB	(0x600)			//接收参数配置（B路）
#define BRAM_B_RECVPARA_CHC	(0xA00)			//接收参数配置（C路）
#define BRAM_B_RECVPARA_CHD	(0xE00)			//接收参数配置（D路）

#define BRAM_C_FAST_STATUS	(0x000)			//回传快速数据状态标志
#define BRAM_C_TIME_STATUS	(0x100)			//时间上报
#define BRAM_C_RECVPARA_CHA	(0x200)			//接收消息（A路）
#define BRAM_C_RECVPARA_CHB	(0xE00)			//接收消息（B路）
#define BRAM_C_RECVPARA_CHC	(0x1A00)		//接收消息（C路）
#define BRAM_C_RECVPARA_CHD	(0x2600)		//接收消息（D路）

#define BRAM_D_NORMAL_STATUS (0x000)		//回传普通数据状态标志
#define BRAM_D_TIME_STATUS	(0x80)			//设备控制应答
#define BRAM_D_INFO_CHA		(0x100)			//消息统计上报（A路）
#define BRAM_D_INFO_CHB		(0x140)			//消息统计上报（B路）
#define BRAM_D_INFO_CHC		(0x180)			//消息统计上报（C路）
#define BRAM_D_INFO_CHD		(0x1C0)			//消息统计上报（D路）
#define BRAM_D_WORKPARA_STATUS	(0x200)		//工作参数应答
#define BRAM_D_DEV_STATUS	(0x200)			//频点功率指示

#define BRAM_UDP2FIBRE_BASE    	    (0x46000000)    //写入光纤传输数据总长度
#define BRAM_FIBRE2UDP_BASE    	    (0x46020000)    //读出光纤传输数据总长度


#endif

#include "ddr.h"

/***************************************************************
 * 函数名： ddrChannalWrite
 * 输入：offset:偏移
 * 		tableNum:表号
 * 		value:写入值
 * 输出：无
 * 返回值：无
 * 描述：发射端信道交织表写入DDR
 ***************************************************************/
void ddrChannalWrite(unsigned int offset,unsigned int tableNum, unsigned int value)
{
	*((unsigned int *)(CHANNAL_TABLE_BASE + tableNum * CHANNAL_TABLE_OFFSET + offset)) = value;
}

/***************************************************************
 * 函数名： ddrChannalWrite
 * 输入：offset:偏移
 * 		tableNum:表号
 * 		value:写入值
 * 输出：无
 * 返回值：无
 * 描述：接收端信道解交织表写入DDR
 ***************************************************************/
void deDdrChannalWrite(unsigned int offset,unsigned int tableNum, unsigned int value)
{
	*((unsigned int *)(CHANNAL_TABLE_BASE_DE + tableNum * CHANNAL_TABLE_OFFSET + offset)) = value;
}

/***************************************************************
 * 函数名： ddrTurBoWrite
 * 输入：tableNum:表号
 * 		value:写入值
 * 输出：无
 * 返回值：无
 * 描述：发射端TurBo码内交织表写入DDR
 ***************************************************************/
void ddrTurBoWrite(unsigned int offset,unsigned int tableNum, unsigned int value)
{
	*((unsigned int *)(TURBO_TABLE_BASE + tableNum * TURBO_TABLE_OFFSET + offset)) = value;
}

/***************************************************************
 * 函数名： ddrTurBoWrite
 * 输入：tableNum:表号
 * 		value:写入值
 * 输出：无
 * 返回值：无
 * 描述：发射端TurBo码内解交织表写入DDR
 ***************************************************************/
void deDdrTurBoWrite(unsigned int offset,unsigned int tableNum, unsigned int value)
{
	*((unsigned int *)(TURBO_TABLE_BASE_DE + tableNum * TURBO_TABLE_OFFSET + offset)) = value;
}

/***************************************************************
 * 函数名： ddrCTCWrite
 * 输入：tableNum:表号
 * 		value:写入值
 * 输出：无
 * 返回值：无
 * 描述：发射端CTC码内交织表写入DDR
 ***************************************************************/
void ddrCTCWrite(unsigned int offset,unsigned int tableNum, unsigned int value)
{
	*((unsigned int *)(CTC_TABLE_BASE + tableNum * CTC_TABLE_OFFSET + offset)) = value;
}
/***************************************************************
 * 函数名： ddrCTCWrite
 * 输入：tableNum:表号
 * 		value:写入值
 * 输出：无
 * 返回值：无
 * 描述：发射端CTC码内解交织表写入DDR
 ***************************************************************/
void deDdrCTCWrite(unsigned int offset,unsigned int tableNum, unsigned int value)
{
	*((unsigned int *)(CTC_TABLE_BASE_DE + tableNum * CTC_TABLE_OFFSET + offset)) = value;
}

/***************************************************************
 * 函数名： ddrRecvHOPFreqWrite
 * 输入：tableNum:表号
 * 		value:写入值
 * 输出：无
 * 返回值：无
 * 描述：接收端本地同步跳频信号参数写入DDR
 ***************************************************************/
void ddrRecvHOPFreqWrite(unsigned int offset,unsigned int tableNum, unsigned int value)
{
	*((unsigned int *)(RECV_HOP_FREQ_BASE + tableNum * HOP_FREQ_OFFSET + offset)) = value;
}

/***************************************************************
 * 函数名： ddrRecvPILOTFreqWrite
 * 输入：tableNum:表号
 * 		value:写入值
 * 输出：无
 * 返回值：无
 * 描述：接收端本地导频信号参数写入DDR
 ***************************************************************/
void ddrRecvPILOTFreqWrite(unsigned int offset,unsigned int tableNum, unsigned int value)
{
	*((unsigned int *)(RECV_PILOT_FREQ_BASE + tableNum * PILOT_FREQ_OFFSET + offset)) = value;
}





#if 0
/***************************************************************
 * 函数名： setSlotTable
 * 输入：tableNum-
 * 输出：无
 * 返回值：从DDR对应地址取出的数据
 * 描述：发射端信道交织表读取DDR
 ***************************************************************/
unsigned int ddrSendChannalRead(unsigned int tableNum)
{
	unsigned int value;
	vulue = 
}
#endif

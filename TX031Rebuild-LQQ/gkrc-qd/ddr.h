#ifndef _DDR_H_
#define _DDR_H_

#define CHANNAL_TABLE_BASE			(0x3D000000)	/* 信道交织表 */
#define CHANNAL_TABLE_BASE_DE		(0x3D17D000)	/* 信道解交织表 */
#define TURBO_TABLE_BASE			(0x3D2FA000)	/* TurBo码内交织表 */
#define TURBO_TABLE_BASE_DE			(0x3D30E000)	/* TurBo码内解交织表 */
#define CTC_TABLE_BASE				(0x3D322000)	/* CTC码内交织表 */
#define CTC_TABLE_BASE_DE			(0x3D32E400)	/* CTC码内交解织表 */

#define RECV_HOP_FREQ_BASE				(0x3D33A800)	/* 接收端本地同步跳频信号参数 */
#define RECV_PILOT_FREQ_BASE			(0x3D352800)	/* 接收端本地导频信号参数*/

#define CHANNAL_TABLE_OFFSET			0x1FC00
#define TURBO_TABLE_OFFSET				0x4000
#define CTC_TABLE_OFFSET				0x1c00
#define HOP_FREQ_OFFSET					0x1800
#define PILOT_FREQ_OFFSET				0x800

#define CHANNAL_TABLE_LEN				32512
#define TURBO_TABLE_LEN					4096
#define CTC_TABLE_LEN					1792
#define HOP_FREQ_LEN					1536
#define PILOT_FREQ_LEN					512

/***************************************************************
 * 函数名： ddrChannalWrite
 * 输入：offset:偏移
 * 		tableNum:表号
 * 		value:写入值
 * 输出：无
 * 返回值：无
 * 描述：信道交织表写入DDR
 ***************************************************************/
void ddrChannalWrite(unsigned int offset,unsigned int tableNum, unsigned int value);


/***************************************************************
 * 函数名： deDdrChannalWrite
 * 输入：offset:偏移
 * 		tableNum:表号
 * 		value:写入值
 * 输出：无
 * 返回值：无
 * 描述：信道解交织表写入DDR
 ***************************************************************/
void deDdrChannalWrite(unsigned int offset,unsigned int tableNum, unsigned int value);

/***************************************************************
 * 函数名： ddrTurBoWrite
 * 输入：tableNum:表号
 * 		value:写入值
 * 输出：无
 * 返回值：无
 * 描述：TurBo码内交织表写入DDR
 ***************************************************************/
void ddrTurBoWrite(unsigned int offset,unsigned int tableNum, unsigned int value);

/***************************************************************
 * 函数名： ddrTurBoWrite
 * 输入：tableNum:表号
 * 		value:写入值
 * 输出：无
 * 返回值：无
 * 描述：TurBo码内解交织表写入DDR
 ***************************************************************/
void deDdrTurBoWrite(unsigned int offset,unsigned int tableNum, unsigned int value);

/***************************************************************
 * 函数名： ddrCTCWrite
 * 输入：tableNum:表号
 * 		value:写入值
 * 输出：无
 * 返回值：无
 * 描述：CTC码内交织表写入DDR
 ***************************************************************/
void ddrCTCWrite(unsigned int offset,unsigned int tableNum, unsigned int value);

/***************************************************************
 * 函数名： ddrCTCWrite
 * 输入：tableNum:表号
 * 		value:写入值
 * 输出：无
 * 返回值：无
 * 描述：CTC码内解交织表写入DDR
 ***************************************************************/
void deDdrCTCWrite(unsigned int offset,unsigned int tableNum, unsigned int value);

/***************************************************************
 * 函数名： ddrRecvHOPFreqWrite
 * 输入：tableNum:表号
 * 		value:写入值
 * 输出：无
 * 返回值：无
 * 描述：接收端本地同步跳频信号参数写入DDR
 ***************************************************************/
void ddrRecvHOPFreqWrite(unsigned int offset,unsigned int tableNum, unsigned int value);

/***************************************************************
 * 函数名： ddrRecvPILOTFreqWrite
 * 输入：tableNum:表号
 * 		value:写入值
 * 输出：无
 * 返回值：无
 * 描述：接收端本地导频信号参数写入DDR
 ***************************************************************/
void ddrRecvPILOTFreqWrite(unsigned int offset,unsigned int tableNum, unsigned int value);





#endif

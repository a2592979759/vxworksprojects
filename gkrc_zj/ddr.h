#ifndef _DDR_H_
#define _DDR_H_

#define CHANNAL_TABLE_BASE					(0x3D000000)			/* 信道交织表 */
#define CHANNAL_TABLE_BASE_DE				(0x3D17D000)			/* 信道解交织表 */
#define CHANNAL_TABLE_BASE1					(0x3D35A800)			/* 信道交织表1 */
#define CHANNAL_TABLE_BASE_DE1				(0x3D3D9800)			/* 信道解交织表1 */
#define CHANNAL_TABLE_BASE2					(0x3D478800)			/* 信道交织表2 */
#define CHANNAL_TABLE_BASE_DE2				(0x3D498400)			/* 信道解交织表2 */
#define CHANNAL_TABLE_BASE_SPEED_14			(0x3D4DB400)			/*信道交织表14档 */
#define CHANNAL_TABLE_BASE_DE_SPEED_14		(0x3D4FB000)			/*信道解交织表14档 */


#define TURBO_TABLE_BASE					(0x3D2FA000)			/* TurBo码内交织表 */
#define TURBO_TABLE_BASE_DE					(0x3D30E000)			/* TurBo码内解交织表 */
#define TURBO_TABLE_BASE1					(0x3D458800)			/* TurBo1码内交织表 */
#define TURBO_TABLE_BASE_DE1				(0x3D468800)			/* TurBo1码内解交织表 */



#define CTC_TABLE_BASE						(0x3D322000)			/* CTC码内交织表 */
#define CTC_TABLE_BASE_DE					(0x3D32E400)			/* CTC码内交解织表 */
#define CTC_TABLE_BASE1						(0x3D4B8000)			/* CTC码内交织表1 */
#define CTC_TABLE_BASE_DE1					(0x3D4B9C00)			/* CTC码内交解织表 1*/
#define CTC_TABLE_BASE_SPEED_14				(0x3D51AC00)			/* CTC码内交织表14档 */
#define CTC_TABLE_BASE_DE_SPEED_14			(0x3D51C800)			/* CTC码内交解织表 14档*/


#define RECV_HOP_FREQ_BASE					(0x3D33A800)			/* 接收端本地同步跳频信号参数 */
#define RECV_PILOT_FREQ_BASE				(0x3D352800)			/* 接收端本地导频信号参数*/

#define CHANNAL_TABLE_OFFSET				0x1FC00
#define TURBO_TABLE_OFFSET					0x4000
#define CTC_TABLE_OFFSET					0x1c00
#define HOP_FREQ_OFFSET						0x1800
#define PILOT_FREQ_OFFSET					0x800

#define CHANNAL_TABLE_LEN					64544
#define TURBO_TABLE_LEN						4096
#define CTC_TABLE_LEN						1792
#define HOP_FREQ_LEN						1536
#define PILOT_FREQ_LEN						512

/*为了适配多种文件的格式，采用两个类型的函数指针。为避免出现其他文件格式，导致出现兼容性问题，故在此不合并同类型*/
void ddrChannalWrite(unsigned int offset,unsigned int tableNum, unsigned int value);
void ddrChannalWrite1(unsigned int offset,unsigned int tableNum, unsigned short value);
void ddrChannalWrite2(unsigned int offset,unsigned int tableNum, unsigned int value);
void ddrChannalWrite3(unsigned int offset,unsigned int tableNum, unsigned int value);
void ddrChannalWrite_speed_14(unsigned int offset,unsigned int tableNum, unsigned int value);
void deDdrChannalWrite(unsigned int offset,unsigned int tableNum, unsigned int value);
void deDdrChannalWrite1(unsigned int offset,unsigned int tableNum, unsigned short value);
void deDdrChannalWrite2(unsigned int offset,unsigned int tableNum, unsigned int value);
void deDdrChannalWrite3(unsigned int offset,unsigned int tableNum, unsigned int value);
void deDdrChannalWrite_speed_14(unsigned int offset,unsigned int tableNum, unsigned int value);
void ddrTurBoWrite(unsigned int offset,unsigned int tableNum, unsigned int value);
void ddrTurBoWrite1(unsigned int offset,unsigned int tableNum, unsigned int value);
void ddrTurBoWrite2(unsigned int offset,unsigned int tableNum, unsigned int value);
void deDdrTurBoWrite(unsigned int offset,unsigned int tableNum, unsigned int value);
void deDdrTurBoWrite1(unsigned int offset,unsigned int tableNum, unsigned int value);
void deDdrTurBoWrite2(unsigned int offset,unsigned int tableNum, unsigned int value);
void ddrCTCWrite(unsigned int offset,unsigned int tableNum, unsigned int value);
void ddrCTCWrite1(unsigned int offset,unsigned int tableNum, unsigned int value);
void ddrCTCWrite_speed_14(unsigned int offset,unsigned int tableNum, unsigned int value);
void deDdrCTCWrite(unsigned int offset,unsigned int tableNum, unsigned int value);
void deDdrCTCWrite1(unsigned int offset,unsigned int tableNum, unsigned int value);
void deDdrCTCWrite_speed_14(unsigned int offset,unsigned int tableNum, unsigned int value);
void ddrRecvHOPFreqWrite(unsigned int offset,unsigned int tableNum, unsigned int value);
void ddrRecvPILOTFreqWrite(unsigned int offset,unsigned int tableNum, unsigned int value);

#endif

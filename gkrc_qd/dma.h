#ifndef _DMA_H_
#define _DMA_H_
#include <vxWorks.h>

#define DMA0_BASE_ADDR (0x40400000)
#define DMA1_BASE_ADDR (0x40410000)
#define DMA2_BASE_ADDR (0x40420000)
#define DMA3_BASE_ADDR (0x40430000)
//SG mode
#if SG_MODE

	#define MM2S_DMACR		0x00000000
	#define MM2S_DMAsR		0x00000004
	#define MM2S_CURDESC	0x00000008
	#define MM2S_TAILDESC	0x00000010
	#define SG_CTL			0x0000002C
	#define S2MM_DMACR		0x00000030
	#define S2MM_DMASR		0x00000034
	#define S2MM_CURDESC	0x00000038
	#define S2MM_TAILDESC	0x00000040

#else

	#define MM2S_DMACR		0x00000000
	#define MM2S_DMASR		0x00000004
	#define MM2S_SA			0x00000018
	#define MM2S_LENGTH		0x00000028
	#define S2MM_DMACR		0x00000030
	#define S2MM_DMASR		0x00000034
	#define S2MM_DA			0x00000048
	#define S2MM_LENGTH		0x00000058

#endif

#define XAXIDMA_CR_RUNSTOP_MASK	0x00000001 /**< Start/stop DMA channel */
#define XAXIDMA_CR_RESET_MASK	0x00000004 /**< Reset DMA engine */
#define XAXIDMA_CR_KEYHOLE_MASK	0x00000008 /**< Keyhole feature */
#define XAXIDMA_CR_CYCLIC_MASK	0x00000010 /**< Cyclic Mode */
#define XAXIDMA_CR_IOC_IRQ_MASK 0x00001000 /**< Irq En */

#define XAXIDMA_HALTED_MASK		0x00000001  /**< DMA channel halted */
#define XAXIDMA_IDLE_MASK		0x00000002  /**< DMA channel idle */
#define XAXIDMA_ERR_INTERNAL_MASK	0x00000010  /**< Datamover internal
						      *  err */
#define XAXIDMA_ERR_SLAVE_MASK		0x00000020  /**< Datamover slave err */
#define XAXIDMA_ERR_DECODE_MASK		0x00000040  /**< Datamover decode
						      *  err */
#define XAXIDMA_ERR_SG_INT_MASK		0x00000100  /**< SG internal err */
#define XAXIDMA_ERR_SG_SLV_MASK		0x00000200  /**< SG slave err */
#define XAXIDMA_ERR_SG_DEC_MASK		0x00000400  /**< SG decode err */
#define XAXIDMA_ERR_ALL_MASK		0x00000770  /**< All errors */

/* DMA channel interrupt id */
#define DMA0_SEND_INTERRUPT_NUMBER 57
#define DMA1_SEND_INTERRUPT_NUMBER 59
#define DMA2_SEND_INTERRUPT_NUMBER 
#define DMA3_SEND_INTERRUPT_NUMBER 
#define DMA0_RECV_INTERRUPT_NUMBER

/*
 * 函数名：DmaReset
 * 功     能：dma复位函数
 * 输入参数：无
 * 返回参数：无
 */
void DmaReset();

/*
 * 函数名：DmaInit
 * 功     能：dma初始化函数
 * 输入参数：无
 * 返回参数：无
 */
void DmaInit();
/*
 * 函数名：DmaIntInit
 * 功     能：dma中断初始化
 * 输入参数：无
 * 返回参数：无
 */
void DmaIntInit();
/*
 * 函数名：DmaSend
 * 功     能：dma发送
 * 输入参数：addr	发送数据地址
 * 			len		发送字节长度
 * 返回参数：无
 */
STATUS DmaSend(char *p, unsigned int len);
/*
 * 函数名：DmaSendData
 * 功     能：DMA发送
 * 输入参数：  BASE_ADDR	发送数据地址
 * 			 p			数据缓冲区指针
 * 			 len		发送字节长度
 * 返回参数：无
 */
STATUS DmaSendSelect(unsigned int BASE_ADDR, char* p, unsigned int len);

/*
 * 函数名：DmaRecv
 * 功     能：dma接收
 * 输入参数：len		最大接收字节长度
 * 返回参数：无
 */
void DmaRecv(unsigned int len);

/*
 * 函数名：DmaGet
 * 功     能：dma接收数据获取
 * 输入参数：*data	接收数据缓存地址
 * 			*len	接收字节长度
 * 返回参数：无
 */
STATUS DmaGet(char *data, int *len);
#endif

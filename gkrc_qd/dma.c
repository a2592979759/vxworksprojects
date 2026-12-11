#include "dma.h"
#include <vxWorks.h>
#include <taskLib.h>
#include <stdio.h>
#include <iv.h>
#include <drv/timer/timerDev.h>
#include <semLib.h>
#include <intLib.h>
#include <cachelib.h>
#include <string.h>
#include "common_allfile.h"
/* DMA Recv Sem*/
static SEM_ID semDmaRecv0;

/* DMA Send Sem*/
static SEM_ID semDmaSend0;
static SEM_ID semDmaSend1;
//static SEM_ID semDmaSend2;
//static SEM_ID semDmaSend3;

/*
 * 函数名：XAxiDma_WriteReg
 * 功     能：dma寄存器写函数
 * 输入参数：offset		偏移地址
 * 			value		写入值
 * 返回参数：无
 */
static void XAxiDma_WriteReg(unsigned int offset, unsigned int value)
{
	*(unsigned int *)(DMA0_BASE_ADDR + offset) = value;
}

static void Dma_WriteReg(unsigned int DMA_BASE_ADDR, unsigned int offset, unsigned int value)
{
	*(unsigned int *)(DMA_BASE_ADDR + offset) = value;
}

/*
 * 函数名：XAxiDma_ReadReg
 * 功     能：dma寄存器读函数
 * 输入参数：offset		偏移地址
 * 返回参数：返回读取的寄存器值
 */
static unsigned int XAxiDma_ReadReg(unsigned int offset)
{
	unsigned int value;
	value = *(unsigned int *)(DMA0_BASE_ADDR + offset);
	return value;
}

static unsigned int Dma_ReadReg(unsigned int DMA_BASE_ADDR, unsigned int offset)
{
	unsigned int value;
	value = *(unsigned int *)(DMA_BASE_ADDR + offset);
	return value;
}

/*
 * 函数名：DmaReset
 * 功     能：dma复位函数
 * 输入参数：无
 * 返回参数：无
 */
void DmaReset()
{
	/* DMA MM2S Reset */
	
	Dma_WriteReg(DMA0_BASE_ADDR,MM2S_DMACR, XAXIDMA_CR_RESET_MASK);
	while(Dma_ReadReg(DMA0_BASE_ADDR,MM2S_DMACR) & XAXIDMA_CR_RESET_MASK);
	
//	Dma_WriteReg(DMA0_BASE_ADDR,S2MM_DMACR, XAXIDMA_CR_RESET_MASK);
//	while(Dma_ReadReg(DMA1_BASE_ADDR,MM2S_DMACR) & XAXIDMA_CR_RESET_MASK);
//	
//	Dma_WriteReg(DMA2_BASE_ADDR,MM2S_DMACR, XAXIDMA_CR_RESET_MASK);
//	while(Dma_ReadReg(DMA2_BASE_ADDR,MM2S_DMACR) & XAXIDMA_CR_RESET_MASK);
//	
//	Dma_WriteReg(DMA3_BASE_ADDR,MM2S_DMACR, XAXIDMA_CR_RESET_MASK);
//	while(Dma_ReadReg(DMA3_BASE_ADDR,MM2S_DMACR) & XAXIDMA_CR_RESET_MASK);
}

/*
 * 函数名：DmaInit
 * 功     能：dma初始化函数
 * 输入参数：无
 * 返回参数：无
 */
void DmaInit()
{
	DmaReset();
	
	semDmaRecv0 = semBCreate (SEM_Q_FIFO, SEM_EMPTY);
	
	semDmaSend0 = semBCreate (SEM_Q_FIFO, SEM_EMPTY);
//	semDmaSend1 = semBCreate (SEM_Q_FIFO, SEM_EMPTY);
//	semDmaSend2 = semBCreate (SEM_Q_FIFO, SEM_EMPTY);
//	semDmaSend3 = semBCreate (SEM_Q_FIFO, SEM_EMPTY);
}

/*
 * 函数名：intr_isr_dma_recv
 * 功     能：dma接收中断函数
 * 输入参数：无
 * 返回参数：无
 */
int recv_cnt0 = 0;
void intr_isr_dma0_recv()
{
	Dma_WriteReg(DMA0_BASE_ADDR,S2MM_DMASR, XAXIDMA_CR_IOC_IRQ_MASK);
	recv_cnt0++;
	semGive(semDmaRecv0);
}

/*
 * 函数名：intr_isr_dma0_send
 * 功     能：dma发送中断函数
 * 输入参数：无
 * 返回参数：无
 */
int send_cnt0 = 0;
void intr_isr_dma0_send()
{
	Dma_WriteReg(DMA0_BASE_ADDR,MM2S_DMASR, XAXIDMA_CR_IOC_IRQ_MASK);
	send_cnt0++;
	semGive(semDmaSend0);
}

int send_cnt1 = 0;
//void intr_isr_dma1_send()
//{
//	Dma_WriteReg(DMA1_BASE_ADDR,MM2S_DMASR, XAXIDMA_CR_IOC_IRQ_MASK);
//	send_cnt1++;
//	semGive(semDmaSend1);
//}

//int send_cnt2 = 0;
//void intr_isr_dma2_send()
//{
//	Dma_WriteReg(DMA2_BASE_ADDR,MM2S_DMASR, XAXIDMA_CR_IOC_IRQ_MASK);
//	send_cnt2++;
//	semGive(semDmaSend2);
//}
//
//int send_cnt3 = 0;
//void intr_isr_dma3_send()
//{
//	Dma_WriteReg(DMA3_BASE_ADDR,MM2S_DMASR, XAXIDMA_CR_IOC_IRQ_MASK);
//	send_cnt3++;
//	semGive(semDmaSend3);
//}

/*
 * 函数名：DmaIntInit
 * 功     能：dma中断初始化
 * 输入参数：无
 * 返回参数：无
 */
void DmaIntInit()
{
	/* MM2S interrupt */
	
	intConnect((VOIDFUNCPTR *)IVEC_TO_INUM(DMA0_SEND_INTERRUPT_NUMBER),intr_isr_dma0_send,0);
	intEnable(IVEC_TO_INUM(DMA0_SEND_INTERRUPT_NUMBER));
	
//	intConnect((VOIDFUNCPTR *)IVEC_TO_INUM(DMA1_SEND_INTERRUPT_NUMBER),intr_isr_dma1_send,0);
//	intEnable(IVEC_TO_INUM(DMA1_SEND_INTERRUPT_NUMBER));
//	
//	intConnect((VOIDFUNCPTR *)IVEC_TO_INUM(DMA2_SEND_INTERRUPT_NUMBER),intr_isr_dma2_send,0);
//	intEnable(IVEC_TO_INUM(DMA2_SEND_INTERRUPT_NUMBER));
//	
//	intConnect((VOIDFUNCPTR *)IVEC_TO_INUM(DMA3_SEND_INTERRUPT_NUMBER),intr_isr_dma3_send,0);
//	intEnable(IVEC_TO_INUM(DMA3_SEND_INTERRUPT_NUMBER));
}

/*
 * 函数名：DmaSend
 * 功     能：dma发送
 * 输入参数：addr	发送数据地址
 * 			len		发送字节长度
 * 返回参数：无
 */
STATUS DmaSend(char* p, unsigned int len)
{
	STATUS status;
	if(!(XAxiDma_ReadReg(MM2S_DMASR) & XAXIDMA_HALTED_MASK))
	{
		if(!(XAxiDma_ReadReg(MM2S_DMASR) & XAXIDMA_IDLE_MASK))
		{
			printf("DMA0 Send Busy\n");
			DmaReset();
		}
	}
	
	memcpy((void *)0x38000000,(void *)p,len);
	
	cacheFlush(DATA_CACHE,(void *)0x38000000,len);
	XAxiDma_WriteReg(MM2S_SA, 0x38000000);
	XAxiDma_WriteReg(MM2S_DMACR, XAxiDma_ReadReg(MM2S_DMACR) | XAXIDMA_CR_RUNSTOP_MASK | XAXIDMA_CR_IOC_IRQ_MASK);
	XAxiDma_WriteReg(MM2S_LENGTH, len);
	status = semTake (semDmaSend0, sysClkRateGet()*20);
	return status;
}

/*
 * 函数名：DmaSendData
 * 功     能：DMA发送
 * 输入参数：  	BASE_ADDR	发送数据地址
 * 			p			数据缓冲区指针
 * 		    len			发送字节长度
 * 返回参数：无
 */
STATUS DmaSendSelect(unsigned int BASE_ADDR, char* p, unsigned int len)
{
	STATUS status;
	if(!(Dma_ReadReg(BASE_ADDR,MM2S_DMASR) & XAXIDMA_HALTED_MASK))
	{
		if(!(Dma_ReadReg(BASE_ADDR,MM2S_DMASR) & XAXIDMA_IDLE_MASK))
		{
			printf("DMA Send Busy\n");
			DmaReset();
		}
	}
	
	memcpy((void *)0x38000000,(void *)p,len);
	cacheFlush(DATA_CACHE,(void *)0x38000000,len);
	Dma_WriteReg(BASE_ADDR,MM2S_SA, 0x38000000);
	Dma_WriteReg(BASE_ADDR,MM2S_DMACR, Dma_ReadReg(BASE_ADDR,MM2S_DMACR) | XAXIDMA_CR_RUNSTOP_MASK | XAXIDMA_CR_IOC_IRQ_MASK);
	Dma_WriteReg(BASE_ADDR,MM2S_LENGTH, len);
	
//	if(BASE_ADDR == DMA0_BASE_ADDR)
		status = semTake (semDmaSend0, sysClkRateGet()*20);
//	else if(BASE_ADDR == DMA1_BASE_ADDR)
//		status = semTake (semDmaSend1, sysClkRateGet()*20);
//	else if(BASE_ADDR == DMA2_BASE_ADDR)
//		status = semTake (semDmaSend2, sysClkRateGet()*20);
//	else if(BASE_ADDR == DMA3_BASE_ADDR)
//		status = semTake (semDmaSend3, sysClkRateGet()*20);
//	else
//		printf("DMA Base Address Input Error\n");
	
	return status;
}

/*
 * 函数名：DmaRecv
 * 功     能：dma接收
 * 输入参数：len		最大接收字节长度
 * 返回参数：无
 */
void DmaRecv(unsigned int len)
{
	semTake (semDmaRecv0, 0);
	semTake (semDmaRecv0, 0);
	semTake (semDmaRecv0, 0);
	if(!(XAxiDma_ReadReg(S2MM_DMASR) & XAXIDMA_HALTED_MASK))
	{
		if(!(XAxiDma_ReadReg(S2MM_DMASR) & XAXIDMA_IDLE_MASK))
		{
			logMsg("dma1 recv busy\n",0,1,2,3,4,5);
			return;
		}
	}
	memset((void *)0x3C000000,0x55,len);
	cacheFlush(DATA_CACHE,(void *)0x3C000000,len);
	XAxiDma_WriteReg(S2MM_DA, 0x3C000000);
	XAxiDma_WriteReg(S2MM_DMACR, XAxiDma_ReadReg(S2MM_DMACR) | XAXIDMA_CR_RUNSTOP_MASK | XAXIDMA_CR_IOC_IRQ_MASK);
	XAxiDma_WriteReg(S2MM_LENGTH, len);
}

int dmaCount = 0;

/*
 * 函数名：DmaGet
 * 功     能：dma接收数据获取
 * 输入参数：*data	接收数据缓存地址
 * 			*len	接收字节长度
 * 返回参数：无
 */
STATUS DmaGet(char *data, int *len)
{
	STATUS status;
	int dma1_len = 0;
	status = semTake (semDmaRecv0, sysClkRateGet()*2);    /* wait for event *///等待PL dma发送中断，将数据拷贝到data中
	dmaCount++;
	if(status == ERROR)
		return ERROR;
	dma1_len = XAxiDma_ReadReg(S2MM_LENGTH);
    cacheInvalidate(DATA_CACHE,(void *)0x3C000000,dma1_len);
    memcpy(data, (void *)0x3C000000,dma1_len);
    *len = dma1_len;
    return OK;
}

#ifndef _UARTLITE_H_
#define _UARTLITE_H_



#include "globals.h"



#define XPAR_UARTLITE_DEVICE_ID 0U
#define XPAR_UARTLITE_BASEADDR 0x40000000U
#define XPAR_UARTLITE_HIGHADDR 0x4000FFFFU
#define XPAR_UARTLITE_BAUDRATE 9600U
#define XPAR_UARTLITE_USE_PARITY 0U
#define XPAR_UARTLITE_ODD_PARITY 0U
#define XPAR_UARTLITE_DATA_BITS 8U

#define XUL_RX_FIFO_OFFSET		0	/* receive FIFO, read only */
#define XUL_TX_FIFO_OFFSET		4	/* transmit FIFO, write only */
#define XUL_STATUS_REG_OFFSET		8	/* status register, read only */
#define XUL_CONTROL_REG_OFFSET		12	/* control reg, write only */

/*Control Register bit positions*/

#define XUL_CR_ENABLE_INTR		0x10	/* enable interrupt */
#define XUL_CR_FIFO_RX_RESET		0x02	/* reset receive FIFO */
#define XUL_CR_FIFO_TX_RESET		0x01	/* reset transmit FIFO */

/*Status Register bit positions*/

#define XUL_SR_PARITY_ERROR		0x80
#define XUL_SR_FRAMING_ERROR		0x40
#define XUL_SR_OVERRUN_ERROR		0x20
#define XUL_SR_INTR_ENABLED		0x10	/* interrupt enabled */
#define XUL_SR_TX_FIFO_FULL		0x08	/* transmit FIFO full */
#define XUL_SR_TX_FIFO_EMPTY		0x04	/* transmit FIFO empty */
#define XUL_SR_RX_FIFO_FULL		0x02	/* receive FIFO full */
#define XUL_SR_RX_FIFO_VALID_DATA	0x01	/* data in receive FIFO */

//static void Xil_Out32( unsigned int* Addr, unsigned int Value);
//
//static  unsigned int Xil_In32( unsigned int* Addr);

int XUartLite_Initialize(unsigned int offset);

int XUartLite_SelfTest(unsigned int offset);

unsigned int XUartLite_Send(unsigned char* DataBufferPtr,
				unsigned int NumBytes,unsigned int offset);

unsigned int XUartLite_Recv(unsigned char *DataBufferPtr,
				unsigned int NumBytes,unsigned int offset);
#endif 

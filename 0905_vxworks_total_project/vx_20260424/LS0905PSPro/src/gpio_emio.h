#ifndef _GPIO_EMIO_H_
#define _GPIO_EMIO_H_
#include "main.h"
#include "fmql_gpio.h"



extern FGpioPs_T Gpio; //Bank C 包含EMIO0~31



#define EMIO0_SENDMSG			FMSH_BIT0		//EMIO0
#define EMIO1_SENDTIME			FMSH_BIT1		//EMIO1
#define EMIO2_SYNCSTATUS		FMSH_BIT2		//PS给PL内外同步指示，1:外同步  	0:内同步
#define EMIO3_TIMEBASE			FMSH_BIT3		//PS给PL时基站身份，    1:时基     	0:非时基
#define EMIO4_R_T_STATUS		FMSH_BIT4		//初始化ADC时为0，初始化完成后为1
#define EMIO5_SLOTMODE1			FMSH_BIT5		//时隙模式1，为高电平生效
#define EMIO6_SLOTMODE2			FMSH_BIT6		//时隙模式2


#define VOICE_DA_DATA_SEND		FMSH_BIT8		//话音DA数据通知下发指示 	62
#define VOIDCE_AD_DATA_RECV		FMSH_BIT9		//话音AD数据上报中断，50ms一次(GPIO输入模式)  63 
#define CALCULATE_HANDLE_TIME	FMSH_BIT10		//临时测试使用，用于完全采集数据需要多长时间,PS读完产生一个脉冲信号，PL取上升沿	64

#define EMIO11_NODESTATE		FMSH_BIT11		//节点是否入网  65 
//#define EMIO12_NODEROLE	                FMSH_BIT12		//节点角色	66


void GpioEmioInit(void);
void XGpioPs_WritePin(FGpioPs_T *gpios, enum gpio_num gpioX, int value);
int XGpioPs_ReadPin(FGpioPs_T *gpios, enum gpio_num gpioX);

#endif

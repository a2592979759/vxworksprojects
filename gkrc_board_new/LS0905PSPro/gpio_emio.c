#include "gpio_emio.h"
#include "main.h"

//复旦微

#define reworks 1
FGpioPs_T Gpio; //Bank C 包含EMIO0~31


void GpioEmioInit(void)
{
	

	init_gpio(&Gpio, EMIO0_SENDMSG, BANK_C, Gpio_output);
	init_gpio(&Gpio, EMIO1_SENDTIME, BANK_C, Gpio_output);
	init_gpio(&Gpio, EMIO2_SYNCSTATUS, BANK_C, Gpio_output);
	init_gpio(&Gpio, EMIO3_TIMEBASE, BANK_C, Gpio_output);
	init_gpio(&Gpio, EMIO4_R_T_STATUS, BANK_C, Gpio_output);
	init_gpio(&Gpio, EMIO5_SLOTMODE1, BANK_C, Gpio_output);
	init_gpio(&Gpio, EMIO6_SLOTMODE2, BANK_C, Gpio_output);
	
	init_gpio(&Gpio, VOICE_DA_DATA_SEND, BANK_C, Gpio_output);
	init_gpio(&Gpio, VOIDCE_AD_DATA_RECV, BANK_C, Gpio_input);				//是作为一个GPIO输入呢？还是作为一个中断？
	init_gpio(&Gpio, CALCULATE_HANDLE_TIME, BANK_C, Gpio_output);
	//设置默认值
	XGpioPs_WritePin(&Gpio, EMIO0_SENDMSG, 0x0);
	XGpioPs_WritePin(&Gpio, EMIO1_SENDTIME, 0x0);
	XGpioPs_WritePin(&Gpio, EMIO2_SYNCSTATUS, 0x1);//握手后全部拉低
	XGpioPs_WritePin(&Gpio, EMIO3_TIMEBASE, 0x1);
	XGpioPs_WritePin(&Gpio, EMIO4_R_T_STATUS, 0x0);
	XGpioPs_WritePin(&Gpio, EMIO5_SLOTMODE1, 0x0);
	XGpioPs_WritePin(&Gpio, EMIO6_SLOTMODE2, 0x0);
	
	XGpioPs_WritePin(&Gpio, VOICE_DA_DATA_SEND, 0x0);
	XGpioPs_WritePin(&Gpio, CALCULATE_HANDLE_TIME, 0x0);
//	clear_gpio(&Gpio, GPIO3);//EMIO3拉低
//	clear_gpio(&GPIOC, GPIO4);//EMIO4拉低
//	clear_gpio(&GPIOC, GPIO5);//EMIO5拉低
//	clear_gpio(&GPIOC, GPIO6);//EMIO6拉低      默认正式
}

//此函数重写，为了适配赛灵思、复旦微的接口
void XGpioPs_WritePin(FGpioPs_T *gpios, enum gpio_num gpioX, int value)
{
	if(value == 0)
	{
		clear_gpio(gpios, gpioX);
	}
	else
	{
		set_gpio(gpios, gpioX);
	}
}

int XGpioPs_ReadPin(FGpioPs_T *gpios, enum gpio_num gpioX)
{
	return get_gpio(gpios,gpioX);
}



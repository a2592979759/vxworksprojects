#include "fmql_gpio.h"

/*
* The configuration table for devices
*/

FGpioPs_Config FGpioPs_ConfigTable[] =
{
    {
        GPIOPS_BANKA_DEVICE_ID,
        GPIOPS_BANKA_BASEADDR
    },
    {
        GPIOPS_BANKB_DEVICE_ID,
        GPIOPS_BANKB_BASEADDR
    },
    {
        GPIOPS_BANKC_DEVICE_ID,
        GPIOPS_BANKC_BASEADDR
    },
    {
        GPIOPS_BANKD_DEVICE_ID,
        GPIOPS_BANKD_BASEADDR
    }
};

/**
*
* Looks up the device configuration based on the unique device ID. The table
* contains the configuration info for each device in the system.
*
* @param DeviceId contains the ID of the device
*
* @return
*
* A pointer to the configuration structure or NULL if the specified device
* is not in the system.
*
* @note
*
* None.
*
******************************************************************************/
FGpioPs_Config *FGpioPs_LookupConfig(u16 DeviceId)
{
    FGpioPs_Config *CfgPtr = NULL;

    int i;

    for (i = 0; i < GPIOPS_NUM_INSTANCES; i++)
    {
        if (FGpioPs_ConfigTable[i].DeviceId == DeviceId)
        {
            CfgPtr = &FGpioPs_ConfigTable[i];
            break;
        }
    }
    return CfgPtr;
}

void init_gpio(FGpioPs_T *gpios, enum gpio_num gpioX, enum FGpioPs_bank gpio_bankX, enum FGpioPs_direction direction)
{
	FGpioPs_init(gpios, FGpioPs_LookupConfig(gpio_bankX));

	if(direction == Gpio_output)
		FGpioPs_setDirection(gpios, (FGpioPs_getDirection(gpios) | gpioX));
	else if(direction == Gpio_input)
		FGpioPs_setDirection(gpios, FGpioPs_getDirection(gpios) & (~gpioX));
}

void set_gpio(FGpioPs_T *gpios, enum gpio_num gpioX)
{
//    FGpioPs_writeData(gpios, gpioX);
    FGpioPs_writeBit(gpios, Gpio_high, gpioX); 
    return;
}

void clear_gpio(FGpioPs_T *gpios, enum gpio_num gpioX)
{
	FGpioPs_writeBit(gpios, Gpio_low, gpioX); 

	return;
}

int findBitPosition(u32 num)
{
	int pos = 0;
	if(num == 0)return -1;
	while((num & 1) == 0)
	{
		num >>= 1;
		pos++;
	}
	return pos;
}
int get_gpio(FGpioPs_T *gpios, enum gpio_num gpioX)
{
	u32 readback;
	int status;
	u32 tempData;

	readback = FGpioPs_getExtPort(gpios);//获取数据寄存器的地址中的数据  32位
//	logMsg("readback:%d\n", readback, 2, 3, 4, 5, 6);
//	status = readback & gpioX;//(readback >> gpioX) & 0x1
	tempData = findBitPosition(gpioX);//GPIO N 获取该bank中具体要读的比特位
//	logMsg("pos:%d\n", tempData, 2, 3, 4, 5, 6);
	status = (readback >> tempData) & 0x1;
//	logMsg("status:\n", status, 2, 3, 4, 5, 6);
	return status;
}

int get_gpio_bit(FGpioPs_T *gpios, enum FGpioPs_bit gpio_bit)
{
	return FGpioPs_getBit(gpios, gpio_bit);
}

/*
 * 
 * 
 * 
 * .h
 *extern FGpioPs_T Gpio; //Bank C 包含EMIO0~31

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






.c

#define reworks 1
FGpioPs_T Gpio; //Bank C 包含EMIO0~31

void GpioEmioInit(void)
{
	init_gpio(&Gpio, GPIO0, BANK_C, Gpio_output);
	init_gpio(&Gpio, GPIO1, BANK_C, Gpio_output);
	init_gpio(&Gpio, GPIO2, BANK_C, Gpio_output);
	init_gpio(&Gpio, GPIO3, BANK_C, Gpio_output);
	init_gpio(&Gpio, GPIO4, BANK_C, Gpio_output);
	init_gpio(&Gpio, GPIO5, BANK_C, Gpio_output);
	init_gpio(&Gpio, GPIO6, BANK_C, Gpio_output);
	
	init_gpio(&Gpio, GPIO8, BANK_C, Gpio_output);
	init_gpio(&Gpio, GPIO9, BANK_C, Gpio_output);
	init_gpio(&Gpio, GPIO10, BANK_C, Gpio_output);
	init_gpio(&Gpio, GPIO11, BANK_C, Gpio_output);
//	init_gpio(&Gpio, GPIO12, BANK_C, Gpio_output);
	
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

	XGpioPs_WritePin(&Gpio, EMIO11_NODESTATE, 0x0);
//	XGpioPs_WritePin(&Gpio, EMIO12_NODEROLE, 0x0);
	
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

 * 
 * */

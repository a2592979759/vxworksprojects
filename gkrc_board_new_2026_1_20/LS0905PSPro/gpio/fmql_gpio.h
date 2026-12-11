#ifndef _FMQL_GPIO_H_		/* prevent circular inclusions */
#define _FMQL_GPIO_H_		/* by using protection macros */

#ifdef __cplusplus
extern "C" {
#endif

/***************************** Include Files *********************************/
#include "fmsh_gpio_lib.h"
#include "fmsh_common_bitops.h"
/************************** Constant Definitions *****************************/

/**************************** Type Definitions *******************************/
enum gpio_num
{
	GPIO0 = FMSH_BIT0,
	GPIO1 = FMSH_BIT1,
	GPIO2 = FMSH_BIT2,
	GPIO3 = FMSH_BIT3,
	GPIO4 = FMSH_BIT4,
	GPIO5 = FMSH_BIT5,
	GPIO6 = FMSH_BIT6,
	GPIO7 = FMSH_BIT7,
	GPIO8 = FMSH_BIT8,
	GPIO9 = FMSH_BIT9,
	GPIO10 = FMSH_BIT10,
	GPIO11 = FMSH_BIT11,
    GPIO12 = FMSH_BIT12,
	GPIO13 = FMSH_BIT13,
	GPIO14 = FMSH_BIT14,
	GPIO15 = FMSH_BIT15,
	GPIO16 = FMSH_BIT16,
	GPIO17 = FMSH_BIT17,
	GPIO18 = FMSH_BIT18,
	GPIO19 = FMSH_BIT19,
	GPIO20 = FMSH_BIT20,
	GPIO21 = FMSH_BIT21,
	GPIO22 = FMSH_BIT22,
	GPIO23 = FMSH_BIT23,
	GPIO24 = FMSH_BIT24,
    GPIO25 = FMSH_BIT25,   
	GPIO26 = FMSH_BIT26,
	GPIO27 = FMSH_BIT27,
	GPIO28 = FMSH_BIT29,
    GPIO29 = FMSH_BIT29,    
    GPIO30 = FMSH_BIT30,
    GPIO31 = FMSH_BIT31,
};

enum FGpioPs_bank
{
	BANK_A = GPIOPS_BANKA_DEVICE_ID,
	BANK_B = GPIOPS_BANKB_DEVICE_ID,
	BANK_C = GPIOPS_BANKC_DEVICE_ID,
	BANK_D = GPIOPS_BANKD_DEVICE_ID
};
/***************** Macros (Inline Functions) Definitions *********************/  
        
/************************** Variable Definitions *****************************/


/************************** Function Prototypes ******************************/
void init_gpio(FGpioPs_T *gpios, enum gpio_num gpioX, enum FGpioPs_bank gpio_bankX, enum FGpioPs_direction direction);
void set_gpio(FGpioPs_T *gpios, enum gpio_num gpioX);
void clear_gpio(FGpioPs_T *gpios, enum gpio_num gpioX);
int get_gpio(FGpioPs_T *gpios, enum gpio_num gpioX);
int get_gpio_bit(FGpioPs_T *gpios, enum FGpioPs_bit gpio_bit);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* end of protection macro */


#ifndef _GPIO_HANDLE_H_
#define _GPIO_HANDLE_H_
#include "gpio_driver.h"
#define GPIO_NUMBER_54     0
#define GPIO_NUMBER_58     7

typedef enum {
	eGpio_input = 0,
	eGpio_output = 1,
}eInput_output_t;

typedef enum{
	eGpio_output_low  = 0,
	eGpio_output_high = 1,
}eGpio_output_high_low_t;

typedef enum{
	eGpio_input_low  = 0,
	eGpio_input_high = 1,
}eGpio_input_high_low_t;


typedef struct gpio_com_handle{
	void (*gpio_set_mode)(unsigned int  ,unsigned int );
	void (*gpio_set_high_low)(unsigned int ,unsigned int );
	u32 (*gpio_get_high_low)(unsigned int);
}sGpio_com_handle_t;


#define MAX_GPIO_INFO_TABLE_LEN  16
typedef enum{
	eGpio_not_inited = 0,
	eGpio_inited = 1,
}eGpio_is_init_t;

typedef struct gpio_info_table{
	unsigned int gpio_num;
	eGpio_is_init_t eGpio_is_init;
}sGpio_info_table_t;

typedef struct gpio_instances_init{
	
	unsigned int            gpio_instances_num;
	void (*gpio_driver_init)();
	void (*gpio_istances_init)();
	sGpio_info_table_t *gpio_info_table;
	
}sGpio_instances_init_t;


extern sGpio_com_handle_t g_sGpio_handle_instance;
extern sGpio_instances_init_t  g_sGpio_instances_init;

#endif

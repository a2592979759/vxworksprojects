#include "gpio_emio.h"



void GpioEmioInit(void)
{    
	gpio_set_output(54);    /* PS->PL Bram的忙闲状态 PS到PL的通知信号 */
	gpio_set_output(55);    /* PS到光纤的通知信号 *//* PS 光纤下发 忙闲指示*/
	gpio_set_output(56);    /* 单载波输出控制 */
	gpio_set_output(57);    /* DMA 中断*/
	gpio_set_output(58);    /* DMA 中断*/
	gpio_set_output(59);    /* DMA 中断*/
	gpio_set_output(60);    /* DMA 中断*/
	gpio_set_input(61);     /* PL->PS  读取PL Bram的忙闲状态，gpio_get_input_val(62) 1-busy */
    gpio_set_input(62);      /*xx*/
    gpio_set_output(63);    /* PS->PL 频谱监测结果0----无干扰，1----有干扰 */
    gpio_set_input(64);     /* xxx :PL->PS  读取光纤UDP Bram的忙闲状态，gpio_get_input_val(64) 1-busy */
    
    gpio_set_input(85);    /*远程开关机中断*/                    
    gpio_set_output(65);    /*远程升级光纤下发*/
    gpio_set_output(66);	/*内外同步指示*/
    gpio_set_output(67);	/*内同步状态指示*/
    gpio_set_output(68);	/*远程开机*/
    gpio_set_output(69);	/*远程关机*/
    
    gpio_set_output_val(54, 0);
    gpio_set_output_val(55, 0);
    gpio_set_output_val(56, 0);
    gpio_set_output_val(57, 1);
    gpio_set_output_val(58, 0);
    gpio_set_output_val(59, 1);
    gpio_set_output_val(63, 0);
}


void gpio_output_set(unsigned int dev)
{
	dev = dev - 54;
	unsigned int GPIO_2_DIR = 0x00;
	GPIO_2_DIR = *((unsigned int *) 0xE000a284);
	*((unsigned int *) (0xE000a284)) = *(unsigned int*) (GPIO_2_DIR | (1 << dev));
	unsigned int GPIO_2_output_en = 0x00;
	GPIO_2_output_en = *((unsigned int *) 0xE000a288);
	*((unsigned int *) (0xE000a288)) = *(unsigned int*) (GPIO_2_output_en | (1 << dev));
	
}

void gpio_output_val(unsigned int dev,unsigned int val)
{
	dev = dev - 54;
	if(val == 1)
	{
		unsigned int GPIO_2_LSW = 0x00;
		GPIO_2_LSW = *((unsigned int *) 0xE000a010);
		*((unsigned int *) (0xE000a010)) = *(unsigned int*) (GPIO_2_LSW | (1 << dev));
		unsigned int GPIO_2_MSW = 0x00;
		GPIO_2_MSW = *((unsigned int *) 0xE000a014);
		*((unsigned int *) (0xE000a014)) = *(unsigned int*) (GPIO_2_MSW | (1 << dev));
		unsigned int GPIO_2_output_val = 0x00;
		GPIO_2_output_val = *((unsigned int *) 0xE000a048);
		*((unsigned int *) (0xE000a048)) = *(unsigned int*) (GPIO_2_output_val | (1 << dev));
	}
	else
	{
		unsigned int GPIO_2_LSW = 0x00;
		GPIO_2_LSW = *((unsigned int *) 0xE000a010);
		*((unsigned int *) (0xE000a010)) = *(unsigned int*) (GPIO_2_LSW & ~(1 << dev));
		unsigned int GPIO_2_MSW = 0x00;
		GPIO_2_MSW = *((unsigned int *) 0xE000a014);
		*((unsigned int *) (0xE000a014)) = *(unsigned int*) (GPIO_2_MSW & ~(1 << dev));
		unsigned int GPIO_2_output_val = 0x00;
		GPIO_2_output_val = *((unsigned int *) 0xE000a048);
		*((unsigned int *) (0xE000a048)) = *(unsigned int*) (GPIO_2_output_val & ~(1 << dev));
	}
	
}

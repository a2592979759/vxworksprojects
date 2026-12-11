#ifndef _GPIO_EMIO_H_
#define _GPIO_EMIO_H_

void GpioEmioInit(void);

void gpio_output_set(unsigned int dev);
void gpio_output_val(unsigned int dev,unsigned int val);

#endif

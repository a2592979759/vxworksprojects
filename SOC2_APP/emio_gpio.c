#include "emio_gpio.h"



/* 
 * 获取寄存器指定偏移处的值
 * @addr：寄存器地址        off：偏移量     bits：占多少位
 * @返回获取到的值
 */
unsigned int get_reg_val(unsigned int addr, unsigned char off, unsigned char bits)
{
    unsigned int tmp = REG_READ(addr);

    return ((tmp >> off) & MASK(bits));
}

/* 
 * 设置寄存器指定偏移处的值，修改了整个寄存器的数据
 * @addr：寄存器地址        off：偏移量     val：值   bits：占多少位
 */
void set_reg_val(unsigned int addr, unsigned char off, unsigned int val, unsigned char bits)
{
    unsigned int tmp = (val & MASK(bits)) << off;

    REG_WRITE(addr, tmp);
}

/* 
 * 修改寄存器指定偏移处的值，不影响寄存器其它位的值
 * @addr：寄存器地址        off：偏移量     val：值   bits：占多少位
 */
void modify_reg_val(unsigned int addr, unsigned char off, unsigned int val, unsigned char bits)
{
    unsigned int tmp = REG_READ(addr);

    tmp &= ~(MASK(bits) << off);
    tmp |= ((val & MASK(bits)) << off);

    REG_WRITE(addr, tmp);
}

/* 
 * 系统中断初始化
 */
void sys_int_init(void)
{
    set_reg_val(GIC_BASE + OFF_ICCPMR, 0, 0xF0, 32);    /* 设置优先级*/
    set_reg_val(GIC_BASE + OFF_ICCICR, 0, 0x07, 32);    /* 使能中断*/
}

/* 
 * 清除中断使能寄存器
 * @int_num：中断号
 */
void clr_int_en(unsigned int int_num)
{
    set_reg_val(GET_ICDICER_ADDR(int_num), OFF_BITS(int_num, ICER_BITS), 1, ICER_BITS);
}

/* 
 * 设置中断触发方式
 * @int_num：中断号        trig:触发方式。TRIG_HIGH_LVL/TRIG_RIS_EDGE
 */
void set_int_trig(unsigned int int_num, unsigned int trig)
{
    modify_reg_val(GET_ICDICFR_ADDR(int_num), OFF_BITS(int_num, ICFR_BITS), trig, ICFR_BITS);
}

/* 
 * 设置优先级
 * @int_num：中断号        priority:优先级
 */
void set_int_priority(unsigned int int_num, unsigned char priority)
{
    modify_reg_val(GET_ICDIPR_ADDR(int_num), OFF_BITS(int_num, IPR_BITS), priority, IPR_BITS);
}

/* 
 * 设置处理器
 * @int_num：中断号        cpu:目标cpu
 */
void set_int_cpu(unsigned int int_num, E_IPTR_CPU cpu)
{
    modify_reg_val(GET_ICDIPTR_ADDR(int_num), OFF_BITS(int_num, IPTR_BITS), cpu, IPTR_BITS);
}

/* 
 * 清除中断标志寄存器 
 * @int_num：中断号
 */
void clr_int_flg(unsigned int int_num)
{
    set_reg_val(GET_ICDICPR_ADDR(int_num), OFF_BITS(int_num, ICPR_BITS), 1, ICPR_BITS);
}

/* 
 * 使能中断寄存器
 * @int_num：中断号
 */
void en_int_reg(unsigned int int_num)
{
    set_reg_val(GET_ICDISER_ADDR(int_num), OFF_BITS(int_num, ISER_BITS), 1, ISER_BITS);
}

/* 
 * 中断配置
 * @int_num：终端号        isr：中断服务函数      trig:触发方式。TRIG_HIGH_LVL/TRIG_RIS_EDGE
 * @priority:优先级    cpu:目标cpu
 */
void int_config(unsigned int int_num, VOIDFUNCPTR isr, unsigned int trig, unsigned char priority, E_IPTR_CPU cpu)
{
//	intConnect(IVEC_TO_INUM(int_num), (VOIDFUNCPTR)isr, 0);
	clr_int_en(int_num);                    	/* 清除中断使能寄存器 */
    set_int_trig(int_num, trig);        		/* 设置中断触发方式 */
    set_int_priority(int_num, priority);		/* 设置优先级 */
    set_int_cpu(int_num, cpu);           		/* 设置处理器 */
    clr_int_flg(int_num);                   	/* 清除中断标志寄存器 */
    en_int_reg(int_num);                   		/* 使能中断 */
}



void en_gpio_clk(void)
{
	unsigned int val = 0x00;
	val = *((unsigned int *) 0xF800012C);
	val |= (0x1U << 22);
	*((unsigned int *) (0xE000a284)) = val;
}

void gpio_output_set(unsigned int dev)
{
	dev = dev - 54;
	unsigned int GPIO_2_DIR = 0x00;
	GPIO_2_DIR = *((unsigned int *) 0xE000a284);
	*((unsigned int *) (0xE000a284)) = (GPIO_2_DIR | (1 << dev));
	unsigned int GPIO_2_output_en = 0x00;
	GPIO_2_output_en = *((unsigned int *) 0xE000a288);
	*((unsigned int *) (0xE000a288)) = (GPIO_2_output_en | (1 << dev));
}

void gpio_output_val(unsigned int dev,unsigned int val)
{
	dev = dev - 54;
	if(val == 1)
	{
		unsigned int GPIO_2_LSW = 0x00;
		GPIO_2_LSW = *((unsigned int *) 0xE000a010);
		*((unsigned int *) (0xE000a010)) = (GPIO_2_LSW | (1 << dev));
		unsigned int GPIO_2_MSW = 0x00;
		GPIO_2_MSW = *((unsigned int *) 0xE000a014);
		*((unsigned int *) (0xE000a014)) = (GPIO_2_MSW | (1 << dev));
		unsigned int GPIO_2_output_val = 0x00;
		GPIO_2_output_val = *((unsigned int *) 0xE000a048);
		*((unsigned int *) (0xE000a048)) = (GPIO_2_output_val | (1 << dev));
	}
	else
	{
		unsigned int GPIO_2_LSW = 0x00;
		GPIO_2_LSW = *((unsigned int *) 0xE000a010);
		*((unsigned int *) (0xE000a010)) = (GPIO_2_LSW & ~(1 << dev));
		unsigned int GPIO_2_MSW = 0x00;
		GPIO_2_MSW = *((unsigned int *) 0xE000a014);
		*((unsigned int *) (0xE000a014)) = (GPIO_2_MSW & ~(1 << dev));
		unsigned int GPIO_2_output_val = 0x00;
		GPIO_2_output_val = *((unsigned int *) 0xE000a048);
		*((unsigned int *) (0xE000a048)) = (GPIO_2_output_val & ~(1 << dev));
	}
}



int choose = 1;
void shixiDY()
{
	if(choose == 1)
	{
		logMsg("interrupt OK!!!\n", 1, 2, 3, 4, 5, 6);
		choose = 0;
	}
}

void testGPIOInt()
{
	int ret;
	
	sys_int_init();
	int_config((unsigned int)61, shixiDY, 0x03, (unsigned char)120,1);
	ret = intConnect(INUM_TO_IVEC(IVEC_TO_INUM(61)), shixiDY, 0);
	if(ret == ERROR)
	{
		logMsg("interrupt handler cannot be built\n", 1, 2, 3, 4, 5, 6);
		return;
	}
	ret = intEnable(IVEC_TO_INUM(61));
	if(ret == ERROR)
	{
		logMsg("interrupt intEnable error\n", 1, 2, 3, 4, 5, 6);
		return;
	}
}










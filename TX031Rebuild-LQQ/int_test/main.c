/**
 * @Filename : main.c
 * @Revision : $Revision：1.00 $
 * @Author : Feng(更多编程相关知识和源码见微信公众号：不只会拍照的程序猿，欢迎订阅)
 * @Description : PL中断测试，通过按键产生PL中断，传递给PS端
**/
 
#include "feng_common.h"
#include "interrupt.h"
#include <intLib.h>
#include "gpioDriver.h"
#include "onlineLoadZ7.h"
/**
 * @硬件板卡初始化
 **/
static void _init_hw(void)
{	
	interrupt_init();	/* 中断初始化 */
	printf("_init_hw finish...\n");
}

/**
 * @主控任务初始化，初始化硬件板卡以及相关参数等，建立udp任务等
 **/
static void main_init(void)
{
	_init_hw();			/* 初始化硬件板卡 */
	taskDelay(10);
}

/**
 * @主线程，初始化板卡，打印相关系统信息，供调试使用
 **/
int main(void)
{  
	int status = XST_FAILURE;
	printf("app Start\n");
	printf("APPVersion:%s %s\r\n",__DATE__,__TIME__);
	/*system safe delay*/
	taskDelay(5);
	status = xLoadOfZ7Handle();
	if(status != XST_SUCCESS)
	{
		printf("online Load Failure\r\n");
	}
	else
	{
		printf("online Load Successful\r\n");
	}
	
	status = gpioDriverInitial();
	if(status != XST_SUCCESS)
	{
		printf("gpioDriverInitial Failure\r\n");
	}
	else
	{
		printf("gpioDriverInitial Successful\r\n");
	}
	setGpioModeAndDir(47,0);
	main_init();		/* 线程初始化 */
	
	while (1) {
//		get_sem(&my_sem);
//		gpio_toggle();
//		key_handle();
		taskDelay(1000);
	}
	return 0;
}




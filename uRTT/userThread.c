#include "main.h"

////************************//////////
////************************//////////
////************************//////////
////************************//////////

void adcFunc_task_entry(void *parameter)
{
	while(1)
	{
		adcFunction_thread();
		rt_thread_delay(1);
	}
}

//初始化线程函数
void rt_adcFunc_init(void)
{
	rt_thread_t adcFunc_thread = RT_NULL;
	adcFunc_thread  = rt_thread_create(
	"adcFunc",
	adcFunc_task_entry,
	RT_NULL,
	2000,
	0,
	100);
	
	if(adcFunc_thread != RT_NULL)
	{
		//开启线程调度
		rt_thread_startup(adcFunc_thread);
	}							
}


////************************//////////
////************************//////////
////************************//////////
////************************//////////

void msgProcess_task_entry(void *parameter)
{

		while(1)
		{
			usbMsg_thread_task();
			usbAutoUpload_thread_task();
			msg485_thread_task(_zlUart.UART_PorcessBuf1);
			netMsg_thread_task();
			adcRecordUpload_thread();
			rt_thread_delay(2);
		}
}


//初始化线程函数
void rt_msgProcess_init(void)
{
	rt_thread_t msgProcess_thread = RT_NULL;
	rt_thread_delay(10);
	msgProcess_thread  = rt_thread_create(
	"msgProcess",
	msgProcess_task_entry,
	RT_NULL,
	2000,
	1,
	100);
	
	if(msgProcess_thread != RT_NULL)
	{
		//开启线程调度
		rt_thread_startup(msgProcess_thread);
		
	}
									
}



////************************//////////
////************************//////////
////************************//////////
////************************//////////
//启动w5100线程
void w5100_task_entry(void *parameter)
{

		w5100_init();
	
		rt_thread_delay(2000);

		while(1)
		{
			w5100_thread_task();
			rt_thread_delay(2);
			
				if(!netCable_connectFlag)
				{
					w5100_init();
	
					rt_thread_delay(2000);
				}
		}
}


//初始化线程函数
void rt_w5100_init(void)
{
	rt_thread_t w5100_thread = RT_NULL;
	rt_thread_delay(10);
	w5100_thread  = rt_thread_create(
	"w5100",
	w5100_task_entry,
	RT_NULL,
	2000,
	2,
	1000);
	
	if(w5100_thread != RT_NULL)
	{
		//开启线程调度
		rt_thread_startup(w5100_thread);
	}
									
}


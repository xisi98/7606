#include "main.h"

ZLUART _zlUart;


//加入以下代码,支持printf函数,而不需要选择use MicroLIB	  
#if 1
#pragma import(__use_no_semihosting)             
//标准库需要的支持函数                 
struct __FILE 
{ 
	int handle; 
}; 

FILE __stdout;       
//定义_sys_exit()以避免使用半主机模式    
void _sys_exit(int x) 
{ 
	x = x; 
} 

//重定义fputc函数 
int fputc(int ch, FILE *f)
{ 	
	//ISR的bit6位1时表示发送完成, 为0时表示正在发送
	//while( (USART1->SR & 0X40) == 0 );//循环发送,直到发送完毕   ISR Bit6 TC 发送完成标志
	//USART1->DR = (unsigned char)ch;      //TDR 数据发送寄存器
	return ch;
}
#endif 

//hex模式串口数据发送
void msg485_send(u8* data, u16 len)
{
	while(len--)
	{
     while(LL_USART_IsActiveFlag_TC(USART1)!=1){};//等待发送完成
     LL_USART_TransmitData8(USART1,*data++);//发送数据
	}
	rt_thread_delay(1);
}

void uart_TIM_Task(void)
{
	_zlUart.uart_overtime_1++;
}

//接收中断函数
void uart1_IRQ_task(void)
{
		u8 rxBuf = LL_USART_ReceiveData8(USART1);

		LL_USART_ClearFlag_ORE(USART1);
		_zlUart.uart_overtime_1 = 0;//每收到1个字符, 说此事还未完成一行的接收  超时溢出清零
	
	
		//如果上一帧还未处理完(memcpy) 则丢弃新数据
		//判断串口任务是否忙碌,空闲时接收新数据
		if(_zlUart.rxMsgProcess_1 == uartProcessIdle)	
		{
			//如果已经处理完数据, 能进中断说明已经开始新的一帧接收(否则不会进中断)
			_zlUart.uartRxSta_1 = uartRxBusy;				//开始接收一帧字符串, 标记为1
			_zlUart.USART_RX_BUF_1[_zlUart.uartRxCntIndex_1%USART_BUF_LEN] = rxBuf;		//存储接收到的字符到缓冲区
			_zlUart.uartRxCntIndex_1++;	//缓冲区索引累加1
		}
		LL_USART_EnableIT_RXNE(USART1);
}


u8 get_uart1_msg(void)
{
	if(_zlUart.uartRxSta_1 == uartRxBusy)	//如果已经接收字符串
	{
	  if(_zlUart.uart_overtime_1 > 5) //如果5ms未收到数据 则视为串口接收完成
    {
				_zlUart.rxMsgProcess_1 = uartProcessBusy;		//将串口数据处理状态标记为忙碌 暂停中断中接收新的字符串
				memcpy(_zlUart.UART_PorcessBuf1,_zlUart.USART_RX_BUF_1,USART_BUF_LEN);//将USART_RX_BUF_1缓冲区的数据搬到HMI_PorcessBuf缓冲区
			
				_zlUart.uartRxCnt_1 = _zlUart.uartRxCntIndex_1;			//接收缓冲区索引清零
				_zlUart.uartRxCntIndex_1 = 0;			//接收缓冲区索引清零
			
				_zlUart.rxMsgProcess_1 = uartProcessIdle;		//将串口数据处理状态标记为空闲 重新中断接收新的字符串
				_zlUart.uart_overtime_1 = 0;	//超时溢出清零, 重新开始计时
				_zlUart.uartRxSta_1 = uartRxIdle;			//将串口状态标记为未收到新的字符串,结合return 缓冲区字符串只解码一次
				return 1;
		}
	}
		return 0;
}


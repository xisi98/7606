
/*  */
#ifndef __USERUART_H_
#define __USERUART_H_

#include "main.h"

#pragma pack(1)

#define USART_BUF_LEN  		500  	//定义最大接收字节数 

typedef struct{

//串口1中断服务程序
//注意,读取USARTx->SR能避免莫名其妙的错误
u8 USART_RX_BUF_1[USART_BUF_LEN];   

//主程序处理缓冲区
u8 UART_PorcessBuf1[USART_BUF_LEN];

//串口接收状态指示, 是否开始接收
u8  uartRxSta_1;

//串口接收状态指示, 是否正在解码处理字符串
u8  rxMsgProcess_1;

//接收字符串索引, 每接收1个字符累加1
u16  uartRxCntIndex_1;

u16  uartRxCnt_1;

//接收计时器, 是否超时溢出,在systick 1ms中断中累加
u16 uart_overtime_1;

}ZLUART;


extern ZLUART _zlUart;


void uart1_IRQ_task(void);
u8 get_uart1_msg(void);
void msg485_send(u8* data, u16 len);
void uart_TIM_Task(void);


enum uartProcess{
	uartProcessBusy = 1,
	uartProcessIdle = 0,
};

enum uartRxSta{
	uartRxIdle = 0,
	uartRxBusy = 1,
};


#endif



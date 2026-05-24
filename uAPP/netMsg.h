
/*  */
#ifndef __NETMSG_H_
#define __NETMSG_H_

#include "main.h"
#pragma pack(1)


#define NET_TX_BUF_LEN			2200
#define NET_RX_BUF_LEN			4000

void netMsg_timer_task(void);
void netMsg_thread_task(void);

void net_sendMsg(u8* sendbuf,u16 len);
extern u16 netCable_connectFlag;


typedef struct{
	u8 netMsgProcessFlag;	
	
	u16 netRxFinishTick;
	u8 netRxMsgProcessFlag;
	u16 netRxIndex;
	
	u8 netRxBuf[NET_RX_BUF_LEN];
	
}netMsg;

extern netMsg _netMsg;


enum _netFlag
{
    netFlag_idle = 0,
    netFlag_busy = 1,
};



#endif



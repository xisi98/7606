#include "main.h"

netMsg _netMsg;

void netMsg_timer_task()
{
		if(_netMsg.netRxIndex > 0)
		{
			_netMsg.netRxFinishTick++;
		}
}


u16 phyConnectReset_tick ;
u16 netCable_connectFlag = 0;

void netMsg_thread_task()
{
	if(_netMsg.netRxFinishTick>1)
	{
			fun_modbusTcp_process(_netMsg.netRxBuf);

			_netMsg.netRxIndex = 0;			//接收缓冲区索引清零
			_netMsg.netRxMsgProcessFlag = netFlag_idle;		//将串口数据处理状态标记为空闲 重新中断接收新的字符串
			_netMsg.netRxFinishTick = 0;
	}
	
  u16 PHY_connect=0;
  PHY_connect = 0x01 & getPHYStatus();
	
  if(PHY_connect==0)
	{
		phyConnectReset_tick++;
	}
	else
	{
		netCable_connectFlag = 1;
		phyConnectReset_tick = 0;
	}

	if(phyConnectReset_tick>100)
	{
		netCable_connectFlag = 0;
		phyConnectReset_tick = 0;
	}
	
	
}

#define NET_ONCE_LEN	(256)

void net_sendMsg(u8* sendbuf,u16 len)
{
		u16 txLen = len;
		u8 tmp = getSn_SR(SOCK_TCPS);
		if ((tmp != SOCK_ESTABLISHED))return;
		u16 PHY_connect=0;
	
		PHY_connect = 0x01 & getPHYStatus();
		
		if(PHY_connect==0) return;
		
		if(getSn_TX_FSR(SOCK_TCPS) < 500)return;
		while(txLen>0)
		{
			if(txLen>NET_ONCE_LEN)
			{
				send(SOCK_TCPS,sendbuf,NET_ONCE_LEN);
				sendbuf+=NET_ONCE_LEN;
				txLen-=NET_ONCE_LEN;
			}
			else
			{
				send(SOCK_TCPS,sendbuf,txLen);
				txLen = 0;
			}
			rt_thread_delay(1);
		}
}

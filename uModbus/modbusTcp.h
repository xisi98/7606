#ifndef __MODBUSTCP_H_
#define __MODBUSTCP_H_
#include "main.h"
#pragma pack(1)

void fun_modbusTcp_process();


typedef struct 
{
		 u16 TransactionID;
		 u16 ProtocolID_alwaysSet0;
		 u16 Len;
		 u8 UnitID;
		 u8 cmd;
}modbusTcpRxMsgHead;

typedef struct 
{
		modbusTcpRxMsgHead _tcpHead;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 regNumH;
		 u8 regNumL;
}modbusTcp_cmd01Req;

typedef struct 
{
		modbusTcpRxMsgHead _tcpHead;
		 u8 dataNum;

		 u8 datas[256];
}modbusTcp_cmd01Ack;

typedef struct 
{
		modbusTcpRxMsgHead _tcpHead;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 regNumH;
		 u8 regNumL;
}modbusTcp_cmd02Req;

typedef struct 
{
		modbusTcpRxMsgHead _tcpHead;
		 u8 dataNum;

		 u8 datas[256];
}modbusTcp_cmd02Ack;


typedef struct 
{
		modbusTcpRxMsgHead _tcpHead;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 regNumH;
		 u8 regNumL;
}modbusTcp_cmd03Req;

typedef struct 
{
		modbusTcpRxMsgHead _tcpHead;
		 u8 dataNum;

		 u16 datas[256];
}modbusTcp_cmd03Ack;

typedef struct 
{
		modbusTcpRxMsgHead _tcpHead;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 regNumH;
		 u8 regNumL;
}modbusTcp_cmd04Req;

typedef struct 
{
		modbusTcpRxMsgHead _tcpHead;
		 u8 dataNum;
		 u16 datas[256];
}modbusTcp_cmd04Ack;

typedef struct 
{
		modbusTcpRxMsgHead _tcpHead;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 dataH;
		 u8 dataL;
}modbusTcp_cmd05Req;

typedef struct 
{
		modbusTcpRxMsgHead _tcpHead;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 dataH;
		 u8 dataL;
}modbusTcp_cmd05Ack;

typedef struct 
{
		modbusTcpRxMsgHead _tcpHead;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 dataH;
		 u8 dataL;
}modbusTcp_cmd06Req;

typedef struct 
{
		modbusTcpRxMsgHead _tcpHead;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 regNumH;
		 u8 regNumL;
		 u8 dataNum;
		 u8 datas[256];
}modbusTcp_cmd15Req;

typedef struct 
{
		modbusTcpRxMsgHead _tcpHead;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 regNumH;
		 u8 regNumL;
}modbusTcp_cmd15Ack;

typedef struct 
{
		modbusTcpRxMsgHead _tcpHead;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 regNumH;
		 u8 regNumL;

		 u8 dataNum;

		 u16 datas[256];
}modbusTcp_cmd16Req;

typedef struct 
{
		modbusTcpRxMsgHead _tcpHead;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 regNumH;
		 u8 regNumL;
}modbusTcp_cmd16Ack;


#endif




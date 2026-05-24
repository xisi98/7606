#ifndef __MODBUS485_H_
#define __MODBUS485_H_
#include "main.h"
#pragma pack(1)

void msg485_thread_task(u8 *_pRxBuf);

typedef struct 
{
		 u8 deviceAddr;
		 u8 cmd;
		 u8 regNum;
		 u8 msgBoard;
}modbusRtuRxMsgHead;

typedef struct 
{
		 u8 deviceAddr;
		 u8 cmd;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 regNumH;
		 u8 regNumL;
		 u8 crcH;
		 u8 crcL;
}modbusRtu_cmd01Req;

typedef struct 
{
		 u8 deviceAddr;
		 u8 cmd;
		 u8 dataNum;

		 u8 datas[256];

}modbusRtu_cmd01Ack;

typedef struct 
{
		 u8 deviceAddr;
		 u8 cmd;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 regNumH;
		 u8 regNumL;
		 u8 crcH;
		 u8 crcL;
}modbusRtu_cmd02Req;

typedef struct 
{
		 u8 deviceAddr;
		 u8 cmd;
		 u8 dataNum;

		 u8 datas[256];

}modbusRtu_cmd02Ack;


typedef struct 
{
		 u8 deviceAddr;
		 u8 cmd;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 regNumH;
		 u8 regNumL;
		 u8 crcH;
		 u8 crcL;
}modbusRtu_cmd03Req;

typedef struct 
{
		 u8 deviceAddr;
		 u8 cmd;
		 u8 dataNum;

		 u16 datas[256];

}modbusRtu_cmd03Ack;

typedef struct 
{
		 u8 deviceAddr;
		 u8 cmd;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 regNumH;
		 u8 regNumL;
		 u8 crcH;
		 u8 crcL;
}modbusRtu_cmd04Req;

typedef struct 
{
		 u8 deviceAddr;
		 u8 cmd;
		 u8 dataNum;

		 u16 datas[256];

}modbusRtu_cmd04Ack;

typedef struct 
{
		 u8 deviceAddr;
		 u8 cmd;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 dataH;
		 u8 dataL;
		 u8 crcH;
		 u8 crcL;
}modbusRtu_cmd05Req;

typedef struct 
{
		 u8 deviceAddr;
		 u8 cmd;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 dataH;
		 u8 dataL;
		 u8 crcH;
		 u8 crcL;
}modbusRtu_cmd05Ack;

typedef struct 
{
		 u8 deviceAddr;
		 u8 cmd;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 dataH;
		 u8 dataL;
		 u8 crcH;
		 u8 crcL;
}modbusRtu_cmd06Req;

typedef struct 
{
		 u8 deviceAddr;
		 u8 cmd;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 regNumH;
		 u8 regNumL;

		 u8 dataNum;

		 u8 datas[256];

}modbusRtu_cmd15Req;

typedef struct 
{
		 u8 deviceAddr;
		 u8 cmd;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 regNumH;
		 u8 regNumL;
		 u8 crcH;
		 u8 crcL;
}modbusRtu_cmd15Ack;

typedef struct 
{
		 u8 deviceAddr;
		 u8 cmd;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 regNumH;
		 u8 regNumL;

		 u8 dataNum;

		 u16 datas[256];

}modbusRtu_cmd16Req;

typedef struct 
{
		 u8 deviceAddr;
		 u8 cmd;
		 u8 regAddrH;
		 u8 regAddrL;
		 u8 regNumH;
		 u8 regNumL;
		 u8 crcH;
		 u8 crcL;
}modbusRtu_cmd16Ack;


#endif




#include "main.h"
#pragma pack(1)

//读取线圈状态dout 01
void modbusTcp_ReadCoils01(u8* dataIn)
{
	modbusTcp_cmd01Req* _pRx = (modbusTcp_cmd01Req*)dataIn;
	u16 regAddr =  (_pRx->regAddrH<<8) + _pRx->regAddrL;
	u16 regNum =  (_pRx->regNumH<<8) + _pRx->regNumL;
	
	if((regAddr+regNum) > MODBUS_READ_COILS_LEN)return;
		
	memset(_modbus.MODBUS_TX_BUF,0,MODBUS_TX_BUF_LEN);
	modbusTcp_cmd01Ack* _pTx = (modbusTcp_cmd01Ack*)_modbus.MODBUS_TX_BUF;
	_pTx->_tcpHead.TransactionID = _pRx->_tcpHead.TransactionID;
	_pTx->_tcpHead.ProtocolID_alwaysSet0 = 0;
	_pTx->_tcpHead.UnitID = _pRx->_tcpHead.UnitID;
	_pTx->_tcpHead.cmd = cmd_ReadCoils01;
			
	_pTx->dataNum = getModbusDataLen(regNum);
	u16 msgLen = 3 + _pTx->dataNum;
	_pTx->_tcpHead.Len = SWAP16(msgLen);

	for (u16 i = 0; i < regNum; i++) 
	{
		// 设置线圈状态,_pRx->datas[i]的数据起始地址为regAddr地址
		u16 localAddr = regAddr + i;
		u8* pByteCoil = (u8*)&_modbus._CoilsOutPut + localAddr/8;
	
		if (*pByteCoil & (1 << (localAddr%8)))
		{
			_pTx->datas[i/8] |= (1 << (i % 8));
		}
		else 
		{
			_pTx->datas[i/8] &= ~(1 << (i % 8));
		}
	}
	
	net_sendMsg((u8*)_modbus.MODBUS_TX_BUF,msgLen+6);
}


//读取离散输入 02
void modbusTcp_ReadDiscreteInputs02(u8* dataIn)
{
	modbusTcp_cmd02Req* _pRx = (modbusTcp_cmd02Req*)dataIn;
	u16 regAddr =  (_pRx->regAddrH<<8) + _pRx->regAddrL;
	u16 regNum =  (_pRx->regNumH<<8) + _pRx->regNumL;
	
	if((regAddr+regNum) > MODBUS_READ_DISCRETE_INPUT_LEN)return;
		
	memset(_modbus.MODBUS_TX_BUF,0,MODBUS_TX_BUF_LEN);
	modbusTcp_cmd02Ack* _pTx = (modbusTcp_cmd02Ack*)_modbus.MODBUS_TX_BUF;
	_pTx->_tcpHead.TransactionID = _pRx->_tcpHead.TransactionID;
	_pTx->_tcpHead.ProtocolID_alwaysSet0 = 0;
	_pTx->_tcpHead.UnitID = _pRx->_tcpHead.UnitID;
	_pTx->_tcpHead.cmd = cmd_ReadDiscreteInputs02;
			
	_pTx->dataNum = getModbusDataLen(regNum);
	u16 msgLen = 3 + _pTx->dataNum;
	_pTx->_tcpHead.Len = SWAP16(msgLen);

	for (u16 i = 0; i < regNum; i++) 
	{
		// 设置线圈状态,_pRx->datas[i]的数据起始地址为regAddr地址
		u16 localAddr = regAddr + i;
		u8* pByteCoil = (u8*)&_modbus._discreteInput + localAddr/8;
	
		if (*pByteCoil & (1 << (localAddr%8)))
		{
			_pTx->datas[i/8] |= (1 << (i % 8));
		}
		else 
		{
			_pTx->datas[i/8] &= ~(1 << (i % 8));
		}
	}
	
	net_sendMsg((u8*)_modbus.MODBUS_TX_BUF,msgLen+6);
}



//读取多个保持寄存器 03
void modbusTcp_ReadHoldingRegisters03(u8* dataIn)
{
	modbusTcp_cmd03Req* _pRx = (modbusTcp_cmd03Req*)dataIn;
	u16 regAddr =  (_pRx->regAddrH<<8) + _pRx->regAddrL;
	u16 regNum =  (_pRx->regNumH<<8) + _pRx->regNumL;
	
	if((regAddr+regNum) >=  MODBUS_HOLD_REG_LEN)return;
		
	memset(_modbus.MODBUS_TX_BUF,0,MODBUS_TX_BUF_LEN);
	
	modbusTcp_cmd03Ack* _pTx = (modbusTcp_cmd03Ack*)_modbus.MODBUS_TX_BUF;
	_pTx->_tcpHead.TransactionID = _pRx->_tcpHead.TransactionID;
	_pTx->_tcpHead.ProtocolID_alwaysSet0 = 0;
	_pTx->_tcpHead.UnitID = _pRx->_tcpHead.UnitID;
	_pTx->_tcpHead.cmd = cmd_ReadHoldingRegisters03;
			
	_pTx->dataNum = regNum*2;

	for(u8 i=0;i<regNum;i++)
	{
		_pTx->datas[i] = SWAP16(*((u16*)&_modbus._holdReg + regAddr + i));
	}
	
	u16 msgLen = 3 + _pTx->dataNum;
	_pTx->_tcpHead.Len = SWAP16(msgLen);

	net_sendMsg((u8*)_modbus.MODBUS_TX_BUF,msgLen+6);
}

//写单个保持寄存器
//06的写入和应答完全一样
void modbusTcp_writeSingleRegister06(u8* dataIn)
{
	modbusTcp_cmd06Req* _pRx = (modbusTcp_cmd06Req*)dataIn;
	u16 regAddr =  (_pRx->regAddrH<<8) + _pRx->regAddrL;
	u16 data =  (_pRx->dataH<<8) + _pRx->dataL;
	
	if(regAddr > MODBUS_HOLD_REG_LEN)return;

	*((u16*)&_modbus._holdReg + regAddr) = data;
	modbus_setDeviceDatas();
	net_sendMsg(dataIn,sizeof(modbusTcp_cmd06Req));
}


//读取多个输入寄存器 04
void modbusTcp_ReadInputRegisters04(u8* dataIn)
{
	modbusTcp_cmd04Req* _pRx = (modbusTcp_cmd04Req*)dataIn;
	u16 regAddr =  (_pRx->regAddrH<<8) + _pRx->regAddrL;
	u16 regNum =  (_pRx->regNumH<<8) + _pRx->regNumL;
	
	if((regAddr+regNum) > MODBUS_INPUT_REG_LEN)return;
			
	memset(_modbus.MODBUS_TX_BUF,0,MODBUS_TX_BUF_LEN);
		
	modbusTcp_cmd04Ack* _pTx = (modbusTcp_cmd04Ack*)_modbus.MODBUS_TX_BUF;
	_pTx->_tcpHead.TransactionID = _pRx->_tcpHead.TransactionID;
	_pTx->_tcpHead.ProtocolID_alwaysSet0 = 0;
	_pTx->_tcpHead.UnitID = _pRx->_tcpHead.UnitID;
	_pTx->_tcpHead.cmd = cmd_ReadInputRegisters04;
			
	_pTx->dataNum = regNum*2;


	for(u8 i=0;i<regNum;i++)
	{
		_pTx->datas[i] = SWAP16(*((u16*)&_modbus._inputReg + regAddr + i));
	}
	
	u16 msgLen = 3 + _pTx->dataNum;
	_pTx->_tcpHead.Len = SWAP16(msgLen);
	net_sendMsg((u8*)_modbus.MODBUS_TX_BUF,msgLen+6);
}



//写单个线圈
//05的写入和应答完全一样
void modbusTcp_WriteSingleCoil05(u8* dataIn)
{
	modbusTcp_cmd05Req* _pRx = (modbusTcp_cmd05Req*)dataIn;
	u16 regAddr =  (_pRx->regAddrH<<8) + _pRx->regAddrL;
	u16 data =  (_pRx->dataH<<8) + _pRx->dataL;
	
	if(regAddr > MODBUS_READ_COILS_LEN)return;


		// 设置线圈状态,_pRx->datas[i]的数据起始地址为regAddr地址
		u8* pByteCoil = (u8*)&_modbus._CoilsOutPut + ((regAddr)/8);
	
		if (data == 0xff00) 
		{
			*pByteCoil |= (1 << ((regAddr)%8));
		} 
		else 
		{
			*pByteCoil &= ~(1 << ((regAddr)%8));
		}
		
		modbus_setDeviceDatas();

	net_sendMsg(dataIn,sizeof(modbusTcp_cmd05Req));
}



//写入多个线圈 15
void modbusTcp_WriteMultipleRegisters15(u8* dataIn)
{
	modbusTcp_cmd15Req* _pRx = (modbusTcp_cmd15Req*)dataIn;
	
	u16 regAddr =  (_pRx->regAddrH<<8) + _pRx->regAddrL;
	u16 regNum =  (_pRx->regNumH<<8) + _pRx->regNumL;
	u8 bitLen = _pRx->dataNum*8;
	
	if((regAddr+regNum) > MODBUS_READ_COILS_LEN)return;
		
    for (u16 i = 0; i < regNum; i++) 
		{
			// 设置线圈状态,_pRx->datas[i]的数据起始地址为regAddr地址
			u8* pByteCoil = (u8*)&_modbus._CoilsOutPut + ((regAddr + i)/8);
		
			if (_pRx->datas[i/8] & (1 << (i%8))) 
			{
				*pByteCoil |= (1 << ((regAddr + i)%8));
			} 
			else 
			{
				*pByteCoil &= ~(1 << ((regAddr + i)%8));
			}
		}
		   
		modbus_setDeviceDatas();
	
	memset(_modbus.MODBUS_TX_BUF,0,MODBUS_TX_BUF_LEN);
	modbusTcp_cmd15Ack* _pTx = (modbusTcp_cmd15Ack*)_modbus.MODBUS_TX_BUF;
	_pTx->_tcpHead.TransactionID = _pRx->_tcpHead.TransactionID;
	_pTx->_tcpHead.ProtocolID_alwaysSet0 = 0;
	_pTx->_tcpHead.UnitID = _pRx->_tcpHead.UnitID;
	_pTx->_tcpHead.cmd = cmd_WriteMultipleCoils15;

	_pTx->regAddrH = (u8)(regAddr >> 8);
	_pTx->regAddrL = (u8)(regAddr & 0xff);

	_pTx->regNumH = (u8)(regNum >> 8);
	_pTx->regNumL = (u8)(regNum & 0xff);

	net_sendMsg(_modbus.MODBUS_TX_BUF,sizeof(modbusTcp_cmd15Ack));
}


//写入多个保持寄存器 16
void modbusTcp_WriteMultipleRegisters16(u8* dataIn)
{
	modbusTcp_cmd16Req* _pRx = (modbusTcp_cmd16Req*)dataIn;
	
	u16 regAddr =  (_pRx->regAddrH<<8) + _pRx->regAddrL;
	u16 regNum =  (_pRx->regNumH<<8) + _pRx->regNumL;
	u8 dataLen = _pRx->dataNum;
	
	if((regAddr+regNum) > (MODBUS_HOLD_REG_LEN))return;
		
	for(u8 i=0;i<regNum;i++)
	{
		*((u16*)&_modbus._holdReg + regAddr + i) = SWAP16(_pRx->datas[i]);
	}

	//应答 //判断_frame数据是否变化, 如果变化则重新写入
//	fram_modbus_write_datas();
//	fram_modbus_read_datas();
//	
	memset(_modbus.MODBUS_TX_BUF,0,MODBUS_TX_BUF_LEN);
	modbusTcp_cmd16Ack* _pTx = (modbusTcp_cmd16Ack*)_modbus.MODBUS_TX_BUF;
	_pTx->_tcpHead.TransactionID = _pRx->_tcpHead.TransactionID;
	_pTx->_tcpHead.ProtocolID_alwaysSet0 = 0;
	_pTx->_tcpHead.UnitID = _pRx->_tcpHead.UnitID;
	_pTx->_tcpHead.cmd = cmd_WriteMultipleRegisters16;

	_pTx->regAddrH = (byte)(regAddr >> 8);
	_pTx->regAddrL = (byte)(regAddr & 0xff);

	_pTx->regNumH = (byte)(regNum >> 8);
	_pTx->regNumL = (byte)(regNum & 0xff);

	modbus_setDeviceDatas();

	net_sendMsg(_modbus.MODBUS_TX_BUF,sizeof(modbusTcp_cmd16Ack));
}


//串口主程序
void fun_modbusTcp_process(u8 *_pRxBuf)
{
		modbus_getDeviceDatas();
		HAL_GPIO_TogglePin(LED_NET_GPIO_Port,LED_NET_Pin);
		modbusTcpRxMsgHead *_pRx = (modbusTcpRxMsgHead*)_pRxBuf;

		switch(_pRx->cmd)
		{
			
			case cmd_ReadCoils01:modbusTcp_ReadCoils01((u8*)_pRxBuf);
				break;
			
			case cmd_ReadDiscreteInputs02:modbusTcp_ReadDiscreteInputs02((u8*)_pRxBuf);
				break;
			
			case cmd_ReadHoldingRegisters03:modbusTcp_ReadHoldingRegisters03((u8*)_pRxBuf);
				break;
			
			case cmd_ReadInputRegisters04:modbusTcp_ReadInputRegisters04((u8*)_pRxBuf);
				break;

			case cmd_WriteSingleCoil05:modbusTcp_WriteSingleCoil05((u8*)_pRxBuf);
				break;

			case cmd_WriteSingleRegister06:modbusTcp_writeSingleRegister06((u8*)_pRxBuf);
				break;
			 
			case cmd_WriteMultipleCoils15:modbusTcp_WriteMultipleRegisters15((u8*)_pRxBuf);
				break;
			
			case cmd_WriteMultipleRegisters16:modbusTcp_WriteMultipleRegisters16((u8*)_pRxBuf);
				break;
			 

			default:break;
		}

}



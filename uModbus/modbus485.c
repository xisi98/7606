#include "main.h"
#pragma pack(1)


//读取线圈状态dout 01
void ModbusRtu_ReadCoils01(u8* dataIn)
{
	modbusRtu_cmd01Req* _pRx = (modbusRtu_cmd01Req*)dataIn;
	u16 regAddr =  (_pRx->regAddrH<<8) + _pRx->regAddrL;
	u16 regNum =  (_pRx->regNumH<<8) + _pRx->regNumL;
	
	if((regAddr+regNum) > MODBUS_READ_COILS_LEN)return;
		
	memset(_modbus.MODBUS_TX_BUF,0,MODBUS_TX_BUF_LEN);
	modbusRtu_cmd01Ack* _pTx = (modbusRtu_cmd01Ack*)_modbus.MODBUS_TX_BUF;
	_pTx->deviceAddr = _framDatas.deviceAddr;
	_pTx->cmd = cmd_ReadCoils01;
			
	_pTx->dataNum = getModbusDataLen(regNum);
	u16 msgLen = 3 + _pTx->dataNum;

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
	
	u16 crc = getCrc16ExcludeTail((u8*)_modbus.MODBUS_TX_BUF,msgLen);
		
	_pTx->datas[_pTx->dataNum+0] = (u8)(crc >> 8);
	_pTx->datas[_pTx->dataNum+1] = (u8)(crc & 0xff);
		
	msgLen+=2;
	msg485_send((u8*)_modbus.MODBUS_TX_BUF,msgLen);
}


//读取离散输入 02
void ModbusRtu_ReadDiscreteInputs02(u8* dataIn)
{
	modbusRtu_cmd02Req* _pRx = (modbusRtu_cmd02Req*)dataIn;
	u16 regAddr =  (_pRx->regAddrH<<8) + _pRx->regAddrL;
	u16 regNum =  (_pRx->regNumH<<8) + _pRx->regNumL;
	
	if((regAddr+regNum) > MODBUS_READ_DISCRETE_INPUT_LEN)return;
		
	memset(_modbus.MODBUS_TX_BUF,0,MODBUS_TX_BUF_LEN);
	modbusRtu_cmd02Ack* _pTx = (modbusRtu_cmd02Ack*)_modbus.MODBUS_TX_BUF;
	_pTx->deviceAddr = _framDatas.deviceAddr;
	_pTx->cmd = cmd_ReadDiscreteInputs02;
			
	_pTx->dataNum = getModbusDataLen(regNum);
	u16 msgLen = 3 + _pTx->dataNum;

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
	
	u16 crc = getCrc16ExcludeTail((u8*)_modbus.MODBUS_TX_BUF,msgLen);
		
	_pTx->datas[_pTx->dataNum+0] = (u8)(crc >> 8);
	_pTx->datas[_pTx->dataNum+1] = (u8)(crc & 0xff);
		
	msgLen+=2;
	msg485_send((u8*)_modbus.MODBUS_TX_BUF,msgLen);
}
//读取多个保持寄存器 03
void ModbusRtu_ReadHoldingRegisters03(u8* dataIn)
{
	modbusRtu_cmd03Req* _pRx = (modbusRtu_cmd03Req*)dataIn;
	u16 regAddr =  (_pRx->regAddrH<<8) + _pRx->regAddrL;
	u16 regNum =  (_pRx->regNumH<<8) + _pRx->regNumL;
	
	if((regAddr+regNum) >=  MODBUS_HOLD_REG_LEN)return;
		
	memset(_modbus.MODBUS_TX_BUF,0,MODBUS_TX_BUF_LEN);
	modbusRtu_cmd03Ack* _pTx = (modbusRtu_cmd03Ack*)_modbus.MODBUS_TX_BUF;
	_pTx->deviceAddr = _framDatas.deviceAddr;
	_pTx->cmd = cmd_ReadHoldingRegisters03;
	_pTx->dataNum = regNum*2;

	for(u8 i=0;i<regNum;i++)
	{
		_pTx->datas[i] = SWAP16(*((u16*)&_modbus._holdReg + regAddr + i));
	}
	
	u16 msgLen = 3 + _pTx->dataNum;
	_pTx->datas[regNum] = SWAP16(getCrc16ExcludeTail((u8*)_modbus.MODBUS_TX_BUF,msgLen));
	msgLen+=2;
	msg485_send((u8*)_modbus.MODBUS_TX_BUF,msgLen);
}

//写单个保没有持寄存器
//06的写入和应答完全一样
void ModbusRtu_writeSingleRegister06(u8* dataIn)
{
	modbusRtu_cmd06Req* _pRx = (modbusRtu_cmd06Req*)dataIn;
	u16 regAddr =  (_pRx->regAddrH<<8) + _pRx->regAddrL;
	u16 data =  (_pRx->dataH<<8) + _pRx->dataL;
	
	if(regAddr > MODBUS_HOLD_REG_LEN)return;

	*((u16*)&_modbus._holdReg + regAddr) = data;
	modbus_setDeviceDatas();
	msg485_send(dataIn,sizeof(modbusRtu_cmd06Req));
}


//读取多个输入寄存器 04
void ModbusRtu_ReadInputRegisters04(u8* dataIn)
{
	modbusRtu_cmd04Req* _pRx = (modbusRtu_cmd04Req*)dataIn;
	u16 regAddr =  (_pRx->regAddrH<<8) + _pRx->regAddrL;
	u16 regNum =  (_pRx->regNumH<<8) + _pRx->regNumL;
	
	if((regAddr+regNum) > MODBUS_INPUT_REG_LEN)return;
		
	memset(_modbus.MODBUS_TX_BUF,0,MODBUS_TX_BUF_LEN);
	modbusRtu_cmd04Ack* _pTx = (modbusRtu_cmd04Ack*)_modbus.MODBUS_TX_BUF;
	_pTx->deviceAddr = _framDatas.deviceAddr;
	_pTx->cmd = cmd_ReadInputRegisters04;
	_pTx->dataNum = regNum*2;

	for(u8 i=0;i<regNum;i++)
	{
		_pTx->datas[i] = SWAP16(*((u16*)&_modbus._inputReg + regAddr + i));
	}
	
	u16 msgLen = 3 + _pTx->dataNum;
	_pTx->datas[regNum] = SWAP16(getCrc16ExcludeTail((u8*)_modbus.MODBUS_TX_BUF,msgLen));
	msgLen+=2;
	msg485_send((u8*)_modbus.MODBUS_TX_BUF,msgLen);
}



//写单个线圈
//05的写入和应答完全一样
void ModbusRtu_WriteSingleCoil05(u8* dataIn)
{
	modbusRtu_cmd05Req* _pRx = (modbusRtu_cmd05Req*)dataIn;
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

	msg485_send(dataIn,sizeof(modbusRtu_cmd05Req));
}



//写入多个线圈 15
void ModbusRtu_WriteMultipleRegisters15(u8* dataIn)
{
	modbusRtu_cmd15Req* _pRx = (modbusRtu_cmd15Req*)dataIn;
	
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
	modbusRtu_cmd15Ack* _pTx = (modbusRtu_cmd15Ack*)_modbus.MODBUS_TX_BUF;
	
	_pTx->deviceAddr = _framDatas.deviceAddr;
	_pTx->cmd = 15;
	_pTx->regAddrH = (u8)(regAddr >> 8);
	_pTx->regAddrL = (u8)(regAddr & 0xff);

	_pTx->regNumH = (u8)(regNum >> 8);
	_pTx->regNumL = (u8)(regNum & 0xff);

	
	u16 crc = getCrc16WithTail((u8*)_modbus.MODBUS_TX_BUF,sizeof(modbusRtu_cmd15Ack));
	_pTx->crcH = (u8)(crc >> 8);
	_pTx->crcL = (u8)(crc & 0xff);

	msg485_send(_modbus.MODBUS_TX_BUF,sizeof(modbusRtu_cmd15Ack));
}


//写入多个保持寄存器 16
void ModbusRtu_WriteMultipleRegisters16(u8* dataIn)
{
	modbusRtu_cmd16Req* _pRx = (modbusRtu_cmd16Req*)dataIn;
	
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
	modbusRtu_cmd16Ack* _pTx = (modbusRtu_cmd16Ack*)_modbus.MODBUS_TX_BUF;
	
	_pTx->deviceAddr = _framDatas.deviceAddr;
	_pTx->regAddrH = (byte)(regAddr >> 8);
	_pTx->regAddrL = (byte)(regAddr & 0xff);

	_pTx->regNumH = (byte)(regNum >> 8);
	_pTx->regNumL = (byte)(regNum & 0xff);

	
	u16 crc = getCrc16WithTail((u8*)_modbus.MODBUS_TX_BUF,sizeof(modbusRtu_cmd16Ack));
	_pTx->crcH = (u8)(crc >> 8);
	_pTx->crcL = (u8)(crc & 0xff);
	modbus_setDeviceDatas();

	msg485_send(_modbus.MODBUS_TX_BUF,sizeof(modbusRtu_cmd16Ack));
}


//串口主程序
void msg485_thread_task(u8 *_pRxBuf)
{
	if(get_uart1_msg())
	{
		modbus_getDeviceDatas();

		HAL_GPIO_TogglePin(LED_485_GPIO_Port,LED_485_Pin);

		modbusRtuRxMsgHead *_pRx = (modbusRtuRxMsgHead*)_pRxBuf;

		if(_pRx->deviceAddr != _framDatas.deviceAddr)return;

		if(!checkCrc16WithTail((u8*)_pRxBuf,_zlUart.uartRxCnt_1))
		{
			return;
		}


		switch(_pRx->cmd)
		{
			
			case cmd_ReadCoils01:ModbusRtu_ReadCoils01((u8*)_pRxBuf);
				break;
			
			case cmd_ReadDiscreteInputs02:ModbusRtu_ReadDiscreteInputs02((u8*)_pRxBuf);
				break;
			
			case cmd_ReadHoldingRegisters03:ModbusRtu_ReadHoldingRegisters03((u8*)_pRxBuf);
				break;
			
			case cmd_ReadInputRegisters04:ModbusRtu_ReadInputRegisters04((u8*)_pRxBuf);
				break;

			case cmd_WriteSingleCoil05:ModbusRtu_WriteSingleCoil05((u8*)_pRxBuf);
				break;

			case cmd_WriteSingleRegister06:ModbusRtu_writeSingleRegister06((u8*)_pRxBuf);
				break;
			 
			case cmd_WriteMultipleCoils15:ModbusRtu_WriteMultipleRegisters15((u8*)_pRxBuf);
				break;
			
			case cmd_WriteMultipleRegisters16:ModbusRtu_WriteMultipleRegisters16((u8*)_pRxBuf);
				break;
			 

			default:break;
		}
	}
	
}



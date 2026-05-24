#include "main.h"
	
u8 MSG_TX_BUF[10000];

void fun_getAdcParam()
{
	msgAdcWaveState* _pTx = (msgAdcWaveState*)MSG_TX_BUF;
	_pTx->msgHead = SWAP16(0x55aa);
	_pTx->cmdId = _cmdId_getDeviceParam;
	_pTx->frameLen = SWAP16(sizeof(msgAdcWaveState));
	
	_pTx->adc_ch_Enable = _framDatas._adcParam.adc_ch_Enable;
	_pTx->adc_diff_Enable = _framDatas._adcParam.adc_diff_Enable;
	
	_pTx->adcSignalType = _framDatas._adcParam.adcSignalType;
	_pTx->adcRange = _framDatas._adcParam.adcRange;
	_pTx->trigCh = _framDatas._adcParam.trig_Ch;
	_pTx->adcSamplingRate = SWAP16(_framDatas._adcParam.samplingRate);
	_pTx->adcTrigValue = SWAP16(_framDatas._adcParam.trigValue);
	
	_pTx->adcFlashRecordIntervalTime = SWAP16(_framDatas._adcParam.flashRecordIntervalTime);
	_pTx->adcSramRecordMaxTime = SWAP32(_framDatas._adcParam.sramRecordMaxTime);
	
	_pTx->sramAdutoTrigEnable = _framDatas._adcParam.sramAdutoTrigEnable;

	_pTx->crc = SWAP16(getCrc16WithTail((u8*)MSG_TX_BUF,SWAP16(_pTx->frameLen)));
	usb_sendMsg(MSG_TX_BUF,SWAP16(_pTx->frameLen));
}

void fun_msgSetAdcChState(u8* rxData)
{
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop){
			return;
		}
		
		msgUbyte * _pRx = (msgUbyte*)rxData;
		_framDatas._adcParam.adc_ch_Enable = _pRx->data ;
		fram_write_datas();
		fram_read_datas();
}

void fun_msgSetAdcDiffState(u8* rxData)
{
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop){
			return;
		}
		
		msgUbyte * _pRx = (msgUbyte*)rxData;
		_framDatas._adcParam.adc_diff_Enable = _pRx->data ;
		fram_write_datas();
		fram_read_datas();
}

void fun_msgSetAdcSamplingRate(u8* rxData)
{
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop){
			return;
		}
		
		msgUWord * _pRx = (msgUWord*)rxData;
		_framDatas._adcParam.samplingRate = SWAP16(_pRx->data) ;
		fram_write_datas();
		fram_read_datas();	
}

void fun_msgSetWaveEnable()
{
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop){
			return;
		}
		 fun_getAdcParam();
		_adcFunctionParam.adcChEnableMaxNum = 0;
	for(u8 i=0;i<8;i++)
	{
		if(_framDatas._adcParam.adc_ch_Enable & (1<<i))
		{
			_adcFunctionParam.adcChEnableIndexBuf[_adcFunctionParam.adcChEnableMaxNum] = i;
			_adcFunctionParam.adcChEnableMaxNum++;
		}
	}
		//除以2再乘以2 是防止出现奇数地址
	_adcFunctionParam.recordOnce_MaxDataLen = (ADC_WAVE_ONCE_LEN / _adcFunctionParam.adcChEnableMaxNum) * _adcFunctionParam.adcChEnableMaxNum;
			_adcFunctionParam.deviceWorkMode = _deviceWorkMode_getWave;
}

void fun_msgSetWaveDisanable()
{
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_getWave){
			return;
		}
		 _adcFunctionParam.deviceWorkMode = _deviceWorkMode_Stop;
}

void fun_msgSetTrigCh(u8* rxData)
{
		msgUbyte * _pRx = (msgUbyte*)rxData;
		_framDatas._adcParam.trig_Ch = _pRx->data;
		fram_write_datas();
		fram_read_datas();	
}


void fun_msgSetAdcTrigValue(u8* rxData)
{
		msgUWord * _pRx = (msgUWord*)rxData;
		_framDatas._adcParam.trigValue = SWAP16(_pRx->data) ;
		fram_write_datas();
		fram_read_datas();	
}

void fun_msgGetAdcValue()
{
	//停止模式和flash记录仪允许读取
	if((_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop)
		&&(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_flashRecord)
		&&(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_adcCalib)){
			return;
		}

	_framDatas._adcParam.samplingRate = _framDatas._adcParam.samplingRate < 1000? 1000: _framDatas._adcParam.samplingRate;

	msgGetAdcValue* _pTx = (msgGetAdcValue*)MSG_TX_BUF;
	_pTx->msgHead = SWAP16(0x55aa);
	_pTx->cmdId = _cmdId_getAdcValue;
	_pTx->frameLen = SWAP16(sizeof(msgGetAdcValue));
	
	_pTx->adc_ch_Enable = _framDatas._adcParam.adc_ch_Enable;
	_pTx->adc_diff_Enable = _framDatas._adcParam.adc_diff_Enable;
	_pTx->adcSignalType = _framDatas._adcParam.adcSignalType;
	_pTx->adcRange = _framDatas._adcParam.adcRange;
	
		_pTx->din = _dioParam.dinAll;
		
		//计算adc值, 读取一次计算一次, 节省资源,提高实时性
		for(u8 i=0;i<8;i++)
		{
			int32 sumTotal = 0;
			for(u16 j=0;j<256;j++)
			{
				sumTotal+=_uadc.getAdc_Buf256[i][j];
			}
			_pTx->data[i] = SWAP32(sumTotal);
		}

	
	_pTx->crc = SWAP16(getCrc16WithTail((u8*)MSG_TX_BUF,SWAP16(_pTx->frameLen)));
	
	usb_sendMsg(MSG_TX_BUF,SWAP16(_pTx->frameLen));
}



void fun_readRecentConsecutiveDatas()
{
		//停止模式和flash记录仪允许读取
	if((_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop)&&(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_flashRecord)){
			return;
		}
		_framDatas._adcParam.samplingRate = _framDatas._adcParam.samplingRate > 1000? 1000: _framDatas._adcParam.samplingRate;
	if(_adcFunctionParam.RecentConsecutive_initFlag == 1)
	{
		msgULong * _pTx = (msgULong*)MSG_TX_BUF;
		_pTx->cmdId = _cmdId_readRecentConsecutiveDatasInit;
		_pTx->frameLen = SWAP16(sizeof(msgULong));
		_pTx->data = SWAP32(_adcFunctionParam.global_tick_ms);
		_pTx->crc = SWAP16(getCrc16WithTail((u8*)MSG_TX_BUF,SWAP16(_pTx->frameLen)));
		usb_sendMsg(MSG_TX_BUF,SWAP16(_pTx->frameLen));
		_adcFunctionParam.RecentConsecutive_initFlag = 0;
	}
	else
	{
		msgGetRecentConsecutiveDatas* _pTx = (msgGetRecentConsecutiveDatas*)MSG_TX_BUF;
		_pTx->msgHead = SWAP16(0x55aa);
		_pTx->cmdId = _cmdId_readRecentConsecutiveDatas;
		_pTx->frameLen = SWAP16(sizeof(msgGetRecentConsecutiveDatas));
		
		_pTx->adc_ch_Enable = _framDatas._adcParam.adc_ch_Enable;
		_pTx->adc_diff_Enable = _framDatas._adcParam.adc_diff_Enable;
		_pTx->adcSignalType = _framDatas._adcParam.adcSignalType;
		_pTx->adcRange = _framDatas._adcParam.adcRange;
		_pTx->globalTick = 	SWAP32(_adcFunctionParam.global_tick_ms);
			
		_pTx->adcSamplingRate = SWAP16(_framDatas._adcParam.samplingRate);
		_pTx->din = _dioParam.dinAll;
		u32 localTick = _uadc.getAdc_BufIndex200;
		
		for(u8 i=0;i<200;i++)
		{
			_pTx->data1[i] = SWAP16(_uadc.getAdc_Buf200[0][(i + localTick) % 200]);
			_pTx->data2[i] = SWAP16(_uadc.getAdc_Buf200[1][(i + localTick) % 200]);
			_pTx->data3[i] = SWAP16(_uadc.getAdc_Buf200[2][(i + localTick) % 200]);
			_pTx->data4[i] = SWAP16(_uadc.getAdc_Buf200[3][(i + localTick) % 200]);
			_pTx->data5[i] = SWAP16(_uadc.getAdc_Buf200[4][(i + localTick) % 200]);
			_pTx->data6[i] = SWAP16(_uadc.getAdc_Buf200[5][(i + localTick) % 200]);
			_pTx->data7[i] = SWAP16(_uadc.getAdc_Buf200[6][(i + localTick) % 200]);
			_pTx->data8[i] = SWAP16(_uadc.getAdc_Buf200[7][(i + localTick) % 200]);
		}
			_pTx->crc = SWAP16(getCrc16WithTail((u8*)MSG_TX_BUF,SWAP16(_pTx->frameLen)));
			usb_sendMsg(MSG_TX_BUF,SWAP16(_pTx->frameLen));
	}
}

void fun_msgStartFlashRecord(u8* rxData)
{
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop){
			return;
		}
	_framDatas._adcParam.samplingRate = _framDatas._adcParam.samplingRate < 1000? 1000: _framDatas._adcParam.samplingRate;

	msgAdcStartFlashRecordInfo *_pRx = (msgAdcStartFlashRecordInfo*)rxData;

	_framDatas.DateTimeOffset_H = SWAP32(_pRx->DateTimeOffset_H);
	_framDatas.DateTimeOffset_L = SWAP32(_pRx->DateTimeOffset_L);
		
	_framDatas._adcParam.adc_ch_Enable= _pRx->adc_ch_Enable;
	_framDatas._adcParam.adc_diff_Enable= _pRx->adc_diff_Enable;
	_framDatas._adcParam.adcSignalType = _pRx->adcSignalType;
	_framDatas._adcParam.adcRange = _pRx->adcRange;

	_framDatas._adcParam.flashRecordIntervalTime = SWAP16(_pRx->recordIntervalTime);
	_framDatas._adcParam.flashRecordStartSector = (_framDatas._adcParam.flashRecordLastSector)%FLASH_RECORD_MAX_SECTOR;
	
	fram_write_datas();
	fram_read_datas();	
	rt_thread_delay(1);
		
	_adcFunctionParam.day = 0;
	_adcFunctionParam.month = 0;
	_adcFunctionParam.day = 0;
	_adcFunctionParam.hour = 0;
	_adcFunctionParam.minute = 0;
	_adcFunctionParam.second = 0;
	_adcFunctionParam.flash_sectorInnerIndex = 0;			//flash存储 sector内部地址
	
	_adcFunctionParam.autoUpload_flashRecordDatas_flag = 1;
	_adcFunctionParam.autoUpload_sramRecordDatas_flag = 0;
	
	_adcFunctionParam.deviceWorkMode = _deviceWorkMode_flashRecord;

}


void fun_dinTrig_StartSramRecord()
{
		//工作过程中禁止打扰
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop){
			return;
		}
				
		_framDatas._adcParam.samplingRate = _framDatas._adcParam.samplingRate < 1000? 1000: _framDatas._adcParam.samplingRate;

		//建立数组,查找需要采集的通道
		_adcFunctionParam.adcChEnableMaxNum = 0;
	for(u8 i=0;i<8;i++)
	{
		if(_framDatas._adcParam.adc_ch_Enable & (1<<i))
		{
			_adcFunctionParam.adcChEnableIndexBuf[_adcFunctionParam.adcChEnableMaxNum] = i;
			_adcFunctionParam.adcChEnableMaxNum++;
		}
	}
		//除以2再乘以2 是防止出现奇数地址
	_adcFunctionParam.recordOnce_MaxDataLen = (ADC_WAVE_ONCE_LEN / _adcFunctionParam.adcChEnableMaxNum) * _adcFunctionParam.adcChEnableMaxNum;
	
	_adcFunctionParam.sramInitInfo = 1;
		
	rt_thread_delay(1);
		
	//选择上传的接口
	_adcFunctionParam.day = 0;
	_adcFunctionParam.month = 0;
	_adcFunctionParam.day = 0;
	_adcFunctionParam.hour = 0;
	_adcFunctionParam.minute = 0;
	_adcFunctionParam.second = 0;
		
	_adcFunctionParam.autoUpload_flashRecordDatas_flag = 0;
	_adcFunctionParam.autoUpload_sramRecordDatas_flag = 1;
	
	rt_thread_delay(1);		

	//保存采集的起始地址
	_adcFunctionParam.sramIndex = 0;	//sram索引地址归零
	_adcFunctionParam.sramSamplingTimeTick = 0;
	_adcFunctionParam.deviceWorkMode = _deviceWorkMode_sramRecord;
	
}

void fun_msgStartSramRecord(u8* rxData)
{
	//工作过程中禁止打扰
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop){
			return;
		}
			
		_framDatas._adcParam.samplingRate = _framDatas._adcParam.samplingRate < 1000? 1000: _framDatas._adcParam.samplingRate;

	msgAdcStartSramRecord *_pRx = (msgAdcStartSramRecord*)rxData;

	_framDatas._adcParam.adc_ch_Enable= _pRx->adc_ch_Enable;
	_framDatas._adcParam.adc_diff_Enable= _pRx->adc_diff_Enable;
	_framDatas._adcParam.adcSignalType = _pRx->adcSignalType;
	_framDatas._adcParam.adcRange = _pRx->adcRange;
	_framDatas._adcParam.samplingRate = SWAP16(_pRx->adcSamplingRate);
	
	//计算采集时间
	_framDatas._adcParam.sramRecordMaxTime = SWAP32(_pRx->sramSamplingTimeMax);
	
	fram_write_datas();
	fram_read_datas();	
		
	
	fun_dinTrig_StartSramRecord();

}


void fun_msgStopFlashRecord()
{
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_flashRecord){
			return;
		}
	_adcFunctionParam.deviceWorkMode = _deviceWorkMode_flashStopRecord;
}

void fun_msgReadFlashRecordDatas()
{
	if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop){
			return;
		}
		_adcFunctionParam.deviceWorkMode = _deviceWorkMode_getflashRecord;
	
}

void fun_msgStopSramRecord()
{
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_sramRecord){
			return;
		}
		
				while(_adcFunctionParam.adc_collectFullFlag != 0) {rt_thread_delay(1);};

				if(_uadc.recordAB_flag == 0)
				{
					_adcFunctionParam.adc_collectFullFlag = 4;
				}
				else
				{
					_adcFunctionParam.adc_collectFullFlag = 5;
				}
				_adcFunctionParam.deviceWorkMode = _deviceWorkMode_saveLastSramRecord;
}

void fun_msgReadSramRecordDatas()
{
	if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop){
			return;
		}
	_adcFunctionParam.deviceWorkMode = _deviceWorkMode_getSramRecord;
}

void fun_msgStartOnlineRecord(u8* rxData)
{
	//工作过程中禁止打扰
	if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop){
		return;
	}
				
	_framDatas._adcParam.samplingRate = _framDatas._adcParam.samplingRate < 1000? 1000: _framDatas._adcParam.samplingRate;

	msgAdcStartSramRecord *_pRx = (msgAdcStartSramRecord*)rxData;

	_framDatas._adcParam.adc_ch_Enable= _pRx->adc_ch_Enable;
	_framDatas._adcParam.adc_diff_Enable= _pRx->adc_diff_Enable;
	_framDatas._adcParam.adcSignalType = _pRx->adcSignalType;
	_framDatas._adcParam.adcRange = _pRx->adcRange;

	_framDatas._adcParam.samplingRate = SWAP16(_pRx->adcSamplingRate);
		
	fram_write_datas();
	fram_read_datas();	
	
		//计算起始通道, 和通道使能信息
		_adcFunctionParam.adcChEnableMaxNum = 0;
		for(u8 i=0;i<8;i++)
		{
			if(_framDatas._adcParam.adc_ch_Enable & (1<<i))
			{
				_adcFunctionParam.adcChEnableMaxNum++;
			}
		}
			
		//除以2再乘以2 是防止出现奇数地址
		_adcFunctionParam.recordOnce_MaxDataLen = (ADC_WAVE_ONCE_LEN / _adcFunctionParam.adcChEnableMaxNum) * _adcFunctionParam.adcChEnableMaxNum;
		_adcFunctionParam.deviceWorkMode = _deviceWorkMode_onlineRecord;

}

void fun_msgStopOnlineRecord(void)
{
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_onlineRecord){
			return;
		}
		
	_adcFunctionParam.deviceWorkMode = _deviceWorkMode_Stop;
}

void fun_msgSetDdsDacParam( u8* rxData)
{
		msgDdsDacParam * _pRx = (msgDdsDacParam*)rxData;
	
		_framDatas._adcParam.samplingRate = SWAP16(_pRx->adcSamplingRate);
		if(_pRx->ch > 4)return;

		_framDatas._ddsDacParam[_pRx->ch-1].freq = SWAP16(_pRx->freq);
		_framDatas._ddsDacParam[_pRx->ch-1].volt = SWAP16(_pRx->volt);
		_framDatas._ddsDacParam[_pRx->ch-1].duty = SWAP16(_pRx->duty);
		_framDatas._ddsDacParam[_pRx->ch-1].bias = SWAP16(_pRx->bias);
		_framDatas._ddsDacParam[_pRx->ch-1].phase = SWAP16(_pRx->phase);
	
		fram_write_datas();
		fram_read_datas();	
}

void fun_msgSetDdsDacWorkMode(u8* rxData)
{
		msgUbyte * _pRx = (msgUbyte*)rxData;
		if(_pRx->ch > 4)return;

		_ddsDac.ddsDacWorkMode[_pRx->ch-1] = _pRx->data;
}

void fun_msgSetDdsDatas(u8* rxData)
{
	msgSetDacDatas * _pRx = (msgSetDacDatas*)rxData;
	u16 dataLen = SWAP16(_pRx->dataLen);
	_ddsDac.ddsDatasLen = dataLen >= 1000 ? 1000 : dataLen;
	
	for(u16 i=0;i<_ddsDac.ddsDatasLen;i++)
	{
		_ddsDac.ddsDatas[i] = SWAP16(_pRx->dacDatas[i]);
	}
}

void fun_msgGetDdsDacParam()
{
		msgDdsDacParam* _pTx = (msgDdsDacParam*)MSG_TX_BUF;
		_pTx->msgHead = SWAP16(0x55aa);
		_pTx->frameLen = SWAP16(sizeof(msgDdsDacParam));
	
	for(u8 i=0;i<4;i++)
	{
		_pTx->cmdId = _cmdId_ddsDacGetParam;
		_pTx->ch = i+1;
		_pTx->adcSamplingRate = SWAP16(_framDatas._adcParam.samplingRate);
		
		_pTx->freq = SWAP16(_framDatas._ddsDacParam[i].freq);
		_pTx->volt = SWAP16(_framDatas._ddsDacParam[i].volt);
		_pTx->duty = SWAP16(_framDatas._ddsDacParam[i].duty);
		_pTx->bias = SWAP16(_framDatas._ddsDacParam[i].bias);
		_pTx->phase = SWAP16(_framDatas._ddsDacParam[i].phase);
			
		_pTx->crc = SWAP16(getCrc16WithTail((u8*)MSG_TX_BUF,SWAP16(_pTx->frameLen)));

		usb_sendMsg(MSG_TX_BUF,SWAP16(_pTx->frameLen));
		rt_thread_delay(5);
	}
}

void fun_ddsDacGetCalibParam()
{
	
		msgGetDacCalibParam* _pTx = (msgGetDacCalibParam*)MSG_TX_BUF;
		_pTx->msgHead = SWAP16(0x55aa);
		_pTx->frameLen = SWAP16(sizeof(msgGetDacCalibParam));
		_pTx->cmdId = _cmdId_ddsDacGetCalibParam;

	for(u8 i=0;i<4;i++)
	{		
		_pTx->_dacCalibDatasPointA[i].calibEnable = _framDatas._dacCalibDatasPointA[i].calibEnable;
		_pTx->_dacCalibDatasPointA[i].calibAnalog = SWAP32(_framDatas._dacCalibDatasPointA[i].calibAnalog);
		_pTx->_dacCalibDatasPointA[i].calibDigital = SWAP32(_framDatas._dacCalibDatasPointA[i].calibDigital);
		_pTx->_dacCalibDatasPointB[i].calibEnable = _framDatas._dacCalibDatasPointB[i].calibEnable;
		_pTx->_dacCalibDatasPointB[i].calibAnalog = SWAP32(_framDatas._dacCalibDatasPointB[i].calibAnalog);
		_pTx->_dacCalibDatasPointB[i].calibDigital = SWAP32(_framDatas._dacCalibDatasPointB[i].calibDigital);
	}
			
		_pTx->crc = SWAP16(getCrc16WithTail((u8*)MSG_TX_BUF,SWAP16(_pTx->frameLen)));

		usb_sendMsg(MSG_TX_BUF,SWAP16(_pTx->frameLen));
		rt_thread_delay(5);
}


void fun_msgGetInputIO(u8* rxData)
{
		msgUbyte * _pRx = (msgUbyte*)rxData;
		if(_pRx->ch > 8)return;

		msgUbyte* _pTx = (msgUbyte*)MSG_TX_BUF;
		_pTx->msgHead = SWAP16(0x55aa);
		_pTx->frameLen = SWAP16(sizeof(msgUbyte));
		_pTx->cmdId = _cmdId_getInputIO;
		_pTx->ch = _pRx->ch;
		_pTx->data = _dioParam.din[_pRx->ch];
		_pTx->crc = SWAP16(getCrc16WithTail((u8*)MSG_TX_BUF,SWAP16(_pTx->frameLen)));
		usb_sendMsg(MSG_TX_BUF,SWAP16(_pTx->frameLen));
}

void fun_msgGetIoAll()
{
		msgGetDioAll* _pTx = (msgGetDioAll*)MSG_TX_BUF;
		_pTx->msgHead = SWAP16(0x55aa);
		_pTx->frameLen = SWAP16(sizeof(msgGetDioAll));
		_pTx->cmdId = _cmdId_getIoAll;
		
		for(u8 i=0;i<8;i++)
		{
			_pTx->din[i] = _dioParam.din[i];
		}	
		for(u8 i=0;i<4;i++)
		{
			_pTx->dout[i] = _dioParam.dout[i];
			_pTx->pwmEnable[i] = _dioParam.pwmEnable[i];
		}
		
		for(u8 i=0;i<4;i++)
		{
			_pTx->pwmFreq[i] = SWAP16(_framDatas._pwmDatas[i].pwmFreq);
			_pTx->pwmDuty[i] = SWAP16(_framDatas._pwmDatas[i].pwmDuty);
			_pTx->pwmPulseNum[i] = SWAP16(_dioParam.pwmPulseNum[i]);
			_pTx->pwmAccUnit[i] = SWAP16(_framDatas._pwmDatas[i].pwmAccUnit);
		}
	
		_pTx->crc = SWAP16(getCrc16WithTail((u8*)MSG_TX_BUF,SWAP16(_pTx->frameLen)));
		usb_sendMsg(MSG_TX_BUF,SWAP16(_pTx->frameLen));
	
}

void fun_msgSetOutputIO(u8* rxData)
{
	msgUbyte * _pRx = (msgUbyte*)rxData;
	if(_pRx->ch > 8)return;
	if(_pRx->ch<4)
	{
		_dioParam.dout[_pRx->ch-1] = !(_pRx->data == 0);
	}
	else
	{
		_dioParam.pwmEnable[_pRx->ch-5] = !(_pRx->data == 0);
	}
}

void fun_msgSetPwmParam(u8* rxData)
{
	msgPwmParam * _pRx = (msgPwmParam*)rxData;
	if(_pRx->ch > 4)return;

	_framDatas._pwmDatas[_pRx->ch-1].pwmFreq = SWAP16(_pRx->pwmFreq);
	_framDatas._pwmDatas[_pRx->ch-1].pwmDuty = SWAP16(_pRx->pwmDuty);
	_dioParam.pwmPulseNum[_pRx->ch-1] = SWAP16(_pRx->pwmPulseNum);
	_framDatas._pwmDatas[_pRx->ch-1].pwmAccUnit = SWAP16(_pRx->pwmAccUnit);
			
	fram_write_datas();
	fram_read_datas();	
}

void fun_msgSetModbusAddr(u8* rxData)
{
		msgUbyte * _pRx = (msgUbyte*)rxData;
	
		_framDatas.deviceAddr = _pRx->data;
		fram_write_datas();
		fram_read_datas();	
}


void fun_msgSetModbusBauds(u8* rxData)
{
		msgULong * _pRx = (msgULong*)rxData;
	
		_framDatas.deviceBauds = SWAP32(_pRx->data);
		fram_write_datas();
		fram_read_datas();	
}

void fun_getSettingParam()
{
		msgGetSettingParam* _pTx = (msgGetSettingParam*)MSG_TX_BUF;
		_pTx->msgHead = SWAP16(0x55aa);
		_pTx->frameLen = SWAP16(sizeof(msgGetSettingParam));
		_pTx->cmdId = _cmdId_getSettingParam;
		
		_pTx->addr = _framDatas.deviceAddr;
		_pTx->bauds = _framDatas.deviceBauds;
		_pTx->deviceWorkMode = (_adcFunctionParam.deviceWorkMode == _deviceWorkMode_adcCalib);
		_pTx->RecordDelay =  _framDatas.RecordDelay;
		for(u8 i=0;i<8;i++)
		{
			_pTx->_adcCalibDatasPointA[i].calibEnable = _framDatas._adcCalibDatasPointA[i].calibEnable;
			_pTx->_adcCalibDatasPointA[i].calibDigital = SWAP32(_framDatas._adcCalibDatasPointA[i].calibDigital);
			_pTx->_adcCalibDatasPointA[i].calibAnalog = SWAP32(_framDatas._adcCalibDatasPointA[i].calibAnalog);
			_pTx->_adcCalibDatasPointB[i].calibEnable = _framDatas._adcCalibDatasPointB[i].calibEnable;
			_pTx->_adcCalibDatasPointB[i].calibDigital = SWAP32(_framDatas._adcCalibDatasPointB[i].calibDigital);
			_pTx->_adcCalibDatasPointB[i].calibAnalog = SWAP32(_framDatas._adcCalibDatasPointB[i].calibAnalog);
			_pTx->correctFactor[i] = SWAP32(_framDatas.correctFactor[i]);
			_pTx->calibZero[i] = SWAP32(_framDatas.calibZero[i]);
			_pTx->sensorUnit[i] = _framDatas.sensorUnit[i];
		}
		_pTx->serverIp[0] = _framDatas.serverIp[0];
		_pTx->serverIp[1] = _framDatas.serverIp[1];
		_pTx->serverIp[2] = _framDatas.serverIp[2];
		_pTx->serverIp[3] = _framDatas.serverIp[3];
	
		_pTx->serverPort = SWAP16(_framDatas.serverPort);
	
		_pTx->softVersion = SWAP32(_framDatas.softVersion);
		
		
		_pTx->crc = SWAP16(getCrc16WithTail((u8*)MSG_TX_BUF,SWAP16(_pTx->frameLen)));
		usb_sendMsg(MSG_TX_BUF,SWAP16(_pTx->frameLen));
	
}


void fun_setDdsDacCalibPoint1(u8* rxData)
{
		msgUWord * _pRx = (msgUWord*)rxData;
		if(_pRx->ch > 4)return;
		if(_pRx->ch == 0)return;
		if(_ddsDac.ddsDacWorkMode[_pRx->ch-1] != _ddsDacWorkMode_Calib)return;
	
		_framDatas._dacCalibDatasPointA[_pRx->ch-1].calibAnalog = SWAP16(_pRx->data);
		_framDatas._dacCalibDatasPointA[_pRx->ch-1].calibDigital = _ddsDac.dacCCR[_pRx->ch-1];
		_framDatas._dacCalibDatasPointA[_pRx->ch-1].calibEnable = 1;
	
		fram_write_datas();
		fram_read_datas();	
	
}


void fun_setDdsDacCalibPoint2(u8* rxData)
{
		msgUWord * _pRx = (msgUWord*)rxData;
		if(_pRx->ch > 4)return;
		if(_pRx->ch == 0)return;
		if(_ddsDac.ddsDacWorkMode[_pRx->ch-1] != _ddsDacWorkMode_Calib)return;
	
		_framDatas._dacCalibDatasPointB[_pRx->ch-1].calibAnalog = SWAP16(_pRx->data) ;
		_framDatas._dacCalibDatasPointB[_pRx->ch-1].calibDigital = _ddsDac.dacCCR[_pRx->ch-1] ;
		_framDatas._dacCalibDatasPointB[_pRx->ch-1].calibEnable = 1;
		fram_write_datas();
		fram_read_datas();	
	
}


void fun_clearDdsDacCalib(u8* rxData)
{
		msgUWord * _pRx = (msgUWord*)rxData;
		if(_pRx->ch > 4)return;
		if(_pRx->ch == 0)return;
		if(_ddsDac.ddsDacWorkMode[_pRx->ch-1] != _ddsDacWorkMode_Calib)return;

		_framDatas._dacCalibDatasPointA[_pRx->ch-1].calibEnable = 0;
		_framDatas._dacCalibDatasPointB[_pRx->ch-1].calibEnable = 0;
		_framDatas._dacCalibDatasPointA[_pRx->ch-1].calibDigital = 0;
		_framDatas._dacCalibDatasPointB[_pRx->ch-1].calibDigital = 0;
		_framDatas._dacCalibDatasPointA[_pRx->ch-1].calibAnalog = 0;
		_framDatas._dacCalibDatasPointB[_pRx->ch-1].calibAnalog = 0;
		fram_write_datas();
		fram_read_datas();	
	
}


//设置页面adc标定
void fun_setAdcCalibPoint1(u8* rxData)
{
		msgULong * _pRx = (msgULong*)rxData;
		if(_pRx->ch > 8)return;
		if(_pRx->ch == 0)return;
		if(_adcFunctionParam.deviceWorkMode  != _deviceWorkMode_adcCalib)return;
	
			int32 sumTotal = 0;
			for(u16 j=0;j<256;j++)
			{
				sumTotal+=_uadc.getAdc_Buf256[_pRx->ch-1][j];
			}
		
		_framDatas._adcCalibDatasPointA[_pRx->ch-1].calibAnalog = SWAP32(_pRx->data);
		_framDatas._adcCalibDatasPointA[_pRx->ch-1].calibDigital = sumTotal;
		_framDatas._adcCalibDatasPointA[_pRx->ch-1].calibEnable = 1;
	
		fram_write_datas();
		fram_read_datas();	
	
}


void fun_setAdcCalibPoint2(u8* rxData)
{
		msgULong * _pRx = (msgULong*)rxData;
		if(_pRx->ch > 8)return;
		if(_pRx->ch == 0)return;
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_adcCalib)return;
	
			u32 sumTotal = 0;
			for(u16 j=0;j<256;j++)
			{
				sumTotal+=_uadc.getAdc_Buf256[_pRx->ch-1][j];
			}

		_framDatas._adcCalibDatasPointB[_pRx->ch-1].calibAnalog = SWAP32(_pRx->data);
		_framDatas._adcCalibDatasPointB[_pRx->ch-1].calibDigital = sumTotal;
		_framDatas._adcCalibDatasPointB[_pRx->ch-1].calibEnable = 1;
		fram_write_datas();
		fram_read_datas();	
	
}


void fun_clearAdcCalib(u8* rxData)
{
		msgUWord * _pRx = (msgUWord*)rxData;
		if(_pRx->ch > 8)return;
		if(_pRx->ch == 0)return;
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_adcCalib)return;

		_framDatas._adcCalibDatasPointA[_pRx->ch-1].calibEnable = 0;
		_framDatas._adcCalibDatasPointA[_pRx->ch-1].calibAnalog = 0;
		_framDatas._adcCalibDatasPointA[_pRx->ch-1].calibDigital = 0;

		_framDatas._adcCalibDatasPointB[_pRx->ch-1].calibEnable = 0;
		_framDatas._adcCalibDatasPointB[_pRx->ch-1].calibAnalog = 0;
		_framDatas._adcCalibDatasPointB[_pRx->ch-1].calibDigital = 0;		
		fram_write_datas();
		fram_read_datas();	
	
}

void fun_enterAdcCalibMode(u8* rxData)
{
		msgUbyte * _pRx = (msgUbyte*)rxData;

		if(_adcFunctionParam.deviceWorkMode == _deviceWorkMode_Stop)
		{
			if(_pRx->data == 1)
			{
				_adcFunctionParam.deviceWorkMode = _deviceWorkMode_adcCalib;
			}
		}
		else if(_adcFunctionParam.deviceWorkMode == _deviceWorkMode_adcCalib)
		{
			if(_pRx->data == 0)
			{
				_adcFunctionParam.deviceWorkMode = _deviceWorkMode_Stop;
			}
		}
}

void fun_setIpAndPort(u8* rxData)
{
		msgSetIpAndPort * _pRx = (msgSetIpAndPort*)rxData;


		_framDatas.serverIp[0] = _pRx->serverIp[0] ;
		_framDatas.serverIp[1] = _pRx->serverIp[1] ;
		_framDatas.serverIp[2] = _pRx->serverIp[2] ;
		_framDatas.serverIp[3] = _pRx->serverIp[3] ;
	
		_framDatas.serverPort = SWAP16(_pRx->serverPort);

		fram_write_datas();
		fram_read_datas();	
}

void fun_getIpAndPort(u8* rxData)
{
		msgSetIpAndPort* _pTx = (msgSetIpAndPort*)MSG_TX_BUF;
		_pTx->msgHead = SWAP16(0x55aa);
		_pTx->frameLen = SWAP16(sizeof(msgSetIpAndPort));
		_pTx->cmdId = _cmdId_getIpAndPort;
		
		_pTx->serverIp[0] = _framDatas.serverIp[0];
		_pTx->serverIp[1] = _framDatas.serverIp[1];
		_pTx->serverIp[2] = _framDatas.serverIp[2];
		_pTx->serverIp[3] = _framDatas.serverIp[3];
	
		_pTx->serverPort = SWAP16(_framDatas.serverPort);

		_pTx->crc = SWAP16(getCrc16WithTail((u8*)MSG_TX_BUF,SWAP16(_pTx->frameLen)));
		usb_sendMsg(MSG_TX_BUF,SWAP16(_pTx->frameLen));
	
}



void fun_setAdcSignalType(u8* rxData)
{
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop){
		return;
		}
		msgUbyte * _pRx = (msgUbyte*)rxData;

		_framDatas._adcParam.adcSignalType = _pRx->data;

		fram_write_datas();
		fram_read_datas();	
}


void fun_setCorrectFactor(u8* rxData)
{
		msgULong * _pRx = (msgULong*)rxData;
		if(_pRx->ch > 8)return;
		if(_pRx->ch == 0)return;
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_adcCalib)return;
	
		_framDatas.correctFactor[_pRx->ch-1] = SWAP32(_pRx->data);

		fram_write_datas();
		fram_read_datas();	
}

void fun_setCalibZero(u8* rxData)
{
		msgULong * _pRx = (msgULong*)rxData;
		if(_pRx->ch > 8)return;
		if(_pRx->ch == 0)return;
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_adcCalib)return;
	
		_framDatas.calibZero[_pRx->ch-1] = SWAP32(_pRx->data);

		fram_write_datas();
		fram_read_datas();	
}

void fun_sramAdutoTrigEnable(u8* rxData)
{
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop){
			return;
		}
		
		msgUbyte * _pRx = (msgUbyte*)rxData;
		_framDatas._adcParam.sramAdutoTrigEnable = _pRx->data ;
		fram_write_datas();
		fram_read_datas();
}


void fun_msgGetCalibVolt()
{
	//非校准模式无法读取
	if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_adcCalib){
			return;
		}

	msgGetCalibVolt* _pTx = (msgGetCalibVolt*)MSG_TX_BUF;
	_pTx->msgHead = SWAP16(0x55aa);
	_pTx->cmdId = _cmdId_getCalibVolt;
	_pTx->frameLen = SWAP16(sizeof(msgGetCalibVolt));
	
	_pTx->adc_ch_Enable = _framDatas._adcParam.adc_ch_Enable;
	_pTx->adc_diff_Enable = _framDatas._adcParam.adc_diff_Enable;
	_pTx->adcRange = _framDatas._adcParam.adcRange;
	
		//计算adc值, 读取一次计算一次, 节省资源,提高实时性
		for(u8 i=0;i<8;i++)
		{
			int32 sumTotal = 0;
			for(u16 j=0;j<256;j++)
			{
				sumTotal+=_uadc.getAdc_Buf256[i][j];
			}
			_pTx->data[i] = SWAP32(sumTotal);
		}
	
	_pTx->crc = SWAP16(getCrc16WithTail((u8*)MSG_TX_BUF,SWAP16(_pTx->frameLen)));
	
	usb_sendMsg(MSG_TX_BUF,SWAP16(_pTx->frameLen));
}

void fun_setRecordDelay(u8* rxData)
{
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop){
			return;
		}
		
		msgUbyte * _pRx = (msgUbyte*)rxData;
		_framDatas.RecordDelay = _pRx->data ;
		fram_write_datas();
		fram_read_datas();
}


void fun_setSensorUnit(u8* rxData)
{
		if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_adcCalib){
			return;
		}
		
		msgUbyte * _pRx = (msgUbyte*)rxData;
		if(_pRx->ch > 8)return;
		if(_pRx->ch == 0)return;

		_framDatas.sensorUnit[_pRx->ch - 1] = _pRx->data ;
		fram_write_datas();
		fram_read_datas();
}

void fun_getSoftVersion()
{
		msgULong* _pTx = (msgULong*)MSG_TX_BUF;
		_pTx->msgHead = SWAP16(0x55aa);
		_pTx->frameLen = SWAP16(sizeof(msgULong));
		_pTx->cmdId = _cmdId_getSoftVersion;
		
		_pTx->data = SWAP32(_framDatas.softVersion);



		_pTx->crc = SWAP16(getCrc16WithTail((u8*)MSG_TX_BUF,SWAP16(_pTx->frameLen)));
		usb_sendMsg(MSG_TX_BUF,SWAP16(_pTx->frameLen));
	
}

void fun_setAdcRange(u8* rxData)
{
			if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop){
			return;
		}
		msgUbyte * _pRx = (msgUbyte*)rxData;

		_framDatas._adcParam.adcRange = _pRx->data;

		fram_write_datas();
		fram_read_datas();	
}

//开始处理USB数据
void fun_msgProcess_task(u8* rxData)
{
		msgHead *_pRx = (msgHead*)rxData;
		HAL_GPIO_TogglePin(LED_USB_GPIO_Port,LED_USB_Pin);
		if(!checkCrc16WithTail((u8*)rxData,SWAP16(_pRx->frameLen)))
		{
			return;
		}

		if(_pRx->msgHead != SWAP16(0x55aa))
		{
			//如果起始帧不为0x55aa, 则说明报文受污染, 丢弃
		}
		else
		{
			if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop){
				_adcFunctionParam.RecentConsecutive_initFlag = 1;
			}
				
			switch(_pRx->cmdId)
			{

				//数字输入
					case _cmdId_getIoAll: fun_msgGetIoAll();
					break;
				
					case _cmdId_getInputIO: fun_msgGetInputIO(rxData);
					break;

				//数字输出
					case _cmdId_setOutputIO: fun_msgSetOutputIO(rxData);fun_msgGetIoAll();
					break;
				
				case _cmdId_setPwmParam:fun_msgSetPwmParam(rxData);fun_msgGetIoAll();
					break;


				//设置adc采样范围
				case _cmdId_setAdcRange: fun_setAdcRange(rxData);fun_getAdcParam();
					break;

				case _cmdId_setAdcSignalType: fun_setAdcSignalType(rxData);fun_getAdcParam();
					break;
					
				case _cmdId_setAdc_chEnable: fun_msgSetAdcChState(rxData);fun_getAdcParam();
					break;

				case _cmdId_setAdc_diffEnable: fun_msgSetAdcDiffState(rxData);fun_getAdcParam();
					break;

				case _cmdId_getDeviceParam: fun_getAdcParam();
					break;

				case _cmdId_setAdc_waveEnable_flag:fun_msgSetWaveEnable();
					break;
					

				case _cmdId_setAdc_trigCh:fun_msgSetTrigCh(rxData);fun_getAdcParam();
					break;

				case _cmdId_setAdc_samplingRate:fun_msgSetAdcSamplingRate(rxData);fun_getAdcParam();
					break;

				case _cmdId_setAdc_trigValue:fun_msgSetAdcTrigValue(rxData);fun_getAdcParam();
					break;
				
				case _cmdId_getAdcValue:fun_msgGetAdcValue();
					break;
				
				//flash记录仪
				case _cmdId_startFlashRecord:fun_msgStartFlashRecord(rxData);
					break;
				
				case _cmdId_stopFlashRecord:fun_msgStopFlashRecord();
					break;
					
				case _cmdId_readFlashRecordDatas:fun_msgReadFlashRecordDatas();
					break;


				//SRAM记录仪
				case _cmdId_startSramRecord:fun_msgStartSramRecord(rxData);fun_getAdcParam();
					break;

				case _cmdId_stopSramRecord:fun_msgStopSramRecord();
					break;

				case _cmdId_getSramRecordDatas:fun_getAdcParam();fun_msgReadSramRecordDatas();
					break;
									
				//在线记录仪
				case _cmdId_startOnlineRecord:fun_msgStartOnlineRecord(rxData);
					break;

				case _cmdId_stopOnlineRecord:fun_msgStopOnlineRecord();
					break;

				//连续续记录仪
				case _cmdId_readRecentConsecutiveDatas:fun_readRecentConsecutiveDatas();
					break;

				//DDS信号发生器
				case _cmdId_setDdsDacParam:fun_msgSetDdsDacParam(rxData);fun_msgGetDdsDacParam();
					break;

				case _cmdId_setDdsDacWorkMode:fun_msgSetDdsDacWorkMode(rxData);fun_msgGetDdsDacParam();
					break;

				case _cmdId_setDdsDacDatas:fun_msgSetDdsDatas(rxData);fun_msgGetDdsDacParam();
					break;

				case _cmdId_ddsDacGetParamTotal:fun_msgGetDdsDacParam();fun_ddsDacGetCalibParam();
					break;
					
				case _cmdId_ddsDacCalibPoint1:fun_setDdsDacCalibPoint1(rxData);fun_ddsDacGetCalibParam();
					break;
					
				case _cmdId_ddsDacCalibPoint2:fun_setDdsDacCalibPoint2(rxData);fun_ddsDacGetCalibParam();
					break;
					
				case _cmdId_ddsDacClearCalib:fun_clearDdsDacCalib(rxData);fun_ddsDacGetCalibParam();
					break;
					
				case _cmdId_ddsDacGetCalibParam:fun_ddsDacGetCalibParam();
					break;
					
					
				//设置页面
		
				case _cmdId_getSettingParam: fun_getSettingParam();
					break;
					
				case _cmdId_settingAdcCalibPoint1:fun_setAdcCalibPoint1(rxData);fun_getSettingParam();
					break;
					
				case _cmdId_settingAdcCalibPoint2:fun_setAdcCalibPoint2(rxData);fun_getSettingParam();
					break;
					
				case _cmdId_settingClearAdcCalibDatas:fun_clearAdcCalib(rxData);fun_getSettingParam();
					break;
					
				case _cmdId_settingSetAdcCalibMode:fun_enterAdcCalibMode(rxData);fun_getSettingParam();
					break;
					
				case _cmdId_setIpAndPort:fun_setIpAndPort(rxData);fun_getSettingParam();
					break;
					
				case _cmdId_getIpAndPort:fun_getIpAndPort(rxData);
					break;
					
				case _cmdId_setDeviceAddr:fun_msgSetModbusAddr(rxData);fun_getSettingParam();
					break;
					
				case _cmdId_setDeviceBauds:fun_msgSetModbusBauds(rxData);fun_getSettingParam();
					break;
					
					
					
				//修正系数 修正值
				case _cmdId_setCorrectFactor:fun_setCorrectFactor(rxData);fun_getSettingParam();
					break;
					
				case _cmdId_setCalibZero:fun_setCalibZero(rxData);fun_getSettingParam();
					break;
					
				case _cmdId_sramAdutoTrigEnable: fun_sramAdutoTrigEnable(rxData);
					break;
					
				case _cmdId_getCalibVolt:fun_msgGetCalibVolt();
					break;
									
				case _cmdId_setRecordDelay: fun_setRecordDelay(rxData);fun_getSettingParam();
					break;
					
				case _cmdId_setSensorUnit: fun_setSensorUnit(rxData);fun_getSettingParam();
					break;
					
				case _cmdId_getSoftVersion: fun_getSoftVersion();fun_getSettingParam();
					break;
					
				default:break;
			}
		}
}

void usbAutoUpload_thread_task()
{
		if(_dioParam.uploadFinshFlag == 1)
		{
			fun_msgGetIoAll();
			_dioParam.uploadFinshFlag = 0;
		}
}
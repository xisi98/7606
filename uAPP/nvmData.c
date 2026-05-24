
#include "main.h"
#pragma pack(1)

framDatas _framDatas;

void nvm_data_init(void)
{	
		W25QXX_Init();
		rt_thread_delay(10);
		fram_read_datas();	
		rt_thread_delay(10);
}



////////////////////////////////////////////
////////////////////////////////////////////
////////////////////////////////////////////


void fram_write_datas(void)
{
    FramWrite((u8*)&_framDatas,FRAM_BASE_ADDR,FRAM_DATA_LENGTH);
}


void fram_read_datas(void)
{
		//读取fram中数据到RAM
		FramRead((u8*)&_framDatas,FRAM_BASE_ADDR,FRAM_DATA_LENGTH);
		 
		
		if(_framDatas.softVersion != 0x00100001)
		{
				_framDatas.softVersion = 0x00100001;
				_framDatas.deviceAddr = 1;
				_framDatas.serverIp[0] = 192;
				_framDatas.serverIp[1] = 168;
				_framDatas.serverIp[2] = 100;
				_framDatas.serverIp[3] = 100;
				_framDatas.serverPort = 502;
			
				_framDatas._adcParam.adc_ch_Enable = 0xff;
				_framDatas._adcParam.adc_diff_Enable = 0;
				_framDatas._adcParam.trig_Ch = 1;
				_framDatas._adcParam.samplingRate = 10000;
				_framDatas._adcParam.trigValue = 32768;
				_framDatas._adcParam.flashRecordIntervalTime = 1;
				_framDatas._adcParam.sramRecordMaxTime = 2000;
			
				_framDatas._adcParam.flashRecordStartSector = 0;
				_framDatas._adcParam.flashRecordLastSector = 0;
				_framDatas._adcParam.sramAdutoTrigEnable = 0;
				_framDatas.RecordDelay = 5;
			
			
				for(u8 i=0;i<8;i++)
				{
					_framDatas._adcCalibDatasPointA[i].calibEnable = 0;
					_framDatas._adcCalibDatasPointA[i].calibDigital = 0;
					_framDatas._adcCalibDatasPointA[i].calibAnalog = 0;
					
					_framDatas._adcCalibDatasPointB[i].calibEnable = 0;
					_framDatas._adcCalibDatasPointB[i].calibDigital = 0;
					_framDatas.correctFactor[i] = 100000;
					_framDatas.calibZero[i] = 0;
					_framDatas.sensorUnit[i] = 0;

				}
			
			
			for(u8 i=0;i<4;i++)
			{
				_framDatas._ddsDacParam[i].freq = 10;
				_framDatas._ddsDacParam[i].volt = 2000;
				_framDatas._ddsDacParam[i].duty = 5000;
				_framDatas._ddsDacParam[i].bias = 2000;
				_framDatas._ddsDacParam[i].phase = 90*(i);
				
				_framDatas._pwmDatas[i].pwmFreq = 1000;
				_framDatas._pwmDatas[i].pwmDuty = 1000;
				_framDatas._pwmDatas[i].pwmAccUnit = 100;

				_framDatas._dacCalibDatasPointA[i].calibEnable = 0;
				_framDatas._dacCalibDatasPointA[i].calibDigital = 0;
				_framDatas._dacCalibDatasPointA[i].calibAnalog = 0;

				_framDatas._dacCalibDatasPointB[i].calibEnable = 0;
				_framDatas._dacCalibDatasPointB[i].calibDigital = 0;
				_framDatas._dacCalibDatasPointB[i].calibAnalog = 0;
			}
			
			_framDatas._ddsDacParam[0].volt = 1500;
			
				fram_write_datas();
				fram_read_datas();
		}
		
		
		_framDatas.deviceAddr = _framDatas.deviceAddr == 0 ? 1 : _framDatas.deviceAddr;

		_framDatas._adcParam.samplingRate = _framDatas._adcParam.samplingRate > 40000? 40000: _framDatas._adcParam.samplingRate;		
		
		for(u8 i=0;i<4;i++)
		{
			_framDatas._ddsDacParam[i].freq = _framDatas._ddsDacParam[i].freq > 100? 100: _framDatas._ddsDacParam[i].freq;
			_framDatas._pwmDatas[i].pwmAccUnit = _framDatas._pwmDatas[i].pwmAccUnit == 0 ? 1 : _framDatas._pwmDatas[i].pwmAccUnit;
			_framDatas._pwmDatas[i].pwmFreq = _framDatas._pwmDatas[i].pwmFreq == 0 ? 1 : _framDatas._pwmDatas[i].pwmFreq;
			_framDatas._pwmDatas[i].pwmFreq = _framDatas._pwmDatas[i].pwmFreq > 5000 ? 5000 : _framDatas._pwmDatas[i].pwmFreq;
			_framDatas._pwmDatas[i].pwmDuty = _framDatas._pwmDatas[i].pwmDuty > 1000 ? 1000 : _framDatas._pwmDatas[i].pwmDuty;
		}

		if((_framDatas.deviceBauds != 9600)
			&&(_framDatas.deviceBauds != 38400)
			&&(_framDatas.deviceBauds != 115200)
		&&(_framDatas.deviceBauds != 19200)
		&&(_framDatas.deviceBauds != 187500))
		{
			_framDatas.deviceBauds = 9600;
		}

}

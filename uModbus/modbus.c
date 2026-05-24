#include "main.h"
#pragma pack(1)

MODBUS _modbus;

double getCalibAdcDatas(u8 widthByte, byte ch, s32 data);

double calc_adcCalibData(double data, double d1, double a1, double d2, double a2);

int getModbusDataLen(int num) 
{
    return (num - 1) / 8 + 1;
}

void modbus_getDeviceDatas(void)
{
		
	_modbus._CoilsOutPut.Dout[0] = (_dioParam.dout[0]<<0)
													+(_dioParam.dout[1]<<1)
													+(_dioParam.dout[2]<<2)
													+(_dioParam.dout[3]<<3)
													+(_dioParam.pwmEnable[0]<<4)
													+(_dioParam.pwmEnable[1]<<5)
													+(_dioParam.pwmEnable[2]<<6)
													+(_dioParam.pwmEnable[3]<<7);
	
	_modbus._CoilsOutPut.Dout[1] = _framDatas._adcParam.adc_ch_Enable;
	_modbus._CoilsOutPut.Dout[2] = _framDatas._adcParam.adcRange&0x01;
	_modbus._CoilsOutPut.Dout[3] = _framDatas._adcParam.adc_diff_Enable;
	
	_modbus._discreteInput.din[0] = (_dioParam.din[0]<<0)
													+(_dioParam.din[1]<<1)
													+(_dioParam.din[2]<<2)
													+(_dioParam.din[3]<<3)
													+(_dioParam.din[4]<<4)
													+(_dioParam.din[5]<<5)
													+(_dioParam.din[6]<<6)
													+(_dioParam.din[7]<<7);

		for(u8 i=0;i<8;i++)
		{
			u32 sumTotal = 0;
			for(u16 j=0;j<256;j++)
			{
				sumTotal+=_uadc.getAdc_Buf256[i][j];
			}
			_uadc.getAdcFilter16[i] = sumTotal/256;
			_uadc.getAdcFilter24[i] = sumTotal;
		}
		
		if(_framDatas._adcParam.adcRange&0x01)
		{
			for(u8 i=0;i<8;i++)
			{
				int16 adcInt16 = (int16)_uadc.getAdcFilter16[i];
				_modbus._inputReg.adc_mV_Data16[i] = adcInt16  / 3.2768;
				_modbus._inputReg.adc_uA_Data16[i] = adcInt16  / 3.2768 / 240 * 1000;
				
				int32 adcInt24 = (int32)_uadc.getAdcFilter24[i];
				_modbus._inputReg.adc_uV_Data24[i] = adcInt24  / 0.8388608/10;

			}
		}
		else
		{
			for(u8 i=0;i<8;i++)
			{
				int16 adcInt16 = (int16)_uadc.getAdcFilter16[i];
				_modbus._inputReg.adc_mV_Data16[i] = adcInt16  / 6.5563;
				_modbus._inputReg.adc_uA_Data16[i] = adcInt16  / 6.5563 / 240 * 1000;
				
				int32 adcInt24 = (int32)_uadc.getAdcFilter24[i];
				_modbus._inputReg.adc_uV_Data24[i] = adcInt24  / 1.6777216/10;
			}
		}
		
		for(u8 i=0;i<8;i++)
		{
			_modbus._inputReg.adcData24[i] = (_uadc.getAdcFilter24[i]);
		}

		//根据标定计算输出值
			for(u8 i=0;i<8;i++)
		{
			_modbus._inputReg.adc_calibData[i] = getCalibAdcDatas(3,i,_uadc.getAdcFilter24[i])*100000;
			_modbus._holdReg.correctFactor[i] = _framDatas.correctFactor[i];
			_modbus._holdReg.calibZero[i] = _framDatas.calibZero[i];
		}
		
		
	 _modbus._holdReg.dacWaveMode1 = _ddsDac.ddsDacWorkMode[0];
	 _modbus._holdReg.dacFreq1 = _framDatas._ddsDacParam[0].freq;
	 _modbus._holdReg.dacVolt1 = _framDatas._ddsDacParam[0].volt;
	 _modbus._holdReg.dacDuty1 = _framDatas._ddsDacParam[0].duty;
	 _modbus._holdReg.dacBias1 = _framDatas._ddsDacParam[0].bias;
	 _modbus._holdReg.dacGain1 = _framDatas._ddsDacParam[0].phase;

	 _modbus._holdReg.dacWaveMode2 = _ddsDac.ddsDacWorkMode[1];
	 _modbus._holdReg.dacFreq2 = _framDatas._ddsDacParam[1].freq;
	 _modbus._holdReg.dacVolt2 = _framDatas._ddsDacParam[1].volt;
	 _modbus._holdReg.dacDuty2 = _framDatas._ddsDacParam[1].duty;
	 _modbus._holdReg.dacBias2 = _framDatas._ddsDacParam[1].bias;
	 _modbus._holdReg.dacGain2 = _framDatas._ddsDacParam[1].phase;

	 _modbus._holdReg.dacWaveMode3 = _ddsDac.ddsDacWorkMode[2];
	 _modbus._holdReg.dacFreq3 = _framDatas._ddsDacParam[2].freq;
	 _modbus._holdReg.dacVolt3 = _framDatas._ddsDacParam[2].volt;
	 _modbus._holdReg.dacDuty3 = _framDatas._ddsDacParam[2].duty;
	 _modbus._holdReg.dacBias3 = _framDatas._ddsDacParam[2].bias;
	 _modbus._holdReg.dacGain3 = _framDatas._ddsDacParam[2].phase;

	 _modbus._holdReg.dacWaveMode4 = _ddsDac.ddsDacWorkMode[3];
	 _modbus._holdReg.dacFreq4 = _framDatas._ddsDacParam[3].freq;
	 _modbus._holdReg.dacVolt4 = _framDatas._ddsDacParam[3].volt;
	 _modbus._holdReg.dacDuty4 = _framDatas._ddsDacParam[3].duty;
	 _modbus._holdReg.dacBias4 = _framDatas._ddsDacParam[3].bias;
	 _modbus._holdReg.dacGain4 = _framDatas._ddsDacParam[3].phase;

	 _modbus._holdReg.pwmFreq1 = _framDatas._pwmDatas[0].pwmFreq;
	 _modbus._holdReg.pwmDuty1 = _framDatas._pwmDatas[0].pwmDuty;
	 _modbus._holdReg.pwmPulseNum1 = _dioParam.pwmPulseNum[0];
	 _modbus._holdReg.pwmAccUnit1 = _framDatas._pwmDatas[0].pwmAccUnit;

	 _modbus._holdReg.pwmFreq2 = _framDatas._pwmDatas[1].pwmFreq;
	 _modbus._holdReg.pwmDuty2 = _framDatas._pwmDatas[1].pwmDuty;
	 _modbus._holdReg.pwmPulseNum2 = _dioParam.pwmPulseNum[1];
	 _modbus._holdReg.pwmAccUnit2 = _framDatas._pwmDatas[1].pwmAccUnit;

	 _modbus._holdReg.pwmFreq3 = _framDatas._pwmDatas[2].pwmFreq;
	 _modbus._holdReg.pwmDuty3 = _framDatas._pwmDatas[2].pwmDuty;
	 _modbus._holdReg.pwmPulseNum3 = _dioParam.pwmPulseNum[2];
	 _modbus._holdReg.pwmAccUnit3 = _framDatas._pwmDatas[2].pwmAccUnit;

	 _modbus._holdReg.pwmFreq4 = _framDatas._pwmDatas[3].pwmFreq;
	 _modbus._holdReg.pwmDuty4 = _framDatas._pwmDatas[3].pwmDuty;
	 _modbus._holdReg.pwmPulseNum4 = _dioParam.pwmPulseNum[3];
	 _modbus._holdReg.pwmAccUnit4 = _framDatas._pwmDatas[3].pwmAccUnit;
}

void modbus_setDeviceDatas(void)
{
	if(_adcFunctionParam.deviceWorkMode != _deviceWorkMode_Stop
		&&_adcFunctionParam.deviceWorkMode != _deviceWorkMode_adcCalib
	){
		return;
	}
	
	for (u16 i = 0; i < 4; i++) 
	{
		_dioParam.dout[i] = (_modbus._CoilsOutPut.Dout[0] >> i)&0x01;
	}
	
	for (u16 i = 0; i < 4; i++) 
	{
		_dioParam.pwmEnable[i] = (_modbus._CoilsOutPut.Dout[0] >> (i+4))&0x01;
	}

	//应答 //判断_frame数据是否变化, 如果变化则重新写入
	_framDatas._adcParam.adc_ch_Enable = _modbus._CoilsOutPut.Dout[1];
	_framDatas._adcParam.adcRange = _modbus._CoilsOutPut.Dout[2]&0x01;
	_framDatas._adcParam.adc_diff_Enable = _modbus._CoilsOutPut.Dout[3];

  _ddsDac.ddsDacWorkMode[0] =	_modbus._holdReg.dacWaveMode1;
	_framDatas._ddsDacParam[0].freq = _modbus._holdReg.dacFreq1;
	_framDatas._ddsDacParam[0].volt = _modbus._holdReg.dacVolt1;
	_framDatas._ddsDacParam[0].duty = _modbus._holdReg.dacDuty1;
	_framDatas._ddsDacParam[0].bias = _modbus._holdReg.dacBias1;
	_framDatas._ddsDacParam[0].phase = _modbus._holdReg.dacGain1;
	
  _ddsDac.ddsDacWorkMode[1] =	_modbus._holdReg.dacWaveMode2;
	_framDatas._ddsDacParam[1].freq = _modbus._holdReg.dacFreq2;
	_framDatas._ddsDacParam[1].volt = _modbus._holdReg.dacVolt2;
	_framDatas._ddsDacParam[1].duty = _modbus._holdReg.dacDuty2;
	_framDatas._ddsDacParam[1].bias = _modbus._holdReg.dacBias2;
	_framDatas._ddsDacParam[1].phase = _modbus._holdReg.dacGain2;
	
  _ddsDac.ddsDacWorkMode[2] =	_modbus._holdReg.dacWaveMode3;
	_framDatas._ddsDacParam[2].freq = _modbus._holdReg.dacFreq3;
	_framDatas._ddsDacParam[2].volt = _modbus._holdReg.dacVolt3;
	_framDatas._ddsDacParam[2].duty = _modbus._holdReg.dacDuty3;
	_framDatas._ddsDacParam[2].bias = _modbus._holdReg.dacBias3;
	_framDatas._ddsDacParam[2].phase = _modbus._holdReg.dacGain3;
	
  _ddsDac.ddsDacWorkMode[3] =	_modbus._holdReg.dacWaveMode4;
	_framDatas._ddsDacParam[3].freq = _modbus._holdReg.dacFreq4;
	_framDatas._ddsDacParam[3].volt = _modbus._holdReg.dacVolt4;
	_framDatas._ddsDacParam[3].duty = _modbus._holdReg.dacDuty4;
	_framDatas._ddsDacParam[3].bias = _modbus._holdReg.dacBias4;
	_framDatas._ddsDacParam[3].phase = _modbus._holdReg.dacGain4;

	_framDatas._pwmDatas[0].pwmFreq = _modbus._holdReg.pwmFreq1;
	_framDatas._pwmDatas[0].pwmDuty = _modbus._holdReg.pwmDuty1;
	_dioParam.pwmPulseNum[0] = _modbus._holdReg.pwmPulseNum1;
	_framDatas._pwmDatas[0].pwmAccUnit = _modbus._holdReg.pwmAccUnit1;

	_framDatas._pwmDatas[1].pwmFreq = _modbus._holdReg.pwmFreq2;
	_framDatas._pwmDatas[1].pwmDuty = _modbus._holdReg.pwmDuty2;
	_dioParam.pwmPulseNum[1] = _modbus._holdReg.pwmPulseNum2;
	_framDatas._pwmDatas[1].pwmAccUnit = _modbus._holdReg.pwmAccUnit2;

	_framDatas._pwmDatas[2].pwmFreq = _modbus._holdReg.pwmFreq3;
	_framDatas._pwmDatas[2].pwmDuty = _modbus._holdReg.pwmDuty3;
	_dioParam.pwmPulseNum[2] = _modbus._holdReg.pwmPulseNum3;
	_framDatas._pwmDatas[2].pwmAccUnit = _modbus._holdReg.pwmAccUnit3;

	_framDatas._pwmDatas[3].pwmFreq = _modbus._holdReg.pwmFreq4;
	_framDatas._pwmDatas[3].pwmDuty = _modbus._holdReg.pwmDuty4;
	_dioParam.pwmPulseNum[3] = _modbus._holdReg.pwmPulseNum4;
	_framDatas._pwmDatas[3].pwmAccUnit = _modbus._holdReg.pwmAccUnit4;

	for(u8 i=0;i<8;i++)
	{
		_framDatas.correctFactor[i] = (s32)_modbus._holdReg.correctFactor[i];
		_framDatas.calibZero[i] = (s32)_modbus._holdReg.calibZero[i];
	}
	
	fram_write_datas();
	fram_read_datas();
}

double calc_adcCalibData(double data, double d1, double a1, double d2, double a2)
{
	double result = (((data - d1) * (a2 - a1)  / (d2 - d1))  + a1);
	return result;
}

double getCalibAdcDatas(u8 widthByte, u8 ch, s32 data)
{
    double adcFloat = 0;
    if (widthByte == 1)
    {
        if ((_framDatas._adcCalibDatasPointA[ch].calibEnable == 1) && (_framDatas._adcCalibDatasPointB[ch].calibEnable == 1))
        {
            adcFloat = calc_adcCalibData(data * 65536,
                _framDatas._adcCalibDatasPointA[ch].calibDigital,
                _framDatas._adcCalibDatasPointA[ch].calibAnalog,
                _framDatas._adcCalibDatasPointB[ch].calibDigital,
                _framDatas._adcCalibDatasPointB[ch].calibAnalog
                ) * 0.00001;    //虚拟浮点数
        }
        else
        {
            if (_framDatas._adcParam.adcRange)
            {
                adcFloat = (data) * 10.0 / 128.0;
            }
            else
            {
                adcFloat = (data) * 5.0 / 128.0 ;
            }
        }
				 adcFloat = adcFloat * (_framDatas.correctFactor[ch] * 0.00001) + (_framDatas.calibZero[ch] * 0.00001);
    }
    else if (widthByte == 2)
    {
        if ((_framDatas._adcCalibDatasPointA[ch].calibEnable == 1) && (_framDatas._adcCalibDatasPointB[ch].calibEnable == 1))
        {
            adcFloat = calc_adcCalibData(data * 256,
                _framDatas._adcCalibDatasPointA[ch].calibDigital,
                _framDatas._adcCalibDatasPointA[ch].calibAnalog,
                _framDatas._adcCalibDatasPointB[ch].calibDigital,
                _framDatas._adcCalibDatasPointB[ch].calibAnalog
                ) * 0.00001;    //虚拟浮点数
        }
        else
        {
            if (_framDatas._adcParam.adcRange)
            {
                adcFloat = (data) * 10.0 / 32768.0;
            }
            else
            {
                adcFloat = (data) * 5.0 / 32768.0;
            }
        }
				 adcFloat = adcFloat * (_framDatas.correctFactor[ch] * 0.00001) + (_framDatas.calibZero[ch] * 0.00001);
    }
    else if (widthByte == 3)
    {
        if ((_framDatas._adcCalibDatasPointA[ch].calibEnable == 1) && (_framDatas._adcCalibDatasPointB[ch].calibEnable == 1))
        {
            adcFloat = calc_adcCalibData(data,
                _framDatas._adcCalibDatasPointA[ch].calibDigital,
                _framDatas._adcCalibDatasPointA[ch].calibAnalog,
                _framDatas._adcCalibDatasPointB[ch].calibDigital,
                _framDatas._adcCalibDatasPointB[ch].calibAnalog
                ) * 0.00001;    //虚拟浮点数
        }
        else
        {
            if (_framDatas._adcParam.adcRange)
            {
                adcFloat = (data) * 10.0 / 8388608.0;
            }
            else
            {
                adcFloat = (data) * 5.0 / 8388608.0;
            }
        }
				 adcFloat = adcFloat * (_framDatas.correctFactor[ch] * 0.00001) + (_framDatas.calibZero[ch] * 0.00001);
    }

    if (_framDatas._adcParam.adcSignalType == 1)
    {
        adcFloat = adcFloat / 240.0 * 1000;
    }

    return adcFloat;
}
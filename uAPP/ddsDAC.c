#include "main.h"
#pragma pack(1)

//查找表深度200, 100KHz索引速率  每次加2
extern TIM_HandleTypeDef htim5;
ddsDac _ddsDac;

const u16 sinTable[200] = {
#include "sin_table.txt"
};

s32 calc_ddsDacCalibData(s32 data,  s32 d1, s32 a1, s32 d2, s32 a2)
{
	s32 result = ((data - a1) *  (d2 - d1) / (a2 - a1)) + d1;
	return result;
}

void ddsDacCalc()
{
	for(u8 i=0;i<4;i++)
	{
		if(_ddsDac.ddsDacWorkMode[i] == _ddsDacWorkMode_Stop)
		{
			_ddsDac.dacCCR[i] = 0;
			continue;
		}
		
		s32 interruptFreq = _framDatas._adcParam.samplingRate;
		s32 freq = _framDatas._ddsDacParam[i].freq;
		s32 duty = _framDatas._ddsDacParam[i].duty;
		s32 phase = _framDatas._ddsDacParam[i].phase;
		s32 calib_d1 = _framDatas._dacCalibDatasPointA[i].calibDigital;
		s32 calib_a1 = _framDatas._dacCalibDatasPointA[i].calibAnalog;
		s32 calib_d2 = _framDatas._dacCalibDatasPointB[i].calibDigital;
		s32 calib_a2 = _framDatas._dacCalibDatasPointB[i].calibAnalog;
		u8 calib_en1 = _framDatas._dacCalibDatasPointA[i].calibEnable;
		u8 calib_en2 = _framDatas._dacCalibDatasPointB[i].calibEnable;
		u32 dacIndexInt; 
		
		s32 amp,bias;
		if((calib_en1==1)&&(calib_en2==1)){
			amp = (uint16)calc_ddsDacCalibData(_framDatas._ddsDacParam[i].volt,calib_d1,calib_a1,calib_d2,calib_a2);
			bias = (uint16)calc_ddsDacCalibData(_framDatas._ddsDacParam[i].bias,calib_d1,calib_a1,calib_d2,calib_a2);
		}
		else{
			amp = _framDatas._ddsDacParam[i].volt/5;
			bias = _framDatas._ddsDacParam[i].bias/5;
		}
			
		
		if(_ddsDac.ddsDacWorkMode[i] == _ddsDacWorkMode_Dc||_ddsDac.ddsDacWorkMode[i] == _ddsDacWorkMode_Calib)
		{

				_ddsDac.dacCCR[i] = amp;
			
		}
		else if(_ddsDac.ddsDacWorkMode[i] == _ddsDacWorkMode_Sin)
		{
			if(i==0)
			{
				_ddsDac.dacIndex[i] +=   freq * 200000 / interruptFreq;	//200是查表深度, 除以中断频率为1Hz时每次需要的累加值	
				_ddsDac.dacIndex[i] %= 200000;
				dacIndexInt = _ddsDac.dacIndex[i]/1000;

			}
			else if(_framDatas._ddsDacParam[i].freq == _framDatas._ddsDacParam[0].freq&&_ddsDac.ddsDacWorkMode[0] == _ddsDacWorkMode_Sin)
			{
				_ddsDac.dacIndex[i] = _ddsDac.dacIndex[0] + 200000 - phase * 200000 / 360;	//200是查表深度, 除以中断频率为1Hz时每次需要的累加值	
				_ddsDac.dacIndex[i] %= 200000;
				dacIndexInt = _ddsDac.dacIndex[i]/1000;
			}
			else
			{
				_ddsDac.dacIndex[i] +=   freq * 200000 / interruptFreq;	//200是查表深度, 除以中断频率为1Hz时每次需要的累加值	
				_ddsDac.dacIndex[i] %= 200000;
				dacIndexInt = _ddsDac.dacIndex[i]/1000;
			}
				
			_ddsDac.dacCCR[i] = (sinTable[dacIndexInt] *  amp / 1000) + bias;
		}
		else if(_ddsDac.ddsDacWorkMode[i] == _ddsDacWorkMode_Triangle)
		{
			if(i==0)
			{
				_ddsDac.dacMaxIndex[i] =  interruptFreq / freq;	//中断频率除以期望频率为每周期的台阶数
				_ddsDac.dacIndex[i]++;
				_ddsDac.dacIndex[i] %= _ddsDac.dacMaxIndex[i];
				
				if(_ddsDac.dacIndex[i] < (_ddsDac.dacMaxIndex[i]/2))
				{
					dacIndexInt = _ddsDac.dacIndex[i] * 2000 / _ddsDac.dacMaxIndex[i];
				}
				else if(_ddsDac.dacIndex[i] < _ddsDac.dacMaxIndex[i])
				{
					dacIndexInt = (_ddsDac.dacMaxIndex[i] - _ddsDac.dacIndex[i]) * 2000 / _ddsDac.dacMaxIndex[i];
				}

			}
			else if(_framDatas._ddsDacParam[i].freq == _framDatas._ddsDacParam[0].freq&&_ddsDac.ddsDacWorkMode[0] == _ddsDacWorkMode_Triangle)
			{
				_ddsDac.dacIndex[i] = _ddsDac.dacIndex[0] + _ddsDac.dacMaxIndex[0] - (phase * _ddsDac.dacMaxIndex[0] / 360);
				_ddsDac.dacIndex[i] %= _ddsDac.dacMaxIndex[0];
				
				if(_ddsDac.dacIndex[i] < (_ddsDac.dacMaxIndex[0]/2))
				{
					dacIndexInt = _ddsDac.dacIndex[i] * 2000 / _ddsDac.dacMaxIndex[0];
				}
				else if(_ddsDac.dacIndex[i] < _ddsDac.dacMaxIndex[0])
				{
					dacIndexInt = (_ddsDac.dacMaxIndex[0] - _ddsDac.dacIndex[i]) * 2000 / _ddsDac.dacMaxIndex[0];
				}
			}
			else
			{
				_ddsDac.dacMaxIndex[i] = interruptFreq / freq;	//中断频率除以期望频率为每周期的台阶数
				_ddsDac.dacIndex[i]++;
				_ddsDac.dacIndex[i] %= _ddsDac.dacMaxIndex[i];
				
				if(_ddsDac.dacIndex[i] < (_ddsDac.dacMaxIndex[i]/2))
				{
					dacIndexInt = _ddsDac.dacIndex[i] * 2000 / _ddsDac.dacMaxIndex[i];
				}
				else if(_ddsDac.dacIndex[i] < _ddsDac.dacMaxIndex[i])
				{
					dacIndexInt = (_ddsDac.dacMaxIndex[i] - _ddsDac.dacIndex[i]) * 2000 / _ddsDac.dacMaxIndex[i];
				}

			}
			
			_ddsDac.dacCCR[i] = (dacIndexInt *  amp / 1000) + bias;
		}
		else if(_ddsDac.ddsDacWorkMode[i] == _ddsDacWorkMode_Square)
		{
				if(i==0)
				{
					_ddsDac.dacMaxIndex[i] =  interruptFreq / freq;	//中断频率除以期望频率为每周期的台阶数
					_ddsDac.dacIndex[i]++;
					_ddsDac.dacIndex[i] %= _ddsDac.dacMaxIndex[i];
					
					if(_ddsDac.dacIndex[i] < (_framDatas._ddsDacParam[i].duty*_ddsDac.dacMaxIndex[i]/10000))
					{
						dacIndexInt =  1000 ;
					}
					else
					{
						dacIndexInt =  0 ;
					}
				
				}
				else if(_framDatas._ddsDacParam[i].freq == _framDatas._ddsDacParam[0].freq&&_ddsDac.ddsDacWorkMode[0] == _ddsDacWorkMode_Square)
				{
					_ddsDac.dacIndex[i] = _ddsDac.dacIndex[0] + _ddsDac.dacMaxIndex[0] - (phase * _ddsDac.dacMaxIndex[0] / 360);
					_ddsDac.dacIndex[i] %= _ddsDac.dacMaxIndex[0];
					
					if(_ddsDac.dacIndex[i] < (_framDatas._ddsDacParam[i].duty*_ddsDac.dacMaxIndex[0]/10000))
					{
						dacIndexInt =  1000 ;
					}
					else
					{
						dacIndexInt =  0 ;
					}
				
				}
				else
				{
					_ddsDac.dacMaxIndex[i] =  interruptFreq / freq;	//中断频率除以期望频率为每周期的台阶数
					_ddsDac.dacIndex[i]++;
					_ddsDac.dacIndex[i] %= _ddsDac.dacMaxIndex[i];
					
					if(_ddsDac.dacIndex[i] < (_framDatas._ddsDacParam[i].duty*_ddsDac.dacMaxIndex[i]/10000))
					{
						dacIndexInt =  1000 ;
					}
					else
					{
						dacIndexInt =  0 ;
					}
				
				}

			_ddsDac.dacCCR[i] = (dacIndexInt *  amp / 1000) + bias;
		}
		else if(_ddsDac.ddsDacWorkMode[i] == _ddsDacWorkMode_Dds)
		{
				if(_ddsDac.ddsDatasLen == 0)
				{
					_ddsDac.dacCCR[i] = 0;
					continue;
				}
				
				if(i==0)
				{
					_ddsDac.dacIndex[i]++;
					_ddsDac.dacIndex[i] %= _ddsDac.ddsDatasLen;
				}
				else if(_ddsDac.ddsDacWorkMode[0] == _ddsDacWorkMode_Dds)
				{
					_ddsDac.dacIndex[i] = _ddsDac.dacIndex[0] + _ddsDac.ddsDatasLen - phase * _ddsDac.ddsDatasLen / 360;	
					_ddsDac.dacIndex[i] %= _ddsDac.ddsDatasLen;
				}
				else
				{
					_ddsDac.dacIndex[i]++;
					_ddsDac.dacIndex[i] %= _ddsDac.ddsDatasLen;
				}
					
			_ddsDac.dacCCR[i] = _ddsDac.ddsDatas[_ddsDac.dacIndex[i]] + bias;
				
		}
		
		
	}
}


void ddsDac_tim_task()
{
		if(_ddsDac.ddsDacWorkMode[0]||_ddsDac.ddsDacWorkMode[1]||_ddsDac.ddsDacWorkMode[2]||_ddsDac.ddsDacWorkMode[3])
		{
			ddsDacCalc();
			htim5.Instance->CCR1 = _ddsDac.dacCCR[0];
			htim5.Instance->CCR2 = _ddsDac.dacCCR[1];
			htim5.Instance->CCR3 = _ddsDac.dacCCR[2];
			htim5.Instance->CCR4 = _ddsDac.dacCCR[3];
		}
		else
		{
			htim5.Instance->CCR1 = 0;
			htim5.Instance->CCR2 = 0;
			htim5.Instance->CCR3 = 0;
			htim5.Instance->CCR4 = 0;
			
		}
}



















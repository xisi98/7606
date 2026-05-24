#include "main.h"
#pragma pack(1)

void waitHostCrcCheckReturn();

adcFunctionParam _adcFunctionParam;
recordFlashDatas _recordSaveBuf;
msgRecordFlashDatas _msgRecordFlashDatas;
_adcSendBuf _adcBuf;
_adcSendBuf _adcBufB;

u8 RECORD_MSG_TXBUF[500];
extern TIM_HandleTypeDef htim11;
static u32 adc_tim_arr, adc_tim_psc;
static	u32 adc_tim_sys_clk = 84000000;

void adcFunction_tim_task()
{
		//计算adc的频率
		adc_tim_arr = adc_tim_sys_clk/ _framDatas._adcParam.samplingRate;
		adc_tim_psc = adc_tim_arr / 0x10000;
		adc_tim_arr = (adc_tim_sys_clk / (adc_tim_psc +1)) / _framDatas._adcParam.samplingRate;
		htim11.Instance->ARR = adc_tim_arr;
		htim11.Instance->PSC = adc_tim_psc;
		htim11.Instance->CCR1 = adc_tim_arr>>1;
   	 htim11.Instance->CNT = htim11.Instance->CNT > 65535 ? 0 : htim11.Instance->CNT;


	if(_adcFunctionParam.deviceWorkMode == _deviceWorkMode_sramRecord)
	{
		
		if(_adcFunctionParam.sramSamplingTimeTick >  _framDatas._adcParam.sramRecordMaxTime)
		{
			if(_adcFunctionParam.adc_collectFullFlag != 0) return;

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
		else
		{
			_adcFunctionParam.sramSamplingTimeTick++;
		}
	}

	
	//用来将数据存入flash
	if(_adcFunctionParam.deviceWorkMode == _deviceWorkMode_flashRecord 
		|| _adcFunctionParam.deviceWorkMode == _deviceWorkMode_sramRecord)	
	{
		_adcFunctionParam.RecodeUpdateTick++;
		_adcFunctionParam.recordTimeTick++;
		//用来记录时钟 处理当前时间
		if(_adcFunctionParam.recordTimeTick>=1000)
		{
			_adcFunctionParam.recordTimeTick = 0;
			_adcFunctionParam.second ++;
			if(_adcFunctionParam.second >= 60)
			{
				_adcFunctionParam.second = 0;
				_adcFunctionParam.minute++;
			}
			
			if(_adcFunctionParam.minute >= 60)
			{
				_adcFunctionParam.minute = 0;
				_adcFunctionParam.hour++;
			}
		}//截止 记录时钟
	}
	else
	{
		_adcFunctionParam.RecodeUpdateTick = 0;
	}
	
	//待测试
	if(_adcFunctionParam.deviceWorkMode == _deviceWorkMode_flashRecord)
	{
		_adcFunctionParam.recordDividTick++;
		if(_adcFunctionParam.recordDividTick >= _framDatas._adcParam.flashRecordIntervalTime)
		{
			_adcFunctionParam.recordDividTick = 0;
			//执行数据记录
			if(_adcFunctionParam.flash_sectorInnerIndex==0)
			{
				//保存测试信息
				_msgRecordFlashDatas._recordFlashDatas.DateTimeOffset_H = SWAP32(_framDatas.DateTimeOffset_H);
				_msgRecordFlashDatas._recordFlashDatas.DateTimeOffset_L = SWAP32(_framDatas.DateTimeOffset_L);

				_msgRecordFlashDatas._recordFlashDatas.adc_ch_Enable = _framDatas._adcParam.adc_ch_Enable;
				_msgRecordFlashDatas._recordFlashDatas.adc_diff_Enable = _framDatas._adcParam.adc_diff_Enable;
				_msgRecordFlashDatas._recordFlashDatas.adcSignalType = _framDatas._adcParam.adcSignalType;
				_msgRecordFlashDatas._recordFlashDatas.adcRange = _framDatas._adcParam.adcRange;
				_msgRecordFlashDatas._recordFlashDatas.dataLen = 0;
			}
						
			//将adc采集的数据更新到结构体
			u8 enChNum = 0;
			for(u8 i=0;i<8;i++)
			{
				if((_framDatas._adcParam.adc_ch_Enable >> i & 0x01) == 1)
				{
					//不论是同步采样还是复用采样, 都是同时存储多个通道到flash记录仪, 最大8个通道
					_msgRecordFlashDatas._recordFlashDatas.data[_adcFunctionParam.flash_sectorInnerIndex] = SWAP16(_uadc.getAdc[i]);
					_adcFunctionParam.flash_sectorInnerIndex++;
					enChNum++;
				}
			}
						
			//4096为扇区最大存储深度,  超过阈值后触发写入flash动作,enchNum是使能后的最大通道
			//此处代码编较早, 可以按照在线记录仪 计算上传使能通道数的最大倍数,提高利用率

			if(_adcFunctionParam.flash_sectorInnerIndex > (FLASH_SECTOR_ADC_MAX_LEN - enChNum - 8))
			{
				//datalen 等于 flash存储数据数量
				_msgRecordFlashDatas._recordFlashDatas.dataLen = SWAP16(_adcFunctionParam.flash_sectorInnerIndex);
				_msgRecordFlashDatas._recordFlashDatas.adc_ch_Enable = _framDatas._adcParam.adc_ch_Enable;
				_msgRecordFlashDatas._recordFlashDatas.adc_diff_Enable = _framDatas._adcParam.adc_diff_Enable;
				
				_msgRecordFlashDatas._recordFlashDatas.adcSignalType = _framDatas._adcParam.adcSignalType;
				_msgRecordFlashDatas._recordFlashDatas.adcRange = _framDatas._adcParam.adcRange;//存储通道使能
				if(_adcFunctionParam.flashRecordSaveFlag == 1)
				{
					//等待上一周期写完,防止数据出错,用户手动点击停止时,上一周期不一定存储完成
					return;
				}
				//将flash数据搬运到存储缓存区
				memcpy((u8*)&_recordSaveBuf,(u8*)&_msgRecordFlashDatas._recordFlashDatas,FLASH_SECTOR_LEN);
				//通知线程 存储数据到flash,定时器中断不能存储,容易造成中断卡死
				_adcFunctionParam.flashRecordSaveFlag = 1;	
				_adcFunctionParam.flash_sectorInnerIndex = 0;
			}
			
		}
	}
	else
	{
		_adcFunctionParam.recordDividTick = _framDatas._adcParam.flashRecordIntervalTime;
	}
	
	if(_adcFunctionParam.deviceWorkMode == _deviceWorkMode_flashStopRecord)//手动点击停止
	{
		//等待上一周期写完
		if(_adcFunctionParam.flashRecordSaveFlag == 1)return;
		
		//停止测试后将残留数据存入flash
		if(_adcFunctionParam.flash_sectorInnerIndex != 0)
		{
			_msgRecordFlashDatas._recordFlashDatas.dataLen = SWAP16(_adcFunctionParam.flash_sectorInnerIndex);
				_msgRecordFlashDatas._recordFlashDatas.adc_ch_Enable = _framDatas._adcParam.adc_ch_Enable;//存储通道使能
				_msgRecordFlashDatas._recordFlashDatas.adc_diff_Enable = _framDatas._adcParam.adc_diff_Enable;//存储通道使能
				_msgRecordFlashDatas._recordFlashDatas.adcSignalType = _framDatas._adcParam.adcSignalType;//存储通道使能
				_msgRecordFlashDatas._recordFlashDatas.adcRange = _framDatas._adcParam.adcRange;//存储通道使能
			memcpy((u8*)&_recordSaveBuf,(u8*)&_msgRecordFlashDatas._recordFlashDatas,FLASH_SECTOR_LEN);
			_adcFunctionParam.flashRecordSaveFlag = 1;
			_adcFunctionParam.flash_sectorInnerIndex = 0;
		}
			_adcFunctionParam.deviceWorkMode = _deviceWorkMode_Stop;
	}

}

u8 trig_his = 0;
void adcFunction_thread()
{
		//外部触发,捕获上升沿
		if(((_dioParam.din[7]&0x01) == 1 && trig_his == 0 ) && _framDatas._adcParam.sramAdutoTrigEnable == 1)
		{
			fun_dinTrig_StartSramRecord();
		}
		trig_his = _dioParam.din[7]&0x01;
		
		if(_usbMsg.usbWorkFlag == 0 && _adcFunctionParam.deviceWorkMode == _deviceWorkMode_onlineRecord)
		{
			_adcFunctionParam.deviceWorkMode = _deviceWorkMode_Stop;			
		}
		if(_adcFunctionParam.deviceWorkMode == _deviceWorkMode_onlineRecord)
		{
			_framDatas._adcParam.samplingRate = _framDatas._adcParam.samplingRate > 20000? 20000: _framDatas._adcParam.samplingRate;
		}
		
		if(_dioParam.pwmEnable[0]||_dioParam.pwmEnable[1]||_dioParam.pwmEnable[2]||_dioParam.pwmEnable[3]||_ddsDac.ddsDacWorkMode[0]||_ddsDac.ddsDacWorkMode[1]||_ddsDac.ddsDacWorkMode[2]||_ddsDac.ddsDacWorkMode[3])
		{
			_framDatas._adcParam.samplingRate = _framDatas._adcParam.samplingRate > 20000 ? 20000 : _framDatas._adcParam.samplingRate; 
		}
		//波形采集完成, 上传数据至上位机
		if(_adcFunctionParam.adc_collectFullFlag == 1)
		{
				_adcBuf.msgHead = SWAP16(0x55aa);
				_adcBuf.cmdId = _cmdId_getAdc_waveData;
				_adcBuf.frameLen = SWAP16(sizeof(_adcBuf));
				_adcBuf.adc_ch_Enable = _framDatas._adcParam.adc_ch_Enable;
				_adcBuf.adc_diff_Enable = _framDatas._adcParam.adc_diff_Enable;
				_adcBuf.trigCh = _framDatas._adcParam.trig_Ch;
				_adcBuf.samplingRate = SWAP16(_framDatas._adcParam.samplingRate);
				_adcBuf.trigValue = SWAP16(_framDatas._adcParam.trigValue);
				_adcBuf.dataLen = SWAP16(_adcFunctionParam.recordOnce_MaxDataLen);

				_adcBuf.adcRange = _framDatas._adcParam.adcRange;
				_adcBuf.adcSignalType = _framDatas._adcParam.adcSignalType;
			
				//计算crc 
				_adcBuf.crc = SWAP16(getCrc16WithTail((u8*)&_adcBuf,SWAP16(_adcBuf.frameLen)));

				usb_sendMsg((u8*)&_adcBuf,SWAP16(_adcBuf.frameLen));
				_adcFunctionParam.adc_collectFullFlag = 0;
				_adcFunctionParam.deviceWorkMode = _deviceWorkMode_Stop;		
		}
		//在线记录仪
		else if(_adcFunctionParam.adc_collectFullFlag == 2)
		{
				_adcBuf.msgHead = SWAP16(0x55aa);
				_adcBuf.cmdId = _cmdId_readOnlineRecordDatas;
				_adcBuf.frameLen = SWAP16(sizeof(_adcBuf));
				_adcBuf.adc_ch_Enable = _framDatas._adcParam.adc_ch_Enable;
				_adcBuf.adc_diff_Enable = _framDatas._adcParam.adc_diff_Enable;
				_adcBuf.samplingRate = SWAP16(_framDatas._adcParam.samplingRate);
				_adcBuf.adcRange = _framDatas._adcParam.adcRange;
				_adcBuf.adcSignalType = _framDatas._adcParam.adcSignalType;
				_adcBuf.dataLen = SWAP16(_adcFunctionParam.recordOnce_MaxDataLen);
				//计算crc ;

				_adcBuf.crc = SWAP16(getCrc16WithTail((u8*)&_adcBuf,SWAP16(_adcBuf.frameLen)));

				usb_sendMsg((u8*)&_adcBuf,SWAP16(_adcBuf.frameLen));
				_adcFunctionParam.adc_collectFullFlag = 0;
				//memset((u8*)&_adcBuf,0,sizeof(_adcSendBuf));
		}
		else if(_adcFunctionParam.adc_collectFullFlag == 3)
		{
				_adcBufB.msgHead = SWAP16(0x55aa);
				_adcBufB.cmdId = _cmdId_readOnlineRecordDatas;
				_adcBufB.frameLen = SWAP16(sizeof(_adcBufB));
				_adcBufB.adc_ch_Enable = _framDatas._adcParam.adc_ch_Enable;
				_adcBufB.adc_diff_Enable = _framDatas._adcParam.adc_diff_Enable;
				_adcBufB.samplingRate = SWAP16(_framDatas._adcParam.samplingRate);
				_adcBufB.adcRange = _framDatas._adcParam.adcRange;
				_adcBufB.adcSignalType = _framDatas._adcParam.adcSignalType;
				_adcBufB.dataLen = SWAP16(_adcFunctionParam.recordOnce_MaxDataLen);
				//计算crc 
				_adcBufB.crc = SWAP16(getCrc16WithTail((u8*)&_adcBufB,SWAP16(_adcBufB.frameLen)));

				usb_sendMsg((u8*)&_adcBufB,SWAP16(_adcBuf.frameLen));
				_adcFunctionParam.adc_collectFullFlag = 0;
				//memset((u8*)&_adcBufB,0,sizeof(_adcSendBuf));
		}
		//SRAM存储器 存储任务
		else if(_adcFunctionParam.adc_collectFullFlag == 4)
		{
				ly68lxx_Sram_Write((u8*)&_adcBuf.data, _adcFunctionParam.sramIndex,2*_adcFunctionParam.recordOnce_MaxDataLen);
				_adcFunctionParam.sramIndex += (2*_adcFunctionParam.recordOnce_MaxDataLen);
				if(_adcFunctionParam.sramIndex >= 8388608)
				{
					_adcFunctionParam.deviceWorkMode = _deviceWorkMode_Stop;
				}
	
				_adcFunctionParam.adc_collectFullFlag = 0;
				if(_adcFunctionParam.deviceWorkMode == _deviceWorkMode_saveLastSramRecord)
				{
					_adcFunctionParam.deviceWorkMode = _deviceWorkMode_getSramRecord;
				}
		}
		else if(_adcFunctionParam.adc_collectFullFlag == 5)
		{
				ly68lxx_Sram_Write((u8*)&_adcBufB.data, _adcFunctionParam.sramIndex,2*_adcFunctionParam.recordOnce_MaxDataLen);
				_adcFunctionParam.sramIndex += (2*_adcFunctionParam.recordOnce_MaxDataLen);
				if(_adcFunctionParam.sramIndex >= 8388608)
				{
					_adcFunctionParam.deviceWorkMode = _deviceWorkMode_Stop;
				}
	
			 _adcFunctionParam.adc_collectFullFlag = 0;
			if(_adcFunctionParam.deviceWorkMode == _deviceWorkMode_saveLastSramRecord)
			{
				_adcFunctionParam.deviceWorkMode = _deviceWorkMode_getSramRecord;
			}
		}
		

		//扇区存储已满, 保存到flash中
		if(_adcFunctionParam.flashRecordSaveFlag)
		{
			_framDatas._adcParam.flashRecordLastSector %= FLASH_RECORD_MAX_SECTOR;		
			
			u32 maxSectorNeedStop;
			if(_framDatas._adcParam.flashRecordStartSector == 0)
			{
				maxSectorNeedStop = FLASH_RECORD_MAX_SECTOR - 1;
			}
			else
			{
				maxSectorNeedStop = _framDatas._adcParam.flashRecordStartSector - 1;
			}
				
			if(_framDatas._adcParam.flashRecordLastSector == maxSectorNeedStop)
			{
				//_adcFunctionParam.deviceWorkMode = _deviceWorkMode_Stop;	//停止等待
				_adcFunctionParam.deviceWorkMode = _deviceWorkMode_getflashRecord;	//上传波形
				_adcFunctionParam.flashRecordSaveFlag = 0;
				return;
			}
			
			W25QXX_Write((u8*)&_recordSaveBuf,FLASH_SECTOR_LEN * _framDatas._adcParam.flashRecordLastSector ,FLASH_SECTOR_LEN);
			//printf("w25 wr %x\r\n",FLASH_SECTOR_LEN * _framDatas.flashRecordLastSector);	
			rt_thread_delay(5);	

			_framDatas._adcParam.flashRecordLastSector++;
			fram_write_datas();
			_adcFunctionParam.flashRecordSaveFlag = 0;
		}
		
}



void adcRecordUpload_thread()
{
	
		//上位机读取flash记录仪信息
		if(_adcFunctionParam.deviceWorkMode == _deviceWorkMode_getflashRecord)
		{
			rt_thread_delay(100);
			//第一帧上传数据信息
			msgAdcStartFlashRecordInfo * _pTx = (msgAdcStartFlashRecordInfo*)RECORD_MSG_TXBUF;		
			_pTx->msgHead = SWAP16(0x55aa);
			_pTx->cmdId = _cmdId_flashRecordInfo;
			_pTx->frameLen = SWAP16(sizeof(msgAdcStartFlashRecordInfo));
			
			_pTx->DateTimeOffset_H = SWAP32(_framDatas.DateTimeOffset_H);
			_pTx->DateTimeOffset_L = SWAP32(_framDatas.DateTimeOffset_L);
			
			_pTx->adc_ch_Enable = _framDatas._adcParam.adc_ch_Enable;
			_pTx->adc_diff_Enable = _framDatas._adcParam.adc_diff_Enable;
			_pTx->adcSignalType = _framDatas._adcParam.adcSignalType;
			_pTx->adcRange = _framDatas._adcParam.adcRange;
			_pTx->recordIntervalTime = SWAP16(_framDatas._adcParam.flashRecordIntervalTime);
			
			_pTx->crc = SWAP16(getCrc16WithTail((u8*)RECORD_MSG_TXBUF,SWAP16(_pTx->frameLen)));
		
			usb_sendMsg((u8*)&RECORD_MSG_TXBUF,SWAP16(_pTx->frameLen));

			
			rt_thread_delay(1 + _framDatas.RecordDelay);
			
				
			if(_framDatas._adcParam.flashRecordStartSector >= _framDatas._adcParam.flashRecordLastSector)
			{
				_adcFunctionParam.flashTotalSector = _framDatas._adcParam.flashRecordLastSector + FLASH_RECORD_MAX_SECTOR - _framDatas._adcParam.flashRecordStartSector;
			}
			else
			{
				_adcFunctionParam.flashTotalSector = _framDatas._adcParam.flashRecordLastSector - _framDatas._adcParam.flashRecordStartSector;
			}
			
			msgULong* _pRecordUploadTx = (msgULong*)RECORD_MSG_TXBUF;
			_pRecordUploadTx->msgHead = SWAP16(0x55aa);
			_pRecordUploadTx->frameLen = SWAP16(sizeof(msgULong));
			_pRecordUploadTx->data = SWAP32(_adcFunctionParam.flashTotalSector*4096);	//上传SRAM最大数据长度
			_pRecordUploadTx->cmdId = _cmdId_recordUploadStart;
			_pRecordUploadTx->crc = SWAP16(getCrc16WithTail((u8*)RECORD_MSG_TXBUF,SWAP16(_pRecordUploadTx->frameLen)));
			usb_sendMsg(RECORD_MSG_TXBUF,SWAP16(_pRecordUploadTx->frameLen));
			rt_thread_delay(1 + _framDatas.RecordDelay);
			
			_adcFunctionParam.flash_update_cnt = 0;
			//循环上传扇区信息
			while(_adcFunctionParam.deviceWorkMode == _deviceWorkMode_getflashRecord)
			{
				W25QXX_Read((u8*)&_msgRecordFlashDatas._recordFlashDatas,
						((_framDatas._adcParam.flashRecordStartSector + _adcFunctionParam.flash_update_cnt)%FLASH_RECORD_MAX_SECTOR) * FLASH_SECTOR_LEN,
						FLASH_SECTOR_LEN);
				rt_thread_delay(1 + _framDatas.RecordDelay);
					
				if(SWAP32(_msgRecordFlashDatas._recordFlashDatas.DateTimeOffset_H) != _framDatas.DateTimeOffset_H){
				_adcFunctionParam.deviceWorkMode = _deviceWorkMode_Stop;break;}
				if(SWAP32(_msgRecordFlashDatas._recordFlashDatas.DateTimeOffset_L) != _framDatas.DateTimeOffset_L){
				_adcFunctionParam.deviceWorkMode = _deviceWorkMode_Stop;break;}

				if(_adcFunctionParam.flash_update_cnt>_adcFunctionParam.flashTotalSector){
					_adcFunctionParam.deviceWorkMode = _deviceWorkMode_Stop;break;}//地址超出范围则停止	

				_msgRecordFlashDatas.msgHead = SWAP16(0x55aa);
				_msgRecordFlashDatas.cmdId = _cmdId_getFlashRecordDatas;
				_msgRecordFlashDatas.frameLen = SWAP16(sizeof(msgRecordFlashDatas));
				
				_msgRecordFlashDatas.crc = SWAP16(getCrc16WithTail((u8*)&_msgRecordFlashDatas,SWAP16(_msgRecordFlashDatas.frameLen)));
				
				usb_sendMsg((u8*)&_msgRecordFlashDatas,SWAP16(_msgRecordFlashDatas.frameLen));

				rt_thread_delay(1 + _framDatas.RecordDelay);
				//等待crc校验
				//waitHostCrcCheckReturn();
				_adcFunctionParam.flash_update_cnt++;
			}
			
			rt_thread_delay(1 + _framDatas.RecordDelay);
			
			//传三次防止数据丢失
			//上传记录仪开始,给进度条使用
			_pRecordUploadTx->msgHead = SWAP16(0x55aa);
			_pRecordUploadTx->frameLen = SWAP16(sizeof(msgULong));
			_pRecordUploadTx->cmdId = _cmdId_recordUploadEnd;
			_pRecordUploadTx->crc = SWAP16(getCrc16WithTail((u8*)RECORD_MSG_TXBUF,SWAP16(_pRecordUploadTx->frameLen)));
			usb_sendMsg(RECORD_MSG_TXBUF,SWAP16(_pRecordUploadTx->frameLen));
			rt_thread_delay(1 + _framDatas.RecordDelay);
			
		}
		
		
		//上位机读取sram记录仪信息
		if(_adcFunctionParam.deviceWorkMode == _deviceWorkMode_getSramRecord)
		{
			rt_thread_delay(100);
			//除以2再乘以2 是防止出现奇数地址
			u32 sramMaxLen = _adcFunctionParam.sramSamplingTimeTick *  _framDatas._adcParam.samplingRate /1000 * _adcFunctionParam.adcChEnableMaxNum * 2 ;
			
			//上传记录仪开始,给进度条使用
			msgULong* _pRecordUploadTx = (msgULong*)RECORD_MSG_TXBUF;
			_pRecordUploadTx->msgHead = SWAP16(0x55aa);
			_pRecordUploadTx->frameLen = SWAP16(sizeof(msgULong));
			_pRecordUploadTx->data = SWAP32(sramMaxLen);	//上传SRAM最大数据长度
			_pRecordUploadTx->cmdId = _cmdId_recordUploadStart;
			_pRecordUploadTx->crc = SWAP16(getCrc16WithTail((u8*)RECORD_MSG_TXBUF,SWAP16(_pRecordUploadTx->frameLen)));
			usb_sendMsg(RECORD_MSG_TXBUF,SWAP16(_pRecordUploadTx->frameLen));
			rt_thread_delay(10 + _framDatas.RecordDelay);
			
			//计算起始通道, 和通道使能信息
			_adcFunctionParam.adcChEnableMaxNum = 0;
			_adcFunctionParam.sramReadStartIndex = 0;
			for(u8 i=0;i<8;i++)
			{
				if(_framDatas._adcParam.adc_ch_Enable & (1<<i))
				{
					_adcFunctionParam.adcChEnableIndexBuf[_adcFunctionParam.adcChEnableMaxNum] = i;
					_adcFunctionParam.adcChEnableMaxNum++;
				}
			}
			_adcBuf.msgHead = SWAP16(0x55aa);
			_adcBuf.cmdId = _cmdId_getSramRecordDatas;
			_adcBuf.frameLen = SWAP16(sizeof(_adcSendBuf));
			_adcBuf.adc_ch_Enable = _framDatas._adcParam.adc_ch_Enable;
			_adcBuf.adc_diff_Enable = _framDatas._adcParam.adc_diff_Enable;
			
			_adcBuf.samplingRate = SWAP16(_framDatas._adcParam.samplingRate);
			_adcBuf.adcRange = _framDatas._adcParam.adcRange;
			_adcBuf.adcSignalType = _framDatas._adcParam.adcSignalType;

			//循环上传扇区信息
			_adcFunctionParam.sram_update_addr  = 0;
			while(_adcFunctionParam.sram_update_addr < sramMaxLen)
			{
				//每次传输长度为通道数的整数倍
				u16 sramOnceDataLen = (ADC_WAVE_ONCE_LEN) / _adcFunctionParam.adcChEnableMaxNum * _adcFunctionParam.adcChEnableMaxNum;
				if( (sramMaxLen - _adcFunctionParam.sram_update_addr) > (sramOnceDataLen*2))
				{
					ly68lxx_Sram_Read((u8*)&_adcBuf.data,_adcFunctionParam.sram_update_addr,sramOnceDataLen*2);
					_adcFunctionParam.sram_update_addr += sramOnceDataLen*2;
					_adcBuf.dataLen = SWAP16(sramOnceDataLen);		
				}
				else
				{
					ly68lxx_Sram_Read((u8*)&_adcBuf.data,_adcFunctionParam.sram_update_addr,
					(sramMaxLen - _adcFunctionParam.sram_update_addr));
									
					_adcBuf.dataLen = SWAP16(
															((sramMaxLen - _adcFunctionParam.sram_update_addr)/2) 
															/ _adcFunctionParam.adcChEnableMaxNum * _adcFunctionParam.adcChEnableMaxNum
																	);
					_adcFunctionParam.sram_update_addr = sramMaxLen;
				}
				
				rt_thread_delay(1 + _framDatas.RecordDelay);			
				
				_adcBuf.crc = SWAP16(getCrc16WithTail((u8*)&_adcBuf,SWAP16(_adcBuf.frameLen)));
				
				usb_sendMsg((u8*)&_adcBuf,SWAP16(_adcBuf.frameLen));

				rt_thread_delay(1 + _framDatas.RecordDelay);
				//计算下次上传的起始通道
				_adcFunctionParam.sramReadStartIndex += _adcBuf.dataLen;
				
			}

			rt_thread_delay(10 + _framDatas.RecordDelay);
			//上传记录仪开始,给进度条使用
			_pRecordUploadTx->msgHead = SWAP16(0x55aa);
			_pRecordUploadTx->frameLen = SWAP16(sizeof(msgULong));
			_pRecordUploadTx->cmdId = _cmdId_recordUploadEnd;
			_pRecordUploadTx->ch = 0;
			_pRecordUploadTx->crc = SWAP16(getCrc16WithTail((u8*)RECORD_MSG_TXBUF,SWAP16(_pRecordUploadTx->frameLen)));
			usb_sendMsg(RECORD_MSG_TXBUF,_pRecordUploadTx->frameLen);
			rt_thread_delay(1 + _framDatas.RecordDelay);
						
			_adcFunctionParam.deviceWorkMode = _deviceWorkMode_Stop;
			
		}
		
		
		//记录仪自动上传低速采集信息, 
		if(_adcFunctionParam.deviceWorkMode == _deviceWorkMode_flashRecord 
			|| _adcFunctionParam.deviceWorkMode == _deviceWorkMode_sramRecord)	//nn: no nvm data start, 掉电不保存, 每次点击才测试
		{
			if( _adcFunctionParam.RecodeUpdateTick > 500)
			{
					_adcFunctionParam.RecodeUpdateTick = 0;
				
					msgAutoUploadDatas* _pTx = (msgAutoUploadDatas*)RECORD_MSG_TXBUF;
					_pTx->msgHead = SWAP16(0x55aa);
					if(_adcFunctionParam.autoUpload_flashRecordDatas_flag)
					{
						_pTx->cmdId = _cmdId_flashRecordAutoUploadDatas;
					}
					else if(_adcFunctionParam.autoUpload_sramRecordDatas_flag)
					{
						_pTx->cmdId = _cmdId_sramRecordAutoUploadDatas;
					}
					
					_pTx->frameLen = SWAP16(sizeof(msgAutoUploadDatas));
					
					_pTx->adc_ch_Enable = _framDatas._adcParam.adc_ch_Enable;
					_pTx->adc_diff_Enable = _framDatas._adcParam.adc_diff_Enable;
					_pTx->adcSignalType = _framDatas._adcParam.adcSignalType;
					_pTx->adcRange = _framDatas._adcParam.adcRange;
					
					_pTx->hour = _adcFunctionParam.hour;
					_pTx->minute = _adcFunctionParam.minute;
					_pTx->second = _adcFunctionParam.second;
					_pTx->crc = SWAP16(getCrc16WithTail((u8*)RECORD_MSG_TXBUF,SWAP16(_pTx->frameLen)));

	
					usb_sendMsg((u8*)&RECORD_MSG_TXBUF,SWAP16(_pTx->frameLen));
			}
		}
	
}






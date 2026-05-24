#ifndef __ADCFUNCTION_H_
#define __ADCFUNCTION_H_

#include "main.h"
#pragma pack(1)
#define FLASH_RECORD_MAX_SECTOR   (8192)
void adcFunction_thread(void);
void adcFunction_tim_task(void);
void adcRecordUpload_thread();

void fun_msgReadSramRecordDatas();

enum _deviceWorkMode
{
	//示波器指令
		_deviceWorkMode_Stop = 0x00,
		_deviceWorkMode_sendBusy,
		_deviceWorkMode_getWave,
		_deviceWorkMode_flashRecord,
		_deviceWorkMode_flashStopRecord,
		_deviceWorkMode_getflashRecord,
		_deviceWorkMode_sramRecord,
		_deviceWorkMode_saveLastSramRecord,
		_deviceWorkMode_getSramRecord,
	  _deviceWorkMode_onlineRecord,	
  
		_deviceWorkMode_adcCalib = 0xff,
};

#define FLASH_SECTOR_LEN  	(4096)
#define ADC_WAVE_ONCE_LEN (4000)

#define FLASH_SECTOR_ADC_MAX_LEN  	(2043)

typedef struct{
	
	u32 DateTimeOffset_H;
	u32 DateTimeOffset_L;
	
	u8 adc_ch_Enable;   
	u8 adc_diff_Enable;   
	u8 adcSignalType;   
	u8 adcRange;   
	
	u16 dataLen;	

	s16 data[FLASH_SECTOR_ADC_MAX_LEN];
	u32 back1;
	u32 back2;
}recordFlashDatas;

typedef struct{
  u16 msgHead; 
  u8 cmdId;      
  u16 frameLen; 
	recordFlashDatas _recordFlashDatas;

	u16 crc;
}msgRecordFlashDatas;

extern msgRecordFlashDatas _msgRecordFlashDatas;

typedef struct{
	u32 global_tick_ms;
		u8 deviceWorkMode;
//示波器
		u8 adc_collectFullFlag;
	
//flash record
		u8 year;
		u8 month;
		u8 day;
		u8 hour;
		u8 minute;
		u8 second;

		u16 flash_sectorInnerIndex;			//flash存储 sector内部地址

		u8 adc_update_flag;	
		u16 recordTimeTick;
		u16 recordDividTick;

		u8 autoUpload_flashRecordDatas_flag;
 
		u16 checkCrc;
		u8 flashRecordSaveFlag;

		u16 RecodeUpdateTick;

		//sram record
		u8 adcChEnableIndexBuf[8];
		u8 adcChEnableMaxNum;
		u32 sramReadStartIndex;

	  u32 sramSamplingTimeTick;
		
		u8 sramInitInfo;
		u32 sramIndex;
				
		u8 autoUpload_sramRecordDatas_flag;

		u32 sram_update_addr;
		
		//在线记录仪
		u8 RecentConsecutive_initFlag;
		u16 recordOnce_MaxDataLen;
		u16 flash_update_cnt;
		u32 flashTotalSector;
}adcFunctionParam;

extern adcFunctionParam _adcFunctionParam;

typedef struct{
  u16 msgHead; //包头
  u8 cmdId;      	//指令
  u16 frameLen;   //包长度
  u16 dataLen;   //数据量
	
	u8 adc_ch_Enable;   //8通道adc使能状态
	u8 adc_diff_Enable;   
	u8 adcSignalType;   //传感器类型
	u8 adcRange;   //adc量程
  u8 trigCh;   //触发通道
	u16 samplingRate;//采样率
	u16 trigValue;//触发电压
	
	u16 data[ADC_WAVE_ONCE_LEN];	//4000数据, 8通道合并, 根据使能拼接
	
	u16 crc;
}_adcSendBuf;

extern _adcSendBuf _adcBuf;
extern _adcSendBuf _adcBufB;

#endif



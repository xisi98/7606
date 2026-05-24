#ifndef __DIO_H_
#define __DIO_H_

#include "main.h"
#pragma pack(1)

void dio_tim_task();
void pwm_task_thread();


typedef struct{
	u8 dinAll;
	u8 doutAll;
  u8 din[8]; 
	u8 dout[4];    
	u8 pwmEnable[4];  

	u32 pwmPhaseSyncFlag;
	u32 arr[4];
	u32 psc[4];
	u32 duty[4];
	u32 phase[4];
  u32 presentFreq[4];
	u32 pwmPulseNum[4];
	u32 pwmPulseTick[4];
	u32 findDecPulseFlag[4];
	u32 pwmCalcDecPulse[4];
	
	u8 uploadFinshFlag;
}dioWorkParam;

extern dioWorkParam _dioParam;

void TIM1_task(void);
void TIM2_task(void);
void TIM3_task(void);
void TIM4_task(void);



#endif



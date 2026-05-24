#ifndef _AD7606_H
#define _AD7606_H
#include "main.h"
#pragma pack(1)
void adc_TIM_task(void);
void adc_thread_task(void);
void SPI1_DMA_RX_Complete(DMA_HandleTypeDef *hdma);
void SPI1_DMA_Init(void);
void adcDMA_tim_task();

#define DMA_BUF_DEEP    (1)
#define DMA_BUF_SIZE    (9*DMA_BUF_DEEP)
#define DMA_REV_SIZE    (8*DMA_BUF_DEEP)

#define AD_CS_HIGH()     AD_CS_GPIO_Port->BSRR = (AD_CS_Pin)   
#define AD_CS_LOW()      AD_CS_GPIO_Port->BSRR = ((AD_CS_Pin << 16))  

#define  AD_RESET(_x)		HAL_GPIO_WritePin( AD_RESET_GPIO_Port, AD_RESET_Pin, _x )
#define AD_BUSY()				HAL_GPIO_ReadPin( AD_BUSY_GPIO_Port, AD_BUSY_Pin )

typedef struct{
	u8 getAdcChIndex;
	s16 getAdc[8];
	s16 getAdcDiff[8];
	s16 getAdcFilter16[8];
	s32 getAdcFilter24[8];
	u8 getAdc_BufIndex256;
	u8 getAdc_BufIndex200;
	s32 getAdc_Buf256[8][256];
	s16 getAdc_Buf200[8][200];

	
	u16 adc_collectIndex;
	
	u16 trig_cnt;
	u16 trig_flag;
	u16 trig_Data_t;
	u8 recordAB_flag;
	u16 dmaFifoFlag;
}__UADC;

extern __UADC _uadc;


#pragma pack(4)
typedef struct{
	s16 emptyTestA[10];
	s16 ad_rev_buf_A[DMA_BUF_SIZE];
	s16 ad_rev_buf_B[DMA_BUF_SIZE];
	s16 emptyTestB[10];
}__DMABUF;

extern __DMABUF _dmaBuf;

enum {
	fifo_flag_idle = 0,
	fifo_flag_A = 1,
	fifo_flag_B = 2,
};
#endif




#include "main.h"
extern SPI_HandleTypeDef hspi2;

void fram_tick_delay(uint32_t t)
{	
    while(t--);
}

#define WREN 0x06           //D¡ä¨º1?¨¹
#define WRDI 0x04           //???1D¡ä
#define RDSR 0x05           //?¨¢¡Á¡ä¨¬???¡ä??¡Â
#define WRSR 0x01           //D¡ä¡Á¡ä¨¬???¡ä??¡Â
#define READD 0x03          //?¨¢¡ä?¡ä¡é?¡Â¨ºy?Y
#define WRITEE 0x02         //D¡ä¡ä?¡ä¡é?¡Â¨ºy?Y

//#define FRAM_CS(__X)   HAL_GPIO_WritePin( FRAM_CS_GPIO_Port, FRAM_CS_Pin, __X )

void FRAM_CS(u8 __X)
{
	if(__X == 0)
	{
		while(!HAL_GPIO_ReadPin(SRAM_CS_GPIO_Port,SRAM_CS_Pin))
		{
			rt_thread_delay(1);
		}
	}
	
	HAL_GPIO_WritePin( FRAM_CS_GPIO_Port, FRAM_CS_Pin, __X );
}


//void FramWriteByte(uint16_t addr, u8 data)
//{
//  uint8_t temM,temL;
//  temM=(uint8_t)((addr&0xff00)>>8);
//  temL=(uint8_t)(addr&0x00ff);	
//	
// 	FRAM_CS(0);  
//  fram_SPI(WREN);     //D¡ä¨º1?¨¹FRAM    
//  FRAM_CS(1);
//	fram_tick_delay(100);
//	
//  FRAM_CS(0);
//  fram_SPI(WRITEE);        //D¡ä¨ºy?Y¦Ì?FRAM¡ä?¡ä¡é?¡Â?¨¹¨¢?
//  fram_SPI(temM);          //D¡ä¡ä?¡ä¡é?¡Â¦Ì??¡¤??8??
//  fram_SPI(temL);          //D¡ä¡ä?¡ä¡é?¡Â¦Ì??¡¤¦Ì¨ª8??
//  fram_SPI(data);            //D¡ä¨¨?¨°a¡ä?¨¨?¦Ì?¨ºy?Y
//  FRAM_CS(1);
//  fram_tick_delay(100);
//	
//  FRAM_CS(0);
//  fram_SPI(WRDI);           //???1D¡äFRAM
//  FRAM_CS(1);
//}

//u8 FramReadByte(uint16_t addr)
//{
//  u8  temp, temM,temL;
//  temM=(u8)((addr&0xff00)>>8);
//  temL=(u8)(addr&0x00ff);
//	
//  FRAM_CS(0);           
//  fram_SPI(READD);      //?¨¢¡ä?¡ä¡é?¡Â?¨¹¨¢???¡¤¡é
//  fram_SPI(temM);       //¡äy?¨¢¦Ì??¡¤??????¡¤¡é
//  fram_SPI(temL);       //¡äy?¨¢¦Ì??¡¤¦Ì¨ª????¡¤¡é

//	temp = fram_SPI(0);     //?¨¢¡ä?¡ä¡é?¡Â¨ºy?Y
//  FRAM_CS(1);  
//	return temp;
//}
u8 framTxBuf[10],framRxBuf[10];
void FramWrite(u8* data, u16 addr,  u16 len)
{
  uint8_t temM,temL;
  temM=(uint8_t)((addr&0xff00)>>8);
  temL=(uint8_t)(addr&0x00ff);	
	
 	FRAM_CS(0);  
	framTxBuf[0] = 	WREN;
	HAL_SPI_Transmit(&hspi2,framTxBuf,1,100);	
  FRAM_CS(1);
	fram_tick_delay(80);
	
  FRAM_CS(0);
	framTxBuf[0] = 	WRITEE;
	framTxBuf[1] = 	temM;
	framTxBuf[2] = 	temL;
	HAL_SPI_Transmit(&hspi2,framTxBuf,3,100);

	HAL_SPI_Transmit_DMA(&hspi2,data,len);
	while(HAL_SPI_GetState(&hspi2) != HAL_SPI_STATE_READY){};	

  FRAM_CS(1);
  fram_tick_delay(80);
	
  FRAM_CS(0);
	framTxBuf[0] = 	WRDI;
	HAL_SPI_Transmit(&hspi2,framTxBuf,1,100);	
  FRAM_CS(1);
	
}

void FramRead(u8* rdData, u16 addr, u16 len)
{
  uint8_t  temM,temL;
	u8 temp;
  temM=(uint8_t)((addr&0xff00)>>8);
  temL=(uint8_t)(addr&0x00ff);
	
  FRAM_CS(0);           
	framTxBuf[0] = 	READD;
	framTxBuf[1] = 	temM;
	framTxBuf[2] = 	temL;
	HAL_SPI_Transmit(&hspi2,framTxBuf,3,100);
	HAL_SPI_Receive_DMA(&hspi2,rdData,len);
	while(HAL_SPI_GetState(&hspi2) != HAL_SPI_STATE_READY){};	
  FRAM_CS(1);  
	
}









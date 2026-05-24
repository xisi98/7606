#include "main.h"
extern SPI_HandleTypeDef hspi2;

void SRAM_CS(u8 __X)
{
	if(__X == 0)
	{
		while(!HAL_GPIO_ReadPin(FRAM_CS_GPIO_Port,FRAM_CS_Pin))
		{
			rt_thread_delay(1);
		}
	}
	
	HAL_GPIO_WritePin( SRAM_CS_GPIO_Port, SRAM_CS_Pin, __X );
}

#define 	CMD_LY68LXX_READ			0X03
#define 	CMD_LY68LXX_WRITE			0X02
#define 	CMD_LY68LXX_READ_ID		0x9F

void ly68lxx_Sram_Read(u8* buf, u32 addr, u32 len)
{
		u8 cmd_addr[4];

    SRAM_CS(0);
		cmd_addr[0] = CMD_LY68LXX_READ;
		cmd_addr[1] = (addr >> 16);
		cmd_addr[2] = (addr >> 8);
		cmd_addr[3] = (addr >> 0);
	
    HAL_SPI_Transmit_DMA(&hspi2,(uint8_t*)cmd_addr,4);
		while(HAL_SPI_GetState(&hspi2) != HAL_SPI_STATE_READY){};
		HAL_SPI_Receive_DMA(&hspi2,(uint8_t*)buf,len);
		while(HAL_SPI_GetState(&hspi2) != HAL_SPI_STATE_READY){};

    SRAM_CS(1);
    
}

void ly68lxx_Sram_Write(u8* buf, u32 addr,  u32 len)
{
			u8 cmd_addr[4];

			SRAM_CS(0);
			cmd_addr[0] = CMD_LY68LXX_WRITE;
	
			cmd_addr[1] = (addr >> 16);
			cmd_addr[2] = (addr >> 8);
			cmd_addr[3] = (addr >> 0);

			
			HAL_SPI_Transmit_DMA(&hspi2,(uint8_t*)cmd_addr,4);
			while(HAL_SPI_GetState(&hspi2) != HAL_SPI_STATE_READY){};
			HAL_SPI_Transmit_DMA(&hspi2,(uint8_t*)buf,len);
			while(HAL_SPI_GetState(&hspi2) != HAL_SPI_STATE_READY){};
				
			SRAM_CS(1);
}




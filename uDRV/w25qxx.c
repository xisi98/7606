#include "main.h"
unsigned short W25QXX_TYPE = W25Q256;	//默认是W25Q256
unsigned char W25QXX_QPI_MODE=0;		//QSPI模式标志:0,SPI模式;   1,QPI模式.

extern SPI_HandleTypeDef hspi2;

void spi_send(u8 *buf, u16 len)
{
		HAL_SPI_Transmit_DMA(&hspi2,buf,len);
		while(HAL_SPI_GetState(&hspi2) != HAL_SPI_STATE_READY){};	
}


void spi_receive(u8* buf,u16 len)
{
		HAL_SPI_Receive_DMA(&hspi2,buf,len);
		while(HAL_SPI_GetState(&hspi2) != HAL_SPI_STATE_READY){};	
}


//4Kbytes为一个Sector
//16个扇区为1个Block
//W25Q256
//容量为32M字节,共有512个Block,8192个Sector 
													 
//初始化SPI FLASH的IO口
void W25QXX_Init(void)
{ 
  unsigned char temp,command;   
 	W25QXX_Qspi_Disable();			//使能QSPI模式
	W25QXX_TYPE = W25QXX_ReadID();	//读取FLASH ID.
	
	//printf("[W25QXX_Init] ID:%x\r\n",W25QXX_TYPE);
	if(W25QXX_TYPE == W25Q256||W25QXX_TYPE == W25Q512)        //SPI FLASH为W25Q256
	{
    //printf("W25QXX_TYPE == W25Q256||W25QXX_TYPE == W25Q512\r\n");
		temp = W25QXX_ReadSR(3);      //读取状态寄存器3，判断地址模式
		//printf("W25QXX_ReadSR %d\r\n",temp);
		if((temp&0X01)==0)			//如果不是4字节地址模式,则进入4字节地址模式
		{ 
			W25QXX_Write_Enable();	//写使能
			W25QXX_CS_LOW();
		 // printf("W25X_Enable4ByteAddr\r\n");
			command = W25X_Enable4ByteAddr;
			spi_send(&command,1);
			W25QXX_CS_HIGH();
		}

	}
}  


//W25QXX退出QSPI模式 
void W25QXX_Qspi_Disable(void)
{ 
	W25QXX_CS_LOW();
	unsigned char	command = W25X_ExitQPIMode;
	spi_send(&command,1);
	W25QXX_CS_HIGH();
	W25QXX_QPI_MODE=0;				//标记SPI模式
}

//读取W25QXX的状态寄存器，W25QXX一共有3个状态寄存器
//状态寄存器1：
//BIT7  6   5   4   3   2   1   0
//SPR   RV  TB BP2 BP1 BP0 WEL BUSY
//SPR:默认0,状态寄存器保护位,配合WP使用
//TB,BP2,BP1,BP0:FLASH区域写保护设置
//WEL:写使能锁定
//BUSY:忙标记位(1,忙;0,空闲)
//默认:0x00
//状态寄存器2：
//BIT7  6   5   4   3   2   1   0
//SUS   CMP LB3 LB2 LB1 (R) QE  SRP1
//状态寄存器3：
//BIT7      6    5    4   3   2   1   0
//HOLD/RST  DRV1 DRV0 (R) (R) WPS ADP ADS
//regno:状态寄存器号，范:1~3
//返回值:状态寄存器值
unsigned char W25QXX_ReadSR(unsigned char regno)   
{  
	unsigned char byte=0,command=0; 
    switch(regno)
    {
        case 1:
            command=W25X_ReadStatusReg1;    //读状态寄存器1指令
            break;
        case 2:
            command=W25X_ReadStatusReg2;    //读状态寄存器2指令
            break;
        case 3:
            command=W25X_ReadStatusReg3;    //读状态寄存器3指令
            break;
        default:
            command=W25X_ReadStatusReg1;    
            break;
    }   
		
		W25QXX_CS_LOW();
		spi_send(&command,1);
		spi_receive(&byte,1);	 
		W25QXX_CS_HIGH();
		
		return byte;   
}   

//写W25QXX状态寄存器
void W25QXX_Write_SR(unsigned char regno,unsigned char sr)   
{   
    unsigned char command=0;
    switch(regno)
    {
        case 1:
            command = W25X_WriteStatusReg1;    //写状态寄存器1指令
            break;
        case 2:
            command = W25X_WriteStatusReg2;    //写状态寄存器2指令
            break;
        case 3:
            command = W25X_WriteStatusReg3;    //写状态寄存器3指令
            break;
        default:
            command = W25X_WriteStatusReg1;    
            break;
    }
		
		W25QXX_CS_LOW();
		spi_send(&command,1);
		spi_receive(&sr,1);	 
		W25QXX_CS_HIGH();
		
}  

//W25QXX写使能	
//将S1寄存器的WEL置位   
void W25QXX_Write_Enable(void)   
{
	W25QXX_CS_LOW();
	unsigned char cmd = W25X_WriteEnable;
	spi_send(&cmd,1);
	W25QXX_CS_HIGH();
} 

//W25QXX写禁止	
//将WEL清零  
void W25QXX_Write_Disable(void)   
{  
	W25QXX_CS_LOW();
	unsigned char cmd = W25X_WriteDisable;
	spi_send(&cmd,1);
	W25QXX_CS_HIGH();
} 

//返回值如下:				   
//0XEF13,表示芯片型号为W25Q80  
//0XEF14,表示芯片型号为W25Q16    
//0XEF15,表示芯片型号为W25Q32  
//0XEF16,表示芯片型号为W25Q64 
//0XEF17,表示芯片型号为W25Q128 	  
//0XEF18,表示芯片型号为W25Q256
unsigned short W25QXX_ReadID(void)
{
	unsigned char temp[2];
	unsigned short deviceid;
	unsigned char cmd = W25X_ManufactDeviceID;
	W25QXX_CS_LOW();
	spi_send(&cmd,1);
	cmd = 0;
	spi_send(&cmd,1);
	spi_send(&cmd,1);
	spi_send(&cmd,1);
	spi_receive(temp,2);
	W25QXX_CS_HIGH();
	deviceid=(temp[0]<<8)|temp[1];
	return deviceid;
}    

//读取SPI FLASH, 
//在指定地址开始读取指定长度的数据
//pBuffer:数据存储区
//ReadAddr:开始读取的地址(最大32bit)
//NumByteToRead:要读取的字节数(最大65535)
void W25QXX_Read(unsigned char* pBuffer,unsigned int ReadAddr,unsigned short NumByteToRead)   
{
	W25QXX_CS_LOW();

	unsigned char cmd = W25X_ReadData;
	unsigned char addr[4];
	unsigned int addr32 = ReadAddr;

  addr[0] = addr32>>24;
	addr[1] = addr32>>16;
	addr[2] = addr32>>8;
	addr[3] = addr32;
  
	spi_send(&cmd,1);
	spi_send(addr,4);
	spi_receive(pBuffer,NumByteToRead);

	W25QXX_CS_HIGH();
}  

//SPI在一页(0~65535)内写入少于256个字节的数据
//在指定地址开始写入最大256字节的数据
//pBuffer:数据存储区
//WriteAddr:开始写入的地址(最大32bit)
//NumByteToWrite:要写入的字节数(最大256),该数不应该超过该页的剩余字节数!!!	 
void W25QXX_Write_Page(unsigned char* pBuffer,unsigned int WriteAddr,unsigned short NumByteToWrite)
{
	W25QXX_Write_Enable();					//写使能
	W25QXX_CS_LOW();
	unsigned char cmd = W25X_PageProgram;
	unsigned char addr[4];
	unsigned int addr32 = WriteAddr;

  addr[0] = addr32>>24;
	addr[1] = addr32>>16;
	addr[2] = addr32>>8;
	addr[3] = addr32;
	
	spi_send(&cmd,1);
	spi_send(addr,4);
	spi_send(pBuffer,NumByteToWrite);

	W25QXX_CS_HIGH();
	W25QXX_Wait_Busy();					   //等待写入结束
} 

//无检验写SPI FLASH 
//必须确保所写的地址范围内的数据全部为0XFF,否则在非0XFF处写入的数据将失败!
//具有自动换页功能 
//在指定地址开始写入指定长度的数据,但是要确保地址不越界!
//pBuffer:数据存储区
//WriteAddr:开始写入的地址(最大32bit)
//NumByteToWrite:要写入的字节数(最大65535)
//CHECK OK
void W25QXX_Write_NoCheck(unsigned char* pBuffer,unsigned int WriteAddr,unsigned short NumByteToWrite)   
{ 			 		 
	unsigned short pageremain;	   
	pageremain = 256 - WriteAddr % 256; //单页剩余的字节数		 	    
	if(NumByteToWrite <= pageremain)
	{
		pageremain = NumByteToWrite;//不大于256个字节
	}
	
	while(1)
	{
		W25QXX_Write_Page(pBuffer,WriteAddr,pageremain);
		
		if(NumByteToWrite == pageremain)
		{
			break;//写入结束了
		}
	 	else //NumByteToWrite>pageremain
		{
			pBuffer += pageremain;
			WriteAddr += pageremain;	

			NumByteToWrite -= pageremain;			  //减去已经写入了的字节数
			
			if(NumByteToWrite > 256)
			{
				pageremain = 256; //一次可以写入256个字节
			}
			else 
			{
				pageremain = NumByteToWrite; 	  //不够256个字节了
			}
		}
	}   
} 

//写SPI FLASH  
//在指定地址开始写入指定长度的数据
//该函数带擦除操作!
//pBuffer:数据存储区
//WriteAddr:开始写入的地址(最大32bit)						
//NumByteToWrite:要写入的字节数(最大65535)   

unsigned char W25QXX_BUFFER[4096];  
void W25QXX_Write(unsigned char* pBuffer,unsigned int WriteAddr,unsigned short NumByteToWrite)   
{
	unsigned int secpos;
	unsigned short secoff;
	unsigned short secremain;	   
 	unsigned short i;    
	unsigned char * W25QXX_BUF;	  
   W25QXX_BUF = W25QXX_BUFFER;	     
 	secpos = WriteAddr / 4096;//扇区地址  
	secoff = WriteAddr % 4096;//在扇区内的偏移
	secremain = 4096 - secoff;//扇区剩余空间大小   
	
 	//printf("ad:%X,nb:%X\r\n",WriteAddr,NumByteToWrite);//测试用
 	if(NumByteToWrite <= secremain)
	{
		secremain = NumByteToWrite;//不大于4096个字节
	}

	while(1) 
	{
		W25QXX_Read(W25QXX_BUF,secpos*4096,4096);//读出整个扇区的内容
		
		for(i=0;i<secremain;i++)//校验数据
		{
			if(W25QXX_BUF[secoff+i]!=0XFF)
			{
				break;//需要擦除  	  
			}
		}
		
		if(i<secremain)//需要擦除
		{
			W25QXX_Erase_Sector(secpos);//擦除这个扇区
			
			for(i=0;i<secremain;i++)	   //复制
			{
				W25QXX_BUF[i + secoff] = pBuffer[i];	  
			}
			W25QXX_Write_NoCheck(W25QXX_BUF,secpos*4096,4096);//写入整个扇区  

		}
		else 
		{
			W25QXX_Write_NoCheck(pBuffer,WriteAddr,secremain);//写已经擦除了的,直接写入扇区剩余区间.
		}
		
		if(NumByteToWrite == secremain)
		{
			break;//写入结束了
		}
		else//写入未结束
		{
			secpos++;//扇区地址增1
			secoff=0;//偏移位置为0 	 

		  pBuffer += secremain;  //指针偏移
			WriteAddr += secremain;//写地址偏移	   
		  NumByteToWrite -= secremain;				//字节数递减
			
			if(NumByteToWrite > 4096)
			{
				secremain = 4096;	//下一个扇区还是写不完
			}
			else
			{
				secremain = NumByteToWrite;			//下一个扇区可以写完了
			}
		}
		rt_thread_delay(10);
	}
}

//擦除整个芯片		  
//等待时间超长...
void W25QXX_Erase_Chip(void)   
{                                   
	W25QXX_Write_Enable();					//SET WEL 
	W25QXX_Wait_Busy();   
			
	W25QXX_CS_LOW();

	unsigned char cmd = W25X_ChipErase;
	spi_send(&cmd,1);
			
	W25QXX_CS_HIGH();


	W25QXX_Wait_Busy();						//等待芯片擦除结束
} 

//擦除一个扇区
//Dst_Addr:扇区地址 根据实际容量设置
//擦除一个扇区的最少时间:150ms
void W25QXX_Erase_Sector(unsigned int Dst_Addr)   
{  
		unsigned char addr[4];
		unsigned int addr32 = Dst_Addr*4096;

  addr[0] = addr32>>24;
	addr[1] = addr32>>16;
	addr[2] = addr32>>8;
	addr[3] = addr32;
	
		W25QXX_Write_Enable();                  //SET WEL 	 
		W25QXX_Wait_Busy();  
	
		W25QXX_CS_LOW();

		unsigned char cmd = W25X_SectorErase;		//0x20 
	
		spi_send(&cmd,1);
		spi_send(addr,4);
	
		W25QXX_CS_HIGH();


		W25QXX_Wait_Busy();   				    //等待擦除完成
}

//等待空闲
void W25QXX_Wait_Busy(void)   
{   
	while((W25QXX_ReadSR(1)&0x01)==0x01);   // 等待BUSY位清空
}   



void w25_tick_delay(uint32_t t)
{
    while(t--);
}

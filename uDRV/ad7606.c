#include "main.h"

__UADC _uadc;

extern SPI_HandleTypeDef hspi1;
extern DMA_HandleTypeDef hdma_spi1_rx;
extern DMA_HandleTypeDef hdma_spi1_tx;

void SPI1_DMA_Error(DMA_HandleTypeDef *hdma);
void SPI1_DMA_Buffer_A_Complete(DMA_HandleTypeDef *hdma);
void SPI1_DMA_Buffer_B_Complete(DMA_HandleTypeDef *hdma);
void adc_BufFull_task();

 __DMABUF _dmaBuf;
 
//获取adc数值, 10K定时器
static int16 txBuf[10],rxBuf[10];	// adc的spi接口 读取写入fifo

/* USER CODE BEGIN 2 */
void SPI1_DMA_Init(void)
{
    __HAL_RCC_DMA2_CLK_ENABLE();
    
    // 1. 统一使用HAL库配置
    if (HAL_DMA_Init(&hdma_spi1_rx) != HAL_OK) {
        Error_Handler();
    }
    
    // 2. 设置回调函数
    hdma_spi1_rx.XferCpltCallback = SPI1_DMA_Buffer_A_Complete;
    hdma_spi1_rx.XferM1CpltCallback = SPI1_DMA_Buffer_B_Complete;
    hdma_spi1_rx.XferErrorCallback = SPI1_DMA_Error;
    
    // 3. 使用HAL库提供的双缓冲启动函数
    HAL_StatusTypeDef status = HAL_DMAEx_MultiBufferStart_IT(
        &hdma_spi1_rx,
        (uint32_t)&hspi1.Instance->DR,  // 外设地址(SPI数据寄存器)
        (uint32_t)&_dmaBuf.ad_rev_buf_A,          // 内存地址0
        (uint32_t)&_dmaBuf.ad_rev_buf_B,          // 内存地址1(双缓冲)
        DMA_REV_SIZE                    // 数据长度
    );
    
    if (status != HAL_OK) {
        Error_Handler();
    } 
    
    // 4. 启用SPI DMA接收
    __HAL_SPI_ENABLE(&hspi1);
    SET_BIT(hspi1.Instance->CR2, SPI_CR2_RXDMAEN);
}
/* USER CODE END 2 */


// 2. 定义DMA回调函数
void SPI1_DMA_Buffer_A_Complete(DMA_HandleTypeDef *hdma)
{
		AD_CS_HIGH();
		_uadc.dmaFifoFlag = fifo_flag_A;
		adc_BufFull_task(0);
	_uadc.dmaFifoFlag = fifo_flag_idle;
}

void SPI1_DMA_Buffer_B_Complete(DMA_HandleTypeDef *hdma)
{
		AD_CS_HIGH();
		_uadc.dmaFifoFlag = fifo_flag_B;
		adc_BufFull_task();
	_uadc.dmaFifoFlag = fifo_flag_idle;
}




void adc_BufFull_task()
{

		//ADC任务 如果没开启通道则直接退出
		if(_framDatas._adcParam.adc_ch_Enable == 0)
		{
			_adcFunctionParam.deviceWorkMode = _deviceWorkMode_Stop;
			return;
		}
		
		if(_uadc.dmaFifoFlag == fifo_flag_A)
		{
			for(u8 i=0;i<8;i+=2)
			{
				if(((_framDatas._adcParam.adc_diff_Enable>>(i/2))&1))
				{
 					_uadc.getAdc[i] = _dmaBuf.ad_rev_buf_A[i] - _dmaBuf.ad_rev_buf_A[i+1];
					_uadc.getAdc_Buf256[i][_uadc.getAdc_BufIndex256]=_uadc.getAdc[i];
					_uadc.getAdc[i+1] = _dmaBuf.ad_rev_buf_A[i+1] - _dmaBuf.ad_rev_buf_A[i];
					_uadc.getAdc_Buf256[i+1][_uadc.getAdc_BufIndex256]=_uadc.getAdc[i+1];
				}
				else
				{
					_uadc.getAdc[i] = _dmaBuf.ad_rev_buf_A[i];
					_uadc.getAdc_Buf256[i][_uadc.getAdc_BufIndex256]=_uadc.getAdc[i];
					_uadc.getAdc[i+1] = _dmaBuf.ad_rev_buf_A[i+1];
					_uadc.getAdc_Buf256[i+1][_uadc.getAdc_BufIndex256]=_uadc.getAdc[i+1];
				}
			}
		}
		else if(_uadc.dmaFifoFlag == fifo_flag_B)
		{
			for(u8 i=0;i<8;i+=2)
			{
				if(((_framDatas._adcParam.adc_diff_Enable>>(i/2))&1))
				{
					_uadc.getAdc[i] = _dmaBuf.ad_rev_buf_B[i] - _dmaBuf.ad_rev_buf_B[i+1];
					_uadc.getAdc_Buf256[i][_uadc.getAdc_BufIndex256]=_uadc.getAdc[i];
					_uadc.getAdc[i+1] = _dmaBuf.ad_rev_buf_B[i+1] - _dmaBuf.ad_rev_buf_B[i];
					_uadc.getAdc_Buf256[i+1][_uadc.getAdc_BufIndex256]=_uadc.getAdc[i+1];
				}
				else
				{
					_uadc.getAdc[i] = _dmaBuf.ad_rev_buf_B[i];
					_uadc.getAdc_Buf256[i][_uadc.getAdc_BufIndex256]=_uadc.getAdc[i];
					_uadc.getAdc[i+1] = _dmaBuf.ad_rev_buf_B[i+1];
					_uadc.getAdc_Buf256[i+1][_uadc.getAdc_BufIndex256]=_uadc.getAdc[i+1];
				}
			}
		}
	
		_uadc.getAdc_BufIndex256++;
		
		
		//如果是在线记录仪模式
 		if(_adcFunctionParam.deviceWorkMode == _deviceWorkMode_onlineRecord)
		{
				if(_adcFunctionParam.recordOnce_MaxDataLen == 0)
				{
					_adcFunctionParam.deviceWorkMode = _deviceWorkMode_Stop;
					return;
				}
				
				if(_uadc.recordAB_flag == 0)
				{
					//处理通道选择, 只采集选中的通道
					for(u8 i=0;i<8;i++)
					{
						if(_framDatas._adcParam.adc_ch_Enable & (1<<i))
						{
							if(_uadc.adc_collectIndex < (_adcFunctionParam.recordOnce_MaxDataLen-1))
							{
								_adcBuf.data[_uadc.adc_collectIndex++] = SWAP16(_uadc.getAdc[i]);
							}
							else if(_uadc.adc_collectIndex == (_adcFunctionParam.recordOnce_MaxDataLen-1))
							{
								_adcBuf.data[_uadc.adc_collectIndex] = SWAP16(_uadc.getAdc[i]);
								_uadc.adc_collectIndex = 0;

								_uadc.recordAB_flag = 1;

								_adcFunctionParam.adc_collectFullFlag = 2;
								break;
							}
						}
					}
				}
				else if(_uadc.recordAB_flag == 1)
				{
					//处理通道选择, 只采集选中的通道
					for(u8 i=0;i<8;i++)
					{
						if(_framDatas._adcParam.adc_ch_Enable & (1<<i))
						{
							if(_uadc.adc_collectIndex < (_adcFunctionParam.recordOnce_MaxDataLen-1))
							{
								_adcBufB.data[_uadc.adc_collectIndex++] = SWAP16(_uadc.getAdc[i]);
							}
							else if(_uadc.adc_collectIndex == (_adcFunctionParam.recordOnce_MaxDataLen-1))
							{
								_adcBufB.data[_uadc.adc_collectIndex] = SWAP16(_uadc.getAdc[i]);
								_uadc.adc_collectIndex = 0;

								_uadc.recordAB_flag = 0;

								_adcFunctionParam.adc_collectFullFlag = 3;
								break;
							}
						}
					}
				}
		}//如果是示波器模式
		else if(_adcFunctionParam.deviceWorkMode == _deviceWorkMode_getWave)
		{
			//找1000次触发, 找不到则直接采集
			//用指定编号通道进行触发

			if(_uadc.trig_flag == 0)
			{
				if((_uadc.getAdc[_framDatas._adcParam.trig_Ch] >= _framDatas._adcParam.trigValue)	&& (_uadc.trig_Data_t < _framDatas._adcParam.trigValue))
				{
					_uadc.trig_flag = 1;
				}
												
				_uadc.trig_Data_t = _uadc.getAdc[_framDatas._adcParam.trig_Ch];
					
				if(_uadc.trig_cnt > _framDatas._adcParam.samplingRate)	//超时未触发到则强制触发
				{
					_uadc.trig_flag = 1;
				}
				_uadc.trig_cnt++;
				
				_uadc.adc_collectIndex = 0;
			}
			
			if(_uadc.trig_flag == 1)
			{
					//处理通道选择, 只采集选中的通道
					for(u8 i=0;i<8;i++)
					{
						if(_framDatas._adcParam.adc_ch_Enable & (1<<i))
						{

							if(_uadc.adc_collectIndex < (ADC_WAVE_ONCE_LEN-1))
							{
								_adcBuf.data[_uadc.adc_collectIndex++] = SWAP16(_uadc.getAdc[i]);
							}
							else if(_uadc.adc_collectIndex == (ADC_WAVE_ONCE_LEN-1))
							{
								_adcBuf.data[_uadc.adc_collectIndex] = SWAP16(_uadc.getAdc[i]);
								_uadc.adc_collectIndex = 0;

								_adcFunctionParam.adc_collectFullFlag = 1;
								_adcFunctionParam.deviceWorkMode = _deviceWorkMode_sendBusy;
								break;
							}
							else
							{
								_uadc.adc_collectIndex = 0;
							}
						}
					}
			}
		}
		else if(_adcFunctionParam.deviceWorkMode == _deviceWorkMode_sramRecord)//SRAM 记录仪功能
		{
				if(_adcFunctionParam.recordOnce_MaxDataLen == 0)
				{
					_adcFunctionParam.deviceWorkMode = _deviceWorkMode_Stop;
					return;
				}
				
				if(_uadc.recordAB_flag == 0)
				{
					//处理通道选择, 只采集选中的通道
					for(u8 i=0;i<8;i++)
					{
						if(_framDatas._adcParam.adc_ch_Enable & (1<<i))
						{

							if(_uadc.adc_collectIndex < (_adcFunctionParam.recordOnce_MaxDataLen-1))
							{
								_adcBuf.data[_uadc.adc_collectIndex++] = SWAP16(_uadc.getAdc[i]);
							}
							else if(_uadc.adc_collectIndex == (_adcFunctionParam.recordOnce_MaxDataLen-1))
							{
								_adcBuf.data[_uadc.adc_collectIndex] = SWAP16(_uadc.getAdc[i]);
								_uadc.adc_collectIndex = 0;

								_uadc.recordAB_flag = 1;

								_adcFunctionParam.adc_collectFullFlag = 4;
								break;
							}
						}
					}
				}
				else if(_uadc.recordAB_flag == 1)
				{
						//处理通道选择, 只采集选中的通道
						for(u8 i=0;i<8;i++)
						{
								if(_framDatas._adcParam.adc_ch_Enable & (1<<i))
								{
										if(_uadc.adc_collectIndex < (_adcFunctionParam.recordOnce_MaxDataLen-1))
										{
											_adcBufB.data[_uadc.adc_collectIndex++] = SWAP16(_uadc.getAdc[i]);
										}
										else if(_uadc.adc_collectIndex == (_adcFunctionParam.recordOnce_MaxDataLen-1))
										{
											_adcBufB.data[_uadc.adc_collectIndex] = SWAP16(_uadc.getAdc[i]);
											_uadc.adc_collectIndex = 0;

											_uadc.recordAB_flag = 0;

											_adcFunctionParam.adc_collectFullFlag = 5;
											break;
										}
								}
						}
				
				}
		}
		else
		{
			_uadc.trig_Data_t = 0xffff;
			_uadc.trig_cnt = 0;
			_uadc.trig_flag = 0;
			_uadc.adc_collectIndex = 0;
			_uadc.recordAB_flag = 0;
		}

}

void SPI1_DMA_Error(DMA_HandleTypeDef *hdma)
{

}


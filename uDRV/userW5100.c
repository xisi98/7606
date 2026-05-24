#include "main.h"

CONFIG_MSG  ConfigMsg;                             // 配置结构体

void spi_send_byte(u8 byte)
{
  spi_transmit_receive8(SPI3, byte);
}

u8 spi_read_byte(void)
{
  u8 rxData = spi_transmit_receive8(SPI3, NULL);
  return rxData;
}

uint16 rxlen=0;

/*MAC地址首字节必须为偶数
  如果多块W5100s网络适配板在同一现场工作，请使用不同的MAC地址
*/
u8 mac[6]={0x00,0x08,0xdc,0x22,0x33,0x33};

/*IP配置方法选择，请自行选择*/
u8  ip_from=IP_FROM_DEFINE;      

/*定义默认IP信息*/
u8 local_ip[4] = {192,168,100,100};                        // 定义W5100s默认IP地址
u8 subnet[4] = {255,255,255,0};                          // 定义W5100s默认子网掩码
u8 gateway[4] = {192,168,100,1};                           // 定义W5100s默认网关
u8 dns_server[4] = {114,114,114,114};                    // 定义W5100s默认DNS

uint16 local_port = 502;                                   // 定义本地端口

///*定义远端IP信息*/
//u8  remote_ip[4] = {192,168,1,10};                      // 远端IP地址
//uint16 remote_port = 8193;                                  // 远端端口号


uint32 ms=0;                                                // 毫秒计数
vu8    ntptimer = 0;                                        // NPT秒计数

void Reset_w5100(void)
{
  HAL_GPIO_WritePin(LAN_RSTN_GPIO_Port,LAN_RSTN_Pin, 0);
  rt_thread_delay(1);  
  HAL_GPIO_WritePin(LAN_RSTN_GPIO_Port,LAN_RSTN_Pin, 1);
  rt_thread_delay(100);  
}

void w5100_init(void)
{
		
	local_ip[0] = _framDatas.serverIp[0];
	local_ip[1] = _framDatas.serverIp[1];
	local_ip[2] = _framDatas.serverIp[2];
	local_ip[3] = _framDatas.serverIp[3];
													
	gateway[0] = _framDatas.serverIp[0];            
	gateway[1] = _framDatas.serverIp[1];            
	gateway[2] = _framDatas.serverIp[2];            
	gateway[3] = 1;   
	
	local_port = _framDatas.serverPort;
	
  reg_wizchip_spi_cbfunc(spi_read_byte,spi_send_byte);          // SPI读写数据函数映射
  reg_wizchip_cs_cbfunc(cs_low,cs_high);                        // SPI片选控制函数映射
		/***** 硬重启w5100 *****/
	Reset_w5100();
	
	PHY_check();
  set_w5100s_mac();                     // 设置W5100SMAC地址
  set_w5100s_netinfo();                 // 设置W5100S网络参数
  sysinit(0x55,0x20);                   // 初始化4个Socket的发送接收缓存大小
//  printf("\r\n TCP Client\r\n");
//  printf(" server IP:%d.%d.%d.%d\r\n",remote_ip[0],remote_ip[1],remote_ip[2],remote_ip[3]);
//  printf(" server port:%d\r\n",remote_port);
//  printf("serverIP:%d %d %d %d \r\n",local_ip[0],local_ip[1],local_ip[2],local_ip[3]);
//  printf("serverPort %d \r\n",local_port);

	rt_thread_delay(100); 


}

u8 net_rx_buf[NET_RX_BUF_LEN];

void  w5100_thread_task()
{
  switch(getSn_SR(SOCK_TCPS))                           // 获取socket的状态
  {
    case SOCK_CLOSED:                                   // socket处于关闭状态
      socket(SOCK_TCPS,Sn_MR_TCP,local_port,Sn_MR_ND);
      break;

    case SOCK_INIT:                                     // socket处于初始化状态
			listen(SOCK_TCPS);                                  // socket建立监听
      break;

    case SOCK_ESTABLISHED:                              // socket处于连接建立状态
      if(getSn_IR(SOCK_TCPS) & Sn_IR_CON)
      {
        setSn_IR(SOCK_TCPS, Sn_IR_CON);                 // 清除接收中断标志位
      }
			
      u16 len = getSn_RX_RSR(SOCK_TCPS);                    // 定义len为已接收数据的长度
      if(len > 0)
      {
				recv(SOCK_TCPS,net_rx_buf,len); 
				if(_netMsg.netRxMsgProcessFlag != netFlag_busy)
				{
					if((len + _netMsg.netRxIndex) < NET_RX_BUF_LEN)
					{
						memcpy((u8*)(_netMsg.netRxBuf + _netMsg.netRxIndex),net_rx_buf,len);
						_netMsg.netRxIndex += len;
					}
					else
					{
						disconnect(SOCK_TCPS);                            // 断开当前TCP连接
						close(SOCK_TCPS);                                 // 关闭当前所使用socket
						_netMsg.netRxIndex = 0;
					}
					
					_netMsg.netRxFinishTick = 0;
				}			}
      break;

    case SOCK_CLOSE_WAIT:                               // socket处于等待关闭状态
      disconnect(SOCK_TCPS);                            // 断开当前TCP连接
      close(SOCK_TCPS);                                 // 关闭当前所使用socket
			//printf("SOCK_CLOSE_WAIT\r\n");
      break;
  }
}


void cs_high(void)
{
	LAN_CSn_HIGH(); 
}

void cs_low(void)
{
	LAN_CSn_LOW(); 
}


/**
*@brief  读取PHY寄存器数据
*@param  无
*@return PHYSR寄存器数值
*/
u8 getPHYStatus( void )
{
  return IINCHIP_READ(PHYSR);
}

/**
*@brief  检测物理层连接
*@param  无
*@return 无
*/
void PHY_check(void)
{
  u8 PHY_connect=0;
  PHY_connect = 0x01 & getPHYStatus();
	
  if(PHY_connect==0)
  {
    //printf("check net cable connect?\r\n");
    PHY_connect = 0;
    do
    {
      close(PHY_connect++);
    }while(PHY_connect < 4);
		
    PHY_connect = 0;
    while(PHY_connect == 0) 
		{ 
      PHY_connect=0x01&getPHYStatus();  
      //printf(" .");
      rt_thread_delay(500);
    }
    //printf("cable connected\r\n");  
  }
}


/**
*@brief  配置W5100S的MAC地址
*@param  无
*@return 无
*/
void set_w5100s_mac(void)
{
  // 以下配置信息，根据需要选用  
  ConfigMsg.sw_ver[0]=FW_VER_HIGH;
  ConfigMsg.sw_ver[1]=FW_VER_LOW;  
  u32 UID = HAL_GetUIDw0();
	mac[3] = UID>>16;
	mac[4] = UID>>8;
	mac[5] = UID;
  memcpy(ConfigMsg.mac, mac, 6);
	
  setSHAR(ConfigMsg.mac);
  getSHAR(mac);
  //printf(" W5100S MAC  : %02x.%02x.%02x.%02x.%02x.%02x\r\n", mac[0],mac[1],mac[2],mac[3],mac[4],mac[5]);
}
  
/**
*@brief  配置W5100s的IP地址
*@param  无
*@return 无
*/
void set_w5100s_netinfo(void)
{
#ifdef  _HTTP_SERVER_H_
	u8 temp;
#endif
  // 复制定义的配置信息到配置结构体
  memcpy(ConfigMsg.mac, mac, 6);
  memcpy(ConfigMsg.lip,local_ip,4);
  memcpy(ConfigMsg.sub,subnet,4);
  memcpy(ConfigMsg.gw,gateway,4);
  memcpy(ConfigMsg.dns,dns_server,4);
#ifdef  _HTTP_SERVER_H_
/*仅在使用HTTP Server例程时生效，使用请检查"http_server.h"头文件的引用*/
  ReadFlashNBtye(0,&temp,1);
  if(temp != 255)
    ip_from = IP_FROM_FLASH;
  else
    ip_from = IP_FROM_DEFINE;
#endif
  switch(ip_from)
  {
    case IP_FROM_DEFINE:
      printf("Code IP:\r\n");
      break;
#ifdef  _HTTP_SERVER_H_      
    case IP_FROM_FLASH:
      printf(" Flash IP：\r\n");
      ReadFlashNBtye(0,ConfigMsg.lip,12);
      break;
#endif
  }
  setSUBR(ConfigMsg.sub);
  setGAR(ConfigMsg.gw);
  setSIPR(ConfigMsg.lip);
  printf("device net info:\r\n");

  getSIPR (local_ip);      
  printf("IP   : %d.%d.%d.%d\r\n", local_ip[0],local_ip[1],local_ip[2],local_ip[3]);
  getSUBR(subnet);
  printf("NET MASK : %d.%d.%d.%d\r\n", subnet[0],subnet[1],subnet[2],subnet[3]);
  getGAR(gateway);
  printf("GATEWAY  : %d.%d.%d.%d\r\n", gateway[0],gateway[1],gateway[2],gateway[3]);
}

/**
*@brief  设置4个socket收发缓存大小
*@param  tx_size:发送缓存；rx_size:接收缓存
*@return 无
//RX memory size register, R/W, default=0x55
//--------------------------------------------------------    S1      S0      Memory size
//  Socket3    |  Socket2    |  Socket1    |  Socket0    |    0       0           1KB
//-------------|-------------|-------------|-------------|    0       1           2KB
//S1       S0  |S1       S0  |S1       S0  |S1       S0  |    1       0           4KB
//--------------------------------------------------------    1       1           8KB
*/
void sysinit(u8 tx_size,u8 rx_size)
{
	IINCHIP_WRITE(RMSR,tx_size);
	IINCHIP_WRITE(TMSR,rx_size);
}

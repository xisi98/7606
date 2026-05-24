
/*  */
#ifndef _w5100_H_
#define _w5100_H_
#ifdef __cplusplus
 extern "C" {
#endif

#include "main.h"

typedef  void (*pFunction)(void);

extern uint16 rxlen;
extern uint8  rxbuf[1024];
extern u8 Connect_flag;

extern uint8  local_ip[4];                             // 定义W5100s默认IP地址
extern uint8  subnet[4];                               // 定义W5100s默认子网掩码
extern uint8  gateway[4];                              // 定义W5100s默认网关
extern uint8  dns_server[4];                           // 定义W5100s默认DNS服务器地址

extern uint8  remote_ip[4];                            // 远端IP地址
extern uint16 remote_port;                             // 远端端口号
extern uint16 local_port;                              // 定义本地端口

extern uint32 dhcp_time;                               // DHCP运行计数
extern vu8    ntptimer;                                // NTP运行计数

#define TX_RX_MAX_BUF_SIZE      2048

#define IP_FROM_DEFINE          0                      // 使用初始定义的IP信息
#define IP_FROM_DHCP            1                      // 使用DHCP获取IP信息
#define IP_FROM_FLASH           2                      // 从FLASH中读取IP信息
    
#define FW_VER_HIGH             1
#define FW_VER_LOW              0

extern uint8 ip_from;                                  // 选择IP信息配置源

#define LAN_RSTn_HIGH()  HAL_GPIO_WritePin(LAN_RST_GPIO_Port, LAN_RST_Pin, GPIO_PIN_SET)
#define LAN_RSTn_LOW()   HAL_GPIO_WritePin(LAN_RST_GPIO_Port, LAN_RST_Pin, GPIO_PIN_RESET)

#define LAN_CSn_HIGH()   HAL_GPIO_WritePin(LAN_CS_GPIO_Port, LAN_CS_Pin, GPIO_PIN_SET)
#define LAN_CSn_LOW()    HAL_GPIO_WritePin(LAN_CS_GPIO_Port, LAN_CS_Pin, GPIO_PIN_RESET)
#pragma pack(1)
/*此 结构体定义了W5100S可供配置的主要参数*/
typedef struct _CONFIG_MSG                      
{
  uint8 mac[6];            // MAC地址
  uint8 lip[4];            // local IP本地IP地址
  uint8 sub[4];            // 子网掩码
  uint8 gw[4];             // 网关  
  uint8 dns[4];            // DNS服务器地址
  uint8 rip[4];            // remote IP远程IP地址
  uint8 sw_ver[2];         // 软件版本号
}CONFIG_MSG;

#pragma pack()

extern CONFIG_MSG ConfigMsg;

void w5100_init(void);
void  w5100_thread_task();


void PHY_check(void);
uint8 getPHYStatus( void );
void w5100_sendMsg(u8* sendbuf,u16 len);

void spi_send_byte(uint8 byte);
uint8 spi_read_byte(void);
void cs_low(void);
void cs_high(void);
void set_w5100s_mac(void);
void set_w5100s_netinfo(void);
void sysinit(uint8 tx_size,uint8 rx_size);






#ifdef __cplusplus
}
#endif
#endif




#ifndef __LY68LXX_H_
#define __LY68LXX_H_

#include "main.h"




void ly68lxx_Sram_Read(u8* buf, u32 addr, u32 len);
void ly68lxx_Sram_Write(u8* buf, u32 addr,  u32 len);


void SRAM_CS(u8 __X);

#endif


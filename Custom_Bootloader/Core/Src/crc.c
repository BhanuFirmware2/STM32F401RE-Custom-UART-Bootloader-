#include "crc.h"
#include<stdint.h>

#define RCC_AHB1ENR (*(volatile uint32_t*)0x40023830U)
#define CRC_DR      (*(volatile uint32_t*)0x40023000U)
#define CRC_CR      (*(volatile uint32_t*)0x40023008U)

void CRC_Init(void)
{
	RCC_AHB1ENR |= (1U << 12);
	CRC_CR |= (1U << 0);
}
uint32_t CRC_cal_word(uint32_t data)
{
	CRC_DR = data;
	return CRC_DR;
}

uint32_t CRC_cal_firmware(const uint8_t *data,uint32_t length)
{
	uint32_t i,word;
	if((data==0)||(length==0)||((length%4U)!=0))
	{
		return 0U;
	}
	CRC_Init();
	for(i=0;i<length;i+=4U)
	{
		word=((uint32_t)data[i] << 24) |
			       ((uint32_t)data[i+1U] << 16) |
			       ((uint32_t)data[i+2U] << 8) |
			       ((uint32_t)data[i+3U]);
		CRC_cal_word(word);
	}
	return CRC_DR;
}

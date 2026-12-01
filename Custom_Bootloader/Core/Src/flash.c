#include<stdint.h>
#include "flash.h"

#define FLASH_KEYR (*(volatile uint32_t *)0x40023C04U)
#define FLASH_SR   (*(volatile uint32_t *)0x40023C0CU)
#define FLASH_CR   (*(volatile uint32_t *)0x40023C10U)

#define FLASH_CR_PG   (1U<<0)
#define FLASH_CR_SER  (1U<<1)
#define FLASH_CR_SNB  (0xFU<<3)
#define FLASH_CR_PSIZE (3U<<8)
#define FLASH_CR_STRT  (1U<<16)
#define FLASH_CR_LOCK  (1U<<31)

#define FLASH_SR_BSY  (1U<<16)

void Flash_unlock(void)
{
	if((FLASH_CR & FLASH_CR_LOCK) !=0U )
	{
		FLASH_KEYR = 0x45670123U;
		FLASH_KEYR = 0xCDEF89ABU;
	}
}

void Flash_lock(void)
{
	FLASH_CR |= FLASH_CR_LOCK;
}

void Flash_Eraseapplication(void)
{
	uint32_t sector;
	Flash_unlock();
	for(sector=2U;sector<=7U;sector++)
	{
		while((FLASH_SR & FLASH_SR_BSY) !=0U);
		FLASH_CR &=~(FLASH_CR_SNB|FLASH_CR_PSIZE);

		FLASH_CR |= FLASH_CR_SER;
		FLASH_CR |= (sector <<3);
		FLASH_CR |= (2U <<8);
		FLASH_CR |= FLASH_CR_STRT;
		while((FLASH_SR & FLASH_SR_BSY) !=0U);
		FLASH_CR &= ~FLASH_CR_SER;
	}
	Flash_lock();
}
void Flash_writeword(uint32_t address,uint32_t data)
{
	Flash_unlock();
	while((FLASH_SR & FLASH_SR_BSY) !=0U);
	FLASH_CR &=~FLASH_CR_PSIZE;
	FLASH_CR |=(2U<<8);
	FLASH_CR |= FLASH_CR_PG;
	*(volatile uint32_t *)address=data;
	while((FLASH_SR & FLASH_SR_BSY) !=0U);
	FLASH_CR &= ~FLASH_CR_PG;
	Flash_lock();
}

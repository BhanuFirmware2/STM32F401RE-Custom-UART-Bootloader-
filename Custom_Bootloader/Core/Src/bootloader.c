#include "usart.h"
#include "bootloader.h"
#include "crc.h"
#include "flash.h"
#include<stdint.h>
#include "stm32f4xx.h"
#define MAX_firmwaresize 1024U
static uint8_t firmware_buffer[MAX_firmwaresize ];

#define APPLICATION_START_ADDRESS  0x08008000U

void Bootloader_programfirmware(uint32_t firmware_size)
{
    uint32_t i;
    uint32_t data;

    if((firmware_size % 4U) != 0U)
    {
        USART2_Writestring("\r\n Firmware size is not word aligned\r\n");
        return;
    }

    for(i = 0U; i < firmware_size; i += 4U)
    {
        data = Bootloader_readword(i);

        Flash_writeword(APPLICATION_START_ADDRESS + i, data);
    }

    USART2_Writestring("\r\n Firmware programming completed\r\n");
}

void Bootloader_receivefirmware(uint32_t firmware_size)
{
	uint32_t i;
	if(firmware_size > MAX_firmwaresize)
	{
		USART2_Writestring("\r\nFirmware Large \r\n");
		return;
	}
	USART2_Writestring("\r\nSend firmware binary \r\n");
	for(i=0;i<firmware_size;i++)
	{
		firmware_buffer[i]=(uint8_t)USART2_ReadChar();
	}
	USART2_Writestring("\r\n completed \r\n");
}


uint32_t Bootloader_receiveFirmwaresize(void)
{
	uint8_t b0,b1,b2,b3;
	uint32_t size;

	b0=(uint8_t)USART2_ReadChar();
	b1=(uint8_t)USART2_ReadChar();
	b2=(uint8_t)USART2_ReadChar();
	b3=(uint8_t)USART2_ReadChar();

	size=((uint32_t)b3<<24)| ((uint32_t)b2<<16)|((uint32_t)b1<<8)|((uint32_t)b0);
	return size;
}


uint32_t Bootloader_readword(uint32_t index)
{
	return ((uint32_t)firmware_buffer[index])|
			((uint32_t)firmware_buffer[index+1U]<<8)|
			((uint32_t)firmware_buffer[index+2U]<<16)|
			((uint32_t)firmware_buffer[index+3U]<<24);
}


uint8_t Bootloader_validatestack(uint32_t stackaddress)
{
	if((stackaddress>=0x20000000U)&&(stackaddress<=0x20018000U)&&((stackaddress & 0x7U)==0U))
	{
		return 1U;
	}
	else
	{
		return 0U;
	}
}


uint8_t Bootloader_validateresethandler(uint32_t resethandler)
{
	if(((resethandler & 1U)!=0U)&&((resethandler & ~1U)>=0x08008000U)&&((resethandler & ~1U)< 0x08080000U))
	{
		return 1U;
	}
	else
	{
		return 0U;
	}
}

uint32_t Bootloader_receiveCRC(void)
{
    uint8_t b0, b1, b2, b3;
    uint32_t crc;

    b0 = (uint8_t)USART2_ReadChar();
    b1 = (uint8_t)USART2_ReadChar();
    b2 = (uint8_t)USART2_ReadChar();
    b3 = (uint8_t)USART2_ReadChar();

    crc = ((uint32_t)b3 << 24) |
          ((uint32_t)b2 << 16) |
          ((uint32_t)b1 << 8)  |
          ((uint32_t)b0);

    return crc;
}

void Bootloader_JumpToApplication(void)
{
    uint32_t stackaddress;
    uint32_t resethandler;

    stackaddress = *(volatile uint32_t*)0x08008000U;

    resethandler = *(volatile uint32_t*)0x08008004U;

    if((Bootloader_validatestack(stackaddress) == 1U) &&
       (Bootloader_validateresethandler(resethandler) == 1U))
    {
        SCB->VTOR = 0x08008000U;

        __set_MSP(stackaddress);

        ((void (*)(void))resethandler)();
    }
}

void Bootloader_command(void)
{
    char command;
    uint32_t firmware_size;
    uint32_t stackaddress;
    uint32_t resethandler;
    uint32_t exp_crc;
    uint32_t cal_crc;

    command = USART2_ReadChar();

    if (command == 'C')
    {
    	USART2_Writestring("\r\nBOOTLOADER READY\r\n");
    }
    else if (command == 'U')
    {
    	USART2_Writestring("\r\nUPDATE REQUEST RECEIVED\r\n");
    	firmware_size=Bootloader_receiveFirmwaresize();
    	if(firmware_size == 0x384U)
    	{
    		USART2_Writestring("\r\n Firmware size 900 RECEIVED\r\n");
    		Bootloader_receivefirmware(firmware_size);
    		stackaddress=Bootloader_readword(0U);
    		if(Bootloader_validatestack(stackaddress)==1U)
    		{
    			USART2_Writestring("\r\n valid stack address \r\n");
    		}
    		else
    		{
    			USART2_Writestring("\r\n In valid stack address\r\n");
    		}
    		resethandler=Bootloader_readword(4U);
    		if(Bootloader_validateresethandler(resethandler)==1U)
    		{
    			USART2_Writestring("\r\n valid reset hander address \r\n");
    		}
    		else
    		{
    			USART2_Writestring("\r\n invalid valid reset handler  address \r\n");
    		}

    		exp_crc=Bootloader_receiveCRC();
    		cal_crc=CRC_cal_firmware(firmware_buffer,firmware_size);
    		USART2_Writestring("\r\n expected CRC \r\n");
    		USART2_WriteHex(exp_crc);
    		USART2_Writestring("\r\n calucatedCRC \r\n");
    		USART2_WriteHex(cal_crc);
    		if(exp_crc==cal_crc)
    		{

    			USART2_Writestring("\r\n CRC match\r\n");
    			if(Bootloader_validateresethandler(resethandler)==1U && Bootloader_validatestack(stackaddress)==1U )
    			{
    				Flash_Eraseapplication();
    				USART2_Writestring("\r\n application flash erase completed\r\n");
    				Bootloader_programfirmware(firmware_size);
    			}

    		}
    		else
    		{
    			USART2_Writestring("\r\nCRC not match\r\n");
    		}

    	}
    	else
    	{
    		USART2_Writestring("\r\n In valid\r\n");
    	}

    }
    else if (command == 'R')
    {
    	USART2_Writestring("\r\nAPPLICATION RUN REQUEST\r\n");
    	USART2_Writestring("JUMP FUNCTION NOT IMPLEMENTED\r\n");
    	Bootloader_JumpToApplication();
    }
    else
    {
    	USART2_Writestring("\r\nINVALID COMMAND\r\n");
    }
}

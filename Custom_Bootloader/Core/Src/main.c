#include "usart.h"
#include "bootloader.h"
int main()
{
	USART_Init();

	USART2_Writestring("\r\n");
	USART2_Writestring("STM32F401RE Custom Boot loader\r\n");
	USART2_Writestring("UART Initialized Successfully\r\n");
	USART2_Writestring("C - CHECK STATUS\r\n");
	USART2_Writestring("U - FIRMWARE UPDATE\r\n");
	USART2_Writestring("R - RUN APPLICATION\r\n");

    while (1)
    {
    	Bootloader_command();
    }
}

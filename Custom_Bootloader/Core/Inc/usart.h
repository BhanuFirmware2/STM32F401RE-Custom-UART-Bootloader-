#ifndef USART_H
#define USART_H
#include<stdint.h>
void USART_Init(void);
void USART2_WriteChar(char ch);
void USART2_Writestring(const char *str);
char USART2_ReadChar(void);
void USART2_WriteHex(uint32_t value);
#endif

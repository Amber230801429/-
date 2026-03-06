#ifndef __USART_H
#define	__USART_H

#include "stm32f10x.h"
#include <stdio.h>

#define USART_DEBUG		USART2		



void Usart1_Init(unsigned int baud);


void Usart2_Init(unsigned int baud);


void Usart3_Init(unsigned int baud);


int fputc(int ch, FILE *f);


void Usart_SendString(USART_TypeDef *USARTx, unsigned char *str, unsigned short len);



void UsartPrintf(USART_TypeDef *USARTx, char *fmt,...);






#endif 

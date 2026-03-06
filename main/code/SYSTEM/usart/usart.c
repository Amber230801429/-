

#include "usart.h"
#include <stdarg.h> 
#include <string.h> 
#include <stdio.h>  



void Usart1_Init(unsigned int baud)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef nvic_initstruct; 

	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE);

	
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9; 
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP; 
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GPIOA, &GPIO_InitStructure);

  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10; 
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;	
  GPIO_Init(GPIOA, &GPIO_InitStructure);   

	
	USART_InitStructure.USART_BaudRate = baud;	
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;	
	USART_InitStructure.USART_StopBits = USART_StopBits_1; 	
	USART_InitStructure.USART_Parity = USART_Parity_No ;  
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;	
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART_Init(USART1, &USART_InitStructure);  

	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);	

	nvic_initstruct.NVIC_IRQChannel = USART1_IRQn;
	nvic_initstruct.NVIC_IRQChannelCmd = ENABLE;
	nvic_initstruct.NVIC_IRQChannelPreemptionPriority = 0;
	nvic_initstruct.NVIC_IRQChannelSubPriority = 2; 
	NVIC_Init(&nvic_initstruct);

	USART_Cmd(USART1, ENABLE);
}


void Usart2_Init(unsigned int baud)
{
    GPIO_InitTypeDef gpio_initstruct;
    USART_InitTypeDef usart_initstruct;
    NVIC_InitTypeDef nvic_initstruct;
    
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);   
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);  

    
    gpio_initstruct.GPIO_Mode = GPIO_Mode_AF_PP;
    gpio_initstruct.GPIO_Pin = GPIO_Pin_2;
    gpio_initstruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio_initstruct);

    
    gpio_initstruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    gpio_initstruct.GPIO_Pin = GPIO_Pin_3;
    gpio_initstruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &gpio_initstruct);

    usart_initstruct.USART_BaudRate = baud;
    usart_initstruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;        
    usart_initstruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;                        
    usart_initstruct.USART_Parity = USART_Parity_No;                                    
    usart_initstruct.USART_StopBits = USART_StopBits_1;                                
    usart_initstruct.USART_WordLength = USART_WordLength_8b;                            
    USART_Init(USART2, &usart_initstruct);

    USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);                                  

    nvic_initstruct.NVIC_IRQChannel = USART2_IRQn;
    nvic_initstruct.NVIC_IRQChannelCmd = ENABLE;
    nvic_initstruct.NVIC_IRQChannelPreemptionPriority = 0;
    nvic_initstruct.NVIC_IRQChannelSubPriority = 0; 
    NVIC_Init(&nvic_initstruct);

    USART_Cmd(USART2, ENABLE);                                                        
}


void Usart3_Init(unsigned int baud)
{
    GPIO_InitTypeDef gpio_initstruct;
    USART_InitTypeDef usart_initstruct;
    NVIC_InitTypeDef nvic_initstruct;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);   
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);  

    
    gpio_initstruct.GPIO_Mode = GPIO_Mode_AF_PP;
    gpio_initstruct.GPIO_Pin = GPIO_Pin_10;
    gpio_initstruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &gpio_initstruct);

    
    gpio_initstruct.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    gpio_initstruct.GPIO_Pin = GPIO_Pin_11;
    gpio_initstruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &gpio_initstruct);

    usart_initstruct.USART_BaudRate = baud;
    usart_initstruct.USART_HardwareFlowControl = USART_HardwareFlowControl_None;        
    usart_initstruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;                        
    usart_initstruct.USART_Parity = USART_Parity_No;                                    
    usart_initstruct.USART_StopBits = USART_StopBits_1;                                
    usart_initstruct.USART_WordLength = USART_WordLength_8b;                            
    USART_Init(USART3, &usart_initstruct);

    USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);                                  

    nvic_initstruct.NVIC_IRQChannel = USART3_IRQn;
    nvic_initstruct.NVIC_IRQChannelCmd = ENABLE;
    nvic_initstruct.NVIC_IRQChannelPreemptionPriority = 0;
    nvic_initstruct.NVIC_IRQChannelSubPriority = 1; 
    NVIC_Init(&nvic_initstruct);

    USART_Cmd(USART3, ENABLE);                                                        
}


void Usart_SendString(USART_TypeDef *USARTx, unsigned char *str, unsigned short len)
{

	unsigned short count = 0;

	for(; count < len; count++)
	{
		USART_SendData(USARTx, *str++);									
		while(USART_GetFlagStatus(USARTx, USART_FLAG_TC) == RESET);		
	}

}


void UsartPrintf(USART_TypeDef *USARTx, char *fmt,...)
{
    unsigned char UsartPrintfBuf[296]; 
    va_list ap;
    unsigned char *pStr = UsartPrintfBuf;

    va_start(ap, fmt);
    vsnprintf((char *)UsartPrintfBuf, sizeof(UsartPrintfBuf), fmt, ap); 
    va_end(ap);

    while(*pStr != 0)
    {
        while(USART_GetFlagStatus(USARTx, USART_FLAG_TXE) == RESET); 
        USART_SendData(USARTx, *pStr++);
    }
    while(USART_GetFlagStatus(USARTx, USART_FLAG_TC) == RESET); 
}


 
int fputc(int ch, FILE *f)
{

  USART_SendData(USART_DEBUG, (unsigned char) ch);
  while (!(USART_DEBUG->SR & USART_FLAG_TXE)); 

  return (ch);
}










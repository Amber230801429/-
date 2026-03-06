
#ifndef __ADC_H
#define __ADC_H

#include "stm32f10x.h"




#define ADC_PORT                GPIOA
#define ADC_CLK                 RCC_APB2Periph_ADC1
#define ADC_GPIO_CLK            RCC_APB2Periph_GPIOA


#define ADC_WIND_SPEED_CHANNEL   ADC_Channel_6   
#define ADC_WIND_SPEED_PIN       GPIO_Pin_6      





void adcInit(void);


uint16_t adcGetAverageValue(uint8_t channel, uint8_t times);

#endif 
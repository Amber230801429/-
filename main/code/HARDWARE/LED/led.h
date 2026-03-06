
#ifndef __LED_H
#define __LED_H

#include "stm32f10x.h"                  


#define LED1_PIN                GPIO_Pin_14
#define LED1_PORT               GPIOC
#define LED1_CLK                RCC_APB2Periph_GPIOC


#define LED2_PIN                GPIO_Pin_15
#define LED2_PORT               GPIOC
#define LED2_CLK                RCC_APB2Periph_GPIOC


#define BUZZER_PIN              GPIO_Pin_13
#define BUZZER_PORT             GPIOC
#define BUZZER_CLK              RCC_APB2Periph_GPIOC


#define FAN_PIN                 GPIO_Pin_14
#define FAN_PORT                GPIOB
#define FAN_CLK                 RCC_APB2Periph_GPIOB


#define HEATER_PIN              GPIO_Pin_15
#define HEATER_PORT             GPIOB
#define HEATER_CLK              RCC_APB2Periph_GPIOB


#define HUMIDIFIER_PIN          GPIO_Pin_8
#define HUMIDIFIER_PORT         GPIOA
#define HUMIDIFIER_CLK          RCC_APB2Periph_GPIOA


#define DEHUMIDIFIER_PIN        GPIO_Pin_11
#define DEHUMIDIFIER_PORT       GPIOA
#define DEHUMIDIFIER_CLK        RCC_APB2Periph_GPIOA




void ledBuzzerInit(void);


void led1On(void);
void led1Off(void);
void led1Toggle(void);


void led2On(void);
void led2Off(void);
void led2Toggle(void);


void buzzerOn(void);
void buzzerOff(void);


void fanOn(void);
void fanOff(void);


void heaterOn(void);
void heaterOff(void);


void humidifierOn(void);
void humidifierOff(void);


void dehumidifierOn(void);
void dehumidifierOff(void);

#endif

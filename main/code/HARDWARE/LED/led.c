
#include "led.h"
#include "delay.h"


void ledBuzzerInit(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

	
	GPIO_InitStructure.GPIO_Pin = LED1_PIN;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(LED1_PORT, &GPIO_InitStructure);

	
	GPIO_InitStructure.GPIO_Pin = LED2_PIN;
	GPIO_Init(LED2_PORT, &GPIO_InitStructure);

	
	GPIO_InitStructure.GPIO_Pin = BUZZER_PIN;
	GPIO_Init(BUZZER_PORT, &GPIO_InitStructure);

	
	GPIO_InitStructure.GPIO_Pin = FAN_PIN;
	GPIO_Init(FAN_PORT, &GPIO_InitStructure);

	
	GPIO_InitStructure.GPIO_Pin = HEATER_PIN;
	GPIO_Init(HEATER_PORT, &GPIO_InitStructure);

	
	GPIO_InitStructure.GPIO_Pin = HUMIDIFIER_PIN;
	GPIO_Init(HUMIDIFIER_PORT, &GPIO_InitStructure);

	
	GPIO_InitStructure.GPIO_Pin = DEHUMIDIFIER_PIN;
	GPIO_Init(DEHUMIDIFIER_PORT, &GPIO_InitStructure);

	
	led1Off();
	led2Off();
	buzzerOff();
	fanOff();
	heaterOff();
	humidifierOff();
	dehumidifierOff();
}


void led1On(void)
{
	GPIO_ResetBits(LED1_PORT, LED1_PIN);
}


void led1Off(void)
{
	GPIO_SetBits(LED1_PORT, LED1_PIN);
}


void led1Toggle(void)
{
	if (GPIO_ReadOutputDataBit(LED1_PORT, LED1_PIN) == 0) {
		GPIO_SetBits(LED1_PORT, LED1_PIN);
	} else {
		GPIO_ResetBits(LED1_PORT, LED1_PIN);
	}
}


void led2On(void)
{
	GPIO_ResetBits(LED2_PORT, LED2_PIN);
}


void led2Off(void)
{
	GPIO_SetBits(LED2_PORT, LED2_PIN);
}


void led2Toggle(void)
{
	if (GPIO_ReadOutputDataBit(LED2_PORT, LED2_PIN) == 0) {
		GPIO_SetBits(LED2_PORT, LED2_PIN);
	} else {
		GPIO_ResetBits(LED2_PORT, LED2_PIN);
	}
}


void buzzerOn(void)
{
	GPIO_SetBits(BUZZER_PORT, BUZZER_PIN);
}


void buzzerOff(void)
{
	GPIO_ResetBits(BUZZER_PORT, BUZZER_PIN);
}


void fanOn(void)
{
	GPIO_SetBits(FAN_PORT, FAN_PIN);
}


void fanOff(void)
{
	GPIO_ResetBits(FAN_PORT, FAN_PIN);
}


void heaterOn(void)
{
	GPIO_SetBits(HEATER_PORT, HEATER_PIN);
}


void heaterOff(void)
{
	GPIO_ResetBits(HEATER_PORT, HEATER_PIN);
}


void humidifierOn(void)
{
	GPIO_SetBits(HUMIDIFIER_PORT, HUMIDIFIER_PIN);
}


void humidifierOff(void)
{
	GPIO_ResetBits(HUMIDIFIER_PORT, HUMIDIFIER_PIN);
}


void dehumidifierOn(void)
{
	GPIO_SetBits(DEHUMIDIFIER_PORT, DEHUMIDIFIER_PIN);
}


void dehumidifierOff(void)
{
	GPIO_ResetBits(DEHUMIDIFIER_PORT, DEHUMIDIFIER_PIN);
}
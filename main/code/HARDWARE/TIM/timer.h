
#ifndef __TIMER_H
#define __TIMER_H

#include "stm32f10x.h"




#define TIM2_PRESCALER_VALUE    (72 - 1)    
#define TIM2_PERIOD_VALUE       (1000 - 1)  


extern volatile uint32_t g_system_ticks_ms;


void TIM2_Init(void);

void TIM3_Int_Init(u16 arr,u16 psc);
void TIM4_PWM_Init(u16 arr, u16 psc);

#endif 

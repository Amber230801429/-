
#include "timer.h" 
#include "misc.h"         


volatile uint32_t g_system_ticks_ms = 0;


static void TIM2_NVIC_Config(void);


static void TIM2_NVIC_Config(void)
{
    NVIC_InitTypeDef NVIC_InitStructure;

    
     NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);

    
    NVIC_InitStructure.NVIC_IRQChannel = TIM2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1; 
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;        
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}


void TIM2_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;

    
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    
    TIM_TimeBaseStructure.TIM_Period = TIM2_PERIOD_VALUE;         
    TIM_TimeBaseStructure.TIM_Prescaler = TIM2_PRESCALER_VALUE;   
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;       
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;   
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);

    
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);

    
    TIM2_NVIC_Config();

    
    TIM_ClearFlag(TIM2, TIM_FLAG_Update);

    
    TIM_Cmd(TIM2, ENABLE);
}


 
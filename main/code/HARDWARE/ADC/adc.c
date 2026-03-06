
#include "adc.h"
#include "delay.h" 


void adcInit(void)
{
    ADC_InitTypeDef ADC_InitStructure;
    GPIO_InitTypeDef GPIO_InitStructure;

    
    RCC_APB2PeriphClockCmd(ADC_GPIO_CLK | ADC_CLK, ENABLE);

    
    GPIO_InitStructure.GPIO_Pin = ADC_WIND_SPEED_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_Init(ADC_PORT, &GPIO_InitStructure);

    
    ADC_DeInit(ADC1);
    ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;       
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE; 
    ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_NbrOfChannel = 1;
    ADC_Init(ADC1, &ADC_InitStructure);

    
    ADC_Cmd(ADC1, ENABLE);
    ADC_ResetCalibration(ADC1);
    while (ADC_GetResetCalibrationStatus(ADC1));
    ADC_StartCalibration(ADC1);
    while (ADC_GetCalibrationStatus(ADC1));
}


uint16_t adcGetAverageValue(uint8_t channel, uint8_t times)
{
    uint32_t sum = 0;
    uint8_t i;

    if (times == 0) return 0;

    for (i = 0; i < times; i++)
    {
        
        ADC_RegularChannelConfig(ADC1, channel, 1, ADC_SampleTime_239Cycles5);
        
        ADC_SoftwareStartConvCmd(ADC1, ENABLE);
        
        while (!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC));
        
        sum += ADC_GetConversionValue(ADC1);
        
        delay_us(5);
    }
    
    return sum / times;
} 
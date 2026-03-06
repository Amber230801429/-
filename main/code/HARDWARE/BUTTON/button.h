#ifndef __BUTTON_H
#define __BUTTON_H

#include "stm32f10x.h"


#define BUTTON1_PIN          GPIO_Pin_9
#define BUTTON1_GPIO_PORT    GPIOB
#define BUTTON2_PIN          GPIO_Pin_8
#define BUTTON2_GPIO_PORT    GPIOB
#define BUTTON3_PIN          GPIO_Pin_7
#define BUTTON3_GPIO_PORT    GPIOB
#define BUTTON4_PIN          GPIO_Pin_6
#define BUTTON4_GPIO_PORT    GPIOB


typedef enum {
    BUTTON_STATE_RELEASED,  
    BUTTON_STATE_PRESSED,   
    BUTTON_STATE_LONG_PRESS 
} ButtonState;


typedef enum {
    BUTTON_EVENT_NONE,      
    BUTTON_EVENT_CLICK,     
    BUTTON_EVENT_LONG_PRESS 
} ButtonEvent;


typedef struct {
    GPIO_TypeDef *GPIOx;    
    uint16_t GPIO_Pin;      
    ButtonState state;      
    ButtonEvent event;      
    uint32_t pressTime;     
    uint8_t pressed_debounce_count;  
    uint8_t released_debounce_count; 
} Button;


#define DEBOUNCE_COUNT_THRESHOLD 3


void Button_Init(void);
void Button_Update(uint32_t current_ms_tick);
ButtonEvent Button_GetEvent(Button *button);


extern Button button1;
extern Button button2;
extern Button button3;
extern Button button4;

#endif

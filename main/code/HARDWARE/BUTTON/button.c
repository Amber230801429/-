#include "button.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"
#include "../../SYSTEM/delay/delay.h"  



Button button1 = {BUTTON1_GPIO_PORT, BUTTON1_PIN, BUTTON_STATE_RELEASED, BUTTON_EVENT_NONE, 0, 0, 0};
Button button2 = {BUTTON2_GPIO_PORT, BUTTON2_PIN, BUTTON_STATE_RELEASED, BUTTON_EVENT_NONE, 0, 0, 0};
Button button3 = {BUTTON3_GPIO_PORT, BUTTON3_PIN, BUTTON_STATE_RELEASED, BUTTON_EVENT_NONE, 0, 0, 0};
Button button4 = {BUTTON4_GPIO_PORT, BUTTON4_PIN, BUTTON_STATE_RELEASED, BUTTON_EVENT_NONE, 0, 0, 0};


void Button_Init(void) {
    GPIO_InitTypeDef GPIO_InitStructure;

    
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    
    GPIO_InitStructure.GPIO_Pin = BUTTON1_PIN | BUTTON2_PIN | BUTTON3_PIN | BUTTON4_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;  
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}


void Button_Update(uint32_t current_ms_tick) {
    uint8_t pin_state1 = GPIO_ReadInputDataBit(button1.GPIOx, button1.GPIO_Pin);
    uint8_t pin_state2 = GPIO_ReadInputDataBit(button2.GPIOx, button2.GPIO_Pin);
    uint8_t pin_state3 = GPIO_ReadInputDataBit(button3.GPIOx, button3.GPIO_Pin);

    
    if (pin_state1 == Bit_RESET) { 
        button1.released_debounce_count = 0;
        if (button1.pressed_debounce_count < DEBOUNCE_COUNT_THRESHOLD) {
            button1.pressed_debounce_count++;
        } else { 
            if (button1.state == BUTTON_STATE_RELEASED) {
                button1.state = BUTTON_STATE_PRESSED;
                button1.pressTime = current_ms_tick;
                
            }
        }
    } else { 
        button1.pressed_debounce_count = 0;
        if (button1.released_debounce_count < DEBOUNCE_COUNT_THRESHOLD) {
            button1.released_debounce_count++;
        } else { 
            if (button1.state == BUTTON_STATE_PRESSED) {
                button1.state = BUTTON_STATE_RELEASED;
                button1.event = BUTTON_EVENT_CLICK;
            } else if (button1.state == BUTTON_STATE_LONG_PRESS) {
                button1.state = BUTTON_STATE_RELEASED;
                
                
            }
        }
    }
    
    if (button1.state == BUTTON_STATE_PRESSED) {
        if ((current_ms_tick - button1.pressTime) > 1000) { 
             
            if (button1.pressTime != 0 && button1.pressed_debounce_count >= DEBOUNCE_COUNT_THRESHOLD) {
                 button1.state = BUTTON_STATE_LONG_PRESS;
                 button1.event = BUTTON_EVENT_LONG_PRESS;
            }
        }
    }

    
    if (pin_state2 == Bit_RESET) { 
        button2.released_debounce_count = 0;
        if (button2.pressed_debounce_count < DEBOUNCE_COUNT_THRESHOLD) {
            button2.pressed_debounce_count++;
        } else { 
            if (button2.state == BUTTON_STATE_RELEASED) {
                button2.state = BUTTON_STATE_PRESSED;
                button2.pressTime = current_ms_tick;
            }
        }
    } else { 
        button2.pressed_debounce_count = 0;
        if (button2.released_debounce_count < DEBOUNCE_COUNT_THRESHOLD) {
            button2.released_debounce_count++;
        } else { 
            if (button2.state == BUTTON_STATE_PRESSED) {
                button2.state = BUTTON_STATE_RELEASED;
                button2.event = BUTTON_EVENT_CLICK;
            } else if (button2.state == BUTTON_STATE_LONG_PRESS) {
                button2.state = BUTTON_STATE_RELEASED;
            }
        }
    }
    if (button2.state == BUTTON_STATE_PRESSED) {
        if ((current_ms_tick - button2.pressTime) > 1000) {
            if (button2.pressTime != 0 && button2.pressed_debounce_count >= DEBOUNCE_COUNT_THRESHOLD) {
                 button2.state = BUTTON_STATE_LONG_PRESS;
                 button2.event = BUTTON_EVENT_LONG_PRESS;
            }
        }
    }

    
    if (pin_state3 == Bit_RESET) { 
        button3.released_debounce_count = 0;
        if (button3.pressed_debounce_count < DEBOUNCE_COUNT_THRESHOLD) {
            button3.pressed_debounce_count++;
        } else { 
            if (button3.state == BUTTON_STATE_RELEASED) {
                button3.state = BUTTON_STATE_PRESSED; 
                button3.pressTime = current_ms_tick; 
            }
        }
    } else { 
        button3.pressed_debounce_count = 0;
        if (button3.released_debounce_count < DEBOUNCE_COUNT_THRESHOLD) {
            button3.released_debounce_count++;
        } else { 
            if (button3.state == BUTTON_STATE_PRESSED) { 
                button3.state = BUTTON_STATE_RELEASED;
                button3.event = BUTTON_EVENT_CLICK; 
            } else if (button3.state == BUTTON_STATE_LONG_PRESS) { 
                button3.state = BUTTON_STATE_RELEASED;
                
            }
        }
    }
    
    if (button3.state == BUTTON_STATE_PRESSED) {
        if ((current_ms_tick - button3.pressTime) > 1000) { 
            
            if (button3.pressTime != 0 && button3.pressed_debounce_count >= DEBOUNCE_COUNT_THRESHOLD) {
                 button3.state = BUTTON_STATE_LONG_PRESS;
                 button3.event = BUTTON_EVENT_LONG_PRESS;
            }
        }
    }

    
    uint8_t pin_state4 = GPIO_ReadInputDataBit(button4.GPIOx, button4.GPIO_Pin);
    if (pin_state4 == Bit_RESET) { 
        button4.released_debounce_count = 0;
        if (button4.pressed_debounce_count < DEBOUNCE_COUNT_THRESHOLD) {
            button4.pressed_debounce_count++;
        } else { 
            if (button4.state == BUTTON_STATE_RELEASED) {
                button4.state = BUTTON_STATE_PRESSED;
                button4.pressTime = current_ms_tick;
            }
        }
    } else { 
        button4.pressed_debounce_count = 0;
        if (button4.released_debounce_count < DEBOUNCE_COUNT_THRESHOLD) {
            button4.released_debounce_count++;
        } else { 
            if (button4.state == BUTTON_STATE_PRESSED) {
                button4.state = BUTTON_STATE_RELEASED;
                button4.event = BUTTON_EVENT_CLICK;
            } else if (button4.state == BUTTON_STATE_LONG_PRESS) {
                button4.state = BUTTON_STATE_RELEASED;
            }
        }
    }
    if (button4.state == BUTTON_STATE_PRESSED) {
        if ((current_ms_tick - button4.pressTime) > 1000) {
            if (button4.pressTime != 0 && button4.pressed_debounce_count >= DEBOUNCE_COUNT_THRESHOLD) {
                 button4.state = BUTTON_STATE_LONG_PRESS;
                 button4.event = BUTTON_EVENT_LONG_PRESS;
            }
        }
    }
}


ButtonEvent Button_GetEvent(Button *button) {
    ButtonEvent event = button->event;
    button->event = BUTTON_EVENT_NONE;  
    return event;
}

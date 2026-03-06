/**
 * @file    main.c
 * @brief   主程序，实现OLED显示和基于TIM2中断的任务调度。
 * @date    2024.08.05
 * @version V1.2
 */
#include "stm32f10x.h"

#include "../SYSTEM/delay/delay.h"
#include "../HARDWARE/OLED/OLED.h"
#include "../HARDWARE/TIM/timer.h" 
#include "../HARDWARE/BUTTON/button.h" // 新增BUTTON头文件
#include "../HARDWARE/LED/led.h" // 新增LED和蜂鸣器头文件
#include "../HARDWARE/DHT22/dht22.h" 


// 所有周期/定时任务统一采用volatile定时变量+定时器中断递增+主循环判断方式实现，便于扩展和维护。
static volatile uint32_t g_display_task_counter = 0;  
static volatile uint32_t g_system_ticks_ms_for_display = 0; 
static volatile uint32_t g_second_counter = 0;  // 1秒计数器，用于第4行显示
static volatile uint32_t g_dht22_task_counter = 0;  // 2000ms DHT22采集任务计数器
static volatile uint32_t g_alarm_task_counter = 0;  



static uint8_t g_alarm_active = 0;   // 报警激活标志（1=异常，0=正常）
static uint8_t g_alarm_enabled = 1;  
// --------------------


static float g_temperature = 0.0f;  
static float g_humidity = 0.0f;     
static DHT22_Data g_dht22_data;     



typedef enum {
    PAGE_MAIN,          
    PAGE_TEMP_HIGH,     // 温度上限设置页面
    PAGE_TEMP_LOW,      
    PAGE_HUMI_HIGH,     
    PAGE_HUMI_LOW,      
    PAGE_COUNT          
} PageType;

static PageType g_current_page = PAGE_MAIN;  
// --------------------


static uint8_t g_temp_high = 35;   
static uint8_t g_temp_low = 15;    
static uint8_t g_humi_high = 70;   
static uint8_t g_humi_low = 20;    



static void initSystem(void);
static void initApp(void);
static void mainLoop(void);
static void initOled(void);
static void updateMainPage(void);
static void updateThresholdPage(void);
static void controlTemperatureHumidity(void);
// -------------------

/**
 * @brief  TIM2中断服务函数。
 * @param  None
 * @retval None
 * @note   所有周期任务均采用volatile定时变量+定时器中断递增+主循环判断方式实现。
 */
void TIM2_IRQHandler(void)
{
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET)
    {        
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update); // 清除TIM2更新中断标志位
        g_display_task_counter++;  
        g_second_counter++;        
        g_dht22_task_counter++;    // 递增DHT22采集任务计数器
        g_alarm_task_counter++;    
        if (g_system_ticks_ms_for_display < 0xFFFFFFFF) {
            g_system_ticks_ms_for_display++; 
        }
    }
}


int main(void)
{
    initSystem();
    initApp();
    mainLoop();
    return 0; 
}

/**
 * @brief  初始化系统时钟、延时、定时器、按键等外设。
 * @param  None
 * @retval None
 */
static void initSystem(void)
{
    SystemInit();    
    delay_init(72);  // 延时初始化
    TIM2_Init();     // 初始化TIM2定时器
    Button_Init();   
    ledBuzzerInit(); // 初始化LED和蜂鸣器
    dht22Init();     
}


static void initApp(void)
{
    initOled();      
    delay_ms(500);   // 短暂延时，确保初始化信息显示稳定
}

/**
 * @brief  初始化OLED屏幕的静态显示内容。
 * @param  None
 * @retval None
 * @note   使用智能混合显示函数OLED_ShowMixedString，自动识别汉字和ASCII字符。
 */
static void initOled(void)
{
    OLED_Init();
    OLED_Clear();
    
    OLED_ShowMixedString(1, 0, "温:--C 湿:--%");
    
    OLED_ShowMixedString(2, 0, "风扇:关 加热:关");
    
    OLED_ShowMixedString(3, 0, "加湿:关 除湿:关");
    
    OLED_ShowMixedString(4, 0, "报警:开");
}

/**
 * @brief  更新主页面（显示温湿度数据和继电器状态）。
 * @param  None
 * @retval None
 */
static void updateMainPage(void)
{
    char display_str[32];
    
    
    sprintf(display_str, "温:%.1fC 湿:%.0f%%", g_temperature, g_humidity);
    OLED_ShowMixedString(1, 0, display_str);
    
    
    sprintf(display_str, "风扇:%s 加热:%s", 
        GPIO_ReadOutputDataBit(FAN_PORT, FAN_PIN) ? "开" : "关",
        GPIO_ReadOutputDataBit(HEATER_PORT, HEATER_PIN) ? "开" : "关");
    OLED_ShowMixedString(2, 0, display_str);
    
    // 第3行：加湿和除湿状态
    sprintf(display_str, "加湿:%s 除湿:%s", 
        GPIO_ReadOutputDataBit(HUMIDIFIER_PORT, HUMIDIFIER_PIN) ? "开" : "关",
        GPIO_ReadOutputDataBit(DEHUMIDIFIER_PORT, DEHUMIDIFIER_PIN) ? "开" : "关");
    OLED_ShowMixedString(3, 0, display_str);
    
    
    sprintf(display_str, "报警:%s", g_alarm_enabled ? "开" : "关");
    OLED_ShowMixedString(4, 0, display_str);
}

/**
 * @brief  更新阈值设置页面。
 * @param  None
 * @retval None
 */
static void updateThresholdPage(void)
{
    char display_str[32];
    
    switch (g_current_page)
    {
        case PAGE_TEMP_HIGH:
            OLED_ShowMixedString(1, 0, "温度上限设置");
            sprintf(display_str, "当前值:%d C", g_temp_high);
            OLED_ShowMixedString(2, 0, display_str);
            OLED_ShowMixedString(3, 0, "K2:+ K3:-");
            OLED_ShowMixedString(4, 0, "K1:下一页");
            break;
        case PAGE_TEMP_LOW:
            OLED_ShowMixedString(1, 0, "温度下限设置");
            sprintf(display_str, "当前值:%d C", g_temp_low);
            OLED_ShowMixedString(2, 0, display_str);
            OLED_ShowMixedString(3, 0, "K2:+ K3:-");
            OLED_ShowMixedString(4, 0, "K1:下一页");
            break;
        case PAGE_HUMI_HIGH:
            OLED_ShowMixedString(1, 0, "湿度上限设置");
            sprintf(display_str, "当前值:%d %%", g_humi_high);
            OLED_ShowMixedString(2, 0, display_str);
            OLED_ShowMixedString(3, 0, "K2:+ K3:-");
            OLED_ShowMixedString(4, 0, "K1:下一页");
            break;
        case PAGE_HUMI_LOW:
            OLED_ShowMixedString(1, 0, "湿度下限设置");
            sprintf(display_str, "当前值:%d %%", g_humi_low);
            OLED_ShowMixedString(2, 0, display_str);
            OLED_ShowMixedString(3, 0, "K2:+ K3:-");
            OLED_ShowMixedString(4, 0, "K1:返回主页");
            break;
        default:
            break;
    }
}

/**
 * @brief  温湿度控制函数，根据阈值控制风扇、加热片、加湿器、除湿器。
 * @param  None
 * @retval None
 * @note   温度过高启动风扇，温度过低启动加热片，湿度过低启动加湿器，湿度过高启动除湿器。
 *         参数异常时激活报警。
 */
static void controlTemperatureHumidity(void)
{
    uint8_t temp_abnormal = 0;  // 温度异常标志
    uint8_t humi_abnormal = 0;  
    
    
    if (g_temperature > (float)g_temp_high) {
        fanOn();      
        heaterOff();  // 关闭加热
        temp_abnormal = 1;
    } else if (g_temperature < (float)g_temp_low) {
        heaterOn();   // 温度过低，启动加热片
        fanOff();     // 关闭风扇
        temp_abnormal = 1;
    } else {
        fanOff();     
        heaterOff();  
    }
    
    // 湿度控制（float与uint8_t比较）
    if (g_humidity > (float)g_humi_high) {
        dehumidifierOn();  
        humidifierOff();   
        humi_abnormal = 1;
    } else if (g_humidity < (float)g_humi_low) {
        humidifierOn();    
        dehumidifierOff(); 
        humi_abnormal = 1;
    } else {
        humidifierOff();   
        dehumidifierOff(); 
    }
    
    
    if (temp_abnormal || humi_abnormal) {
        g_alarm_active = 1;  
    } else {
        g_alarm_active = 0;  // 解除报警
        // 关闭报警输出
        buzzerOff();
        led1Off();
        led2Off();
    }
}

/**
 * @brief  主应用循环，基于定时变量调度周期任务，并处理按键输入。
 * @param  None
 * @retval None
 */
static void mainLoop(void)
{
    while (1)
    {
        Button_Update(g_system_ticks_ms_for_display); 
        ButtonEvent event1 = Button_GetEvent(&button1);
        ButtonEvent event2 = Button_GetEvent(&button2);
        ButtonEvent event3 = Button_GetEvent(&button3);
        ButtonEvent event4 = Button_GetEvent(&button4);

        // 处理K1短按：切换页面
        if (event1 == BUTTON_EVENT_CLICK) { 
            OLED_Clear();
            g_current_page = (PageType)((g_current_page + 1) % PAGE_COUNT);
            if (g_current_page == PAGE_MAIN) {
                updateMainPage();
            } else {
                updateThresholdPage();
            }
        }
        
        
        if (event2 == BUTTON_EVENT_CLICK) { 
            if (g_current_page != PAGE_MAIN) {
                OLED_Clear();
                switch (g_current_page) {
                    case PAGE_TEMP_HIGH:
                        if (g_temp_high < 99) g_temp_high++;
                        break;
                    case PAGE_TEMP_LOW:
                        if (g_temp_low < 99) g_temp_low++;
                        break;
                    case PAGE_HUMI_HIGH:
                        if (g_humi_high < 99) g_humi_high++;
                        break;
                    case PAGE_HUMI_LOW:
                        if (g_humi_low < 99) g_humi_low++;
                        break;
                    default:
                        break;
                }
                updateThresholdPage();
            }
        }
        
        
        if (event3 == BUTTON_EVENT_CLICK) { 
            if (g_current_page != PAGE_MAIN) {
                OLED_Clear();
                switch (g_current_page) {
                    case PAGE_TEMP_HIGH:
                        if (g_temp_high > 0) g_temp_high--;
                        break;
                    case PAGE_TEMP_LOW:
                        if (g_temp_low > 0) g_temp_low--;
                        break;
                    case PAGE_HUMI_HIGH:
                        if (g_humi_high > 0) g_humi_high--;
                        break;
                    case PAGE_HUMI_LOW:
                        if (g_humi_low > 0) g_humi_low--;
                        break;
                    default:
                        break;
                }
                updateThresholdPage();
            }
        }
        
        
        if (event4 == BUTTON_EVENT_CLICK) {
            OLED_Clear();
            g_alarm_enabled = !g_alarm_enabled;  
            
            if (!g_alarm_enabled) {
                buzzerOff();
                led1Off();
                led2Off();
            }
            if (g_current_page == PAGE_MAIN) {
                updateMainPage();
            } else {
                updateThresholdPage();
            }
        }

        
        if (g_current_page == PAGE_MAIN && g_dht22_task_counter >= 2000)
        {
            g_dht22_task_counter = 0;
            if (dht22Read(&g_dht22_data) == DHT22_OK) {
                g_temperature = g_dht22_data.temperature; 
                g_humidity = g_dht22_data.humidity;       
            }
            controlTemperatureHumidity(); 
        }

        
        if (g_current_page == PAGE_MAIN && g_display_task_counter >= 500)
        {
            g_display_task_counter = 0;
            updateMainPage();
        }
        
        // --- 500ms周期任务 (报警：间断鸣叫蜂鸣器和LED闪烁，仅在报警开关开启时) ---
        if (g_alarm_task_counter >= 500)
        {
            g_alarm_task_counter = 0;
            if (g_alarm_active && g_alarm_enabled) {
                
                led1Toggle();
                led2Toggle();
                
                if (GPIO_ReadOutputDataBit(LED1_PORT, LED1_PIN) == 0) {
                    buzzerOn();   
                } else {
                    buzzerOff();  
                }
            }
        }
        
    }
}




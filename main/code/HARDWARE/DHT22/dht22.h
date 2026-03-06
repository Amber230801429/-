
#ifndef __DHT22_H
#define __DHT22_H

#include "stm32f10x.h"


#define DHT22_PIN                GPIO_Pin_1
#define DHT22_PORT               GPIOB
#define DHT22_CLK                RCC_APB2Periph_GPIOB


typedef enum {
    DHT22_OK = 0,           
    DHT22_ERROR_TIMEOUT,    
    DHT22_ERROR_CHECKSUM    
} DHT22_Status;


typedef struct {
    float temperature;      
    float humidity;         
    DHT22_Status status;    
} DHT22_Data;




void dht22Init(void);


DHT22_Status dht22Read(DHT22_Data *data);


DHT22_Status dht22GetTemperature(float *temperature);


DHT22_Status dht22GetHumidity(float *humidity);

#endif


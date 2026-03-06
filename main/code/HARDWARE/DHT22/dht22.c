
#include "dht22.h"
#include "delay.h"


static void dht22SetOutput(void);
static void dht22SetInput(void);
static void dht22WritePin(uint8_t state);
static uint8_t dht22ReadPin(void);
static uint8_t dht22Start(void);
static uint8_t dht22ReadByte(void);


void dht22Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    
    RCC_APB2PeriphClockCmd(DHT22_CLK, ENABLE);
    
    
    GPIO_InitStructure.GPIO_Pin = DHT22_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD; 
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DHT22_PORT, &GPIO_InitStructure);
    
    
    GPIO_SetBits(DHT22_PORT, DHT22_PIN);
}


DHT22_Status dht22Read(DHT22_Data *data)
{
    uint8_t buffer[5] = {0}; 
    uint8_t i;
    uint8_t checksum;
    
    
    data->temperature = 0.0f;
    data->humidity = 0.0f;
    data->status = DHT22_ERROR_TIMEOUT;
    
    
    if (dht22Start() != 0) {
        data->status = DHT22_ERROR_TIMEOUT;
        return DHT22_ERROR_TIMEOUT;
    }
    
    
    for (i = 0; i < 5; i++) {
        buffer[i] = dht22ReadByte();
    }
    
    
    dht22SetInput();
    
    
    checksum = buffer[0] + buffer[1] + buffer[2] + buffer[3];
    if (checksum != buffer[4]) {
        data->status = DHT22_ERROR_CHECKSUM;
        return DHT22_ERROR_CHECKSUM;
    }
    
    
    data->humidity = ((buffer[0] << 8) | buffer[1]) / 10.0f;
    
    
    
    if (buffer[2] & 0x80) {
        data->temperature = -(((buffer[2] & 0x7F) << 8) | buffer[3]) / 10.0f;
    } else {
        data->temperature = ((buffer[2] << 8) | buffer[3]) / 10.0f;
    }
    
    data->status = DHT22_OK;
    return DHT22_OK;
}


DHT22_Status dht22GetTemperature(float *temperature)
{
    DHT22_Data data;
    DHT22_Status status = dht22Read(&data);
    *temperature = data.temperature;
    return status;
}


DHT22_Status dht22GetHumidity(float *humidity)
{
    DHT22_Data data;
    DHT22_Status status = dht22Read(&data);
    *humidity = data.humidity;
    return status;
}




static void dht22SetOutput(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    GPIO_InitStructure.GPIO_Pin = DHT22_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD; 
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DHT22_PORT, &GPIO_InitStructure);
}


static void dht22SetInput(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    GPIO_InitStructure.GPIO_Pin = DHT22_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; 
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(DHT22_PORT, &GPIO_InitStructure);
}


static void dht22WritePin(uint8_t state)
{
    if (state) {
        GPIO_SetBits(DHT22_PORT, DHT22_PIN);
    } else {
        GPIO_ResetBits(DHT22_PORT, DHT22_PIN);
    }
}


static uint8_t dht22ReadPin(void)
{
    return GPIO_ReadInputDataBit(DHT22_PORT, DHT22_PIN);
}


static uint8_t dht22Start(void)
{
    uint16_t timeout = 0;
    
    
    dht22SetOutput();
    
    
    dht22WritePin(0);
    delay_ms(2); 
    
    
    dht22WritePin(1);
    delay_us(30);
    
    
    dht22SetInput();
    
    
    timeout = 0;
    while (dht22ReadPin() && timeout < 100) {
        delay_us(1);
        timeout++;
    }
    if (timeout >= 100) return 1; 
    
    
    timeout = 0;
    while (!dht22ReadPin() && timeout < 100) {
        delay_us(1);
        timeout++;
    }
    if (timeout >= 100) return 1; 
    
    
    timeout = 0;
    while (dht22ReadPin() && timeout < 100) {
        delay_us(1);
        timeout++;
    }
    if (timeout >= 100) return 1; 
    
    return 0; 
}


static uint8_t dht22ReadByte(void)
{
    uint8_t i, byte = 0;
    uint8_t high_time;
    
    for (i = 0; i < 8; i++) {
        
        while (!dht22ReadPin());
        
        
        delay_us(30);
        
        
        
        
        byte <<= 1;
        if (dht22ReadPin()) {
            byte |= 0x01;
        }
        
        
        high_time = 0;
        while (dht22ReadPin() && high_time < 100) {
            delay_us(1);
            high_time++;
        }
    }
    
    return byte;
}


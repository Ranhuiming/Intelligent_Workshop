#include "vibration.h"

void Vibration_Sensor_Init(Vibration_Typedef *sensor)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    if (sensor->GPIOx == GPIOA)
        __HAL_RCC_GPIOA_CLK_ENABLE();
    else if (sensor->GPIOx == GPIOB)
        __HAL_RCC_GPIOB_CLK_ENABLE();
    else if (sensor->GPIOx == GPIOC)
        __HAL_RCC_GPIOC_CLK_ENABLE();
    else if (sensor->GPIOx == GPIOD)
        __HAL_RCC_GPIOD_CLK_ENABLE();

    GPIO_InitStruct.Pin = sensor->GPIO_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT; // 纯输入模式
    GPIO_InitStruct.Pull = GPIO_PULLDOWN;   // 外部传感器通常自己会上拉/下拉
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW; // 输入模式此参数通常无效
    HAL_GPIO_Init(sensor->GPIOx, &GPIO_InitStruct);
}


void Vibration_Sensor_Process(Vibration_Typedef *sensor)
{
    static uint8_t stable_state = 0;
    static uint32_t last_tick = 0;

    uint8_t curr = HAL_GPIO_ReadPin(sensor->GPIOx, sensor->GPIO_Pin);

    if (curr != stable_state)
    {
        if (HAL_GetTick() - last_tick > 30)
        {
            stable_state = curr;
            last_tick = HAL_GetTick();

            if (stable_state)
            {
                // ESP_SendToPhone("vibration error!\r\n");
               
                sensor->anomalous=1;
            }
        }
    }
    else
    {
        last_tick = HAL_GetTick();
    }
}


Vibration_Typedef Create_Vibration_Sensor(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    Vibration_Typedef sensor;
    sensor.GPIOx = GPIOx;
    sensor.GPIO_Pin = GPIO_Pin;
    sensor.anomalous=0;
    sensor.Init = Vibration_Sensor_Init;
    sensor.Alarm = Vibration_Sensor_Process;
    return sensor;
}

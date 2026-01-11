#include "PIR_detection.h"

void PIR_Sensor_Init(PIR_Typedef *sensor)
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
    // GPIO_InitStruct.Pull = GPIO_PULLUP;       // 如果传感器是开漏输出才需要
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW; // 输入模式此参数通常无效
    HAL_GPIO_Init(sensor->GPIOx, &GPIO_InitStruct);
}


void PIR_Sensor_Process(PIR_Typedef *sensor)
{
    static uint8_t last_state = GPIO_PIN_RESET;
    uint8_t curr_state;
    // 达到阈值,传感器输出高电平
    curr_state = HAL_GPIO_ReadPin(sensor->GPIOx, sensor->GPIO_Pin);

    // 上升沿触发（RESET -> SET）
    if (last_state == GPIO_PIN_RESET && curr_state == GPIO_PIN_SET)
    {
        sensor->anomalous = 1;
    }

    last_state = curr_state;
}

PIR_Typedef Create_PIR_Sensor(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    PIR_Typedef sensor;
    sensor.GPIOx = GPIOx;
    sensor.GPIO_Pin = GPIO_Pin;
    sensor.anomalous = 0;
    sensor.Init = PIR_Sensor_Init;
    sensor.Alarm = PIR_Sensor_Process;
    return sensor;
}

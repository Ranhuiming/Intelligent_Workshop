#include "sound_detection.h"

void Sound_Detection_Init(Sound_Sensor_Typedef *sensor)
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
    GPIO_InitStruct.Pull = GPIO_NOPULL;     // 外部传感器通常自己会上拉/下拉
    // GPIO_InitStruct.Pull = GPIO_PULLUP;       // 如果传感器是开漏输出才需要
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW; // 输入模式此参数通常无效
    HAL_GPIO_Init(sensor->GPIOx, &GPIO_InitStruct);
}

// void Sound_Detection_Process(Sound_Sensor_Typedef *sensor)
// {
//     // 读取引脚的实际电平，而不是引脚编号
//     GPIO_PinState pin_state = HAL_GPIO_ReadPin(sensor->GPIOx, sensor->GPIO_Pin);

//     if (pin_state == GPIO_PIN_RESET) // 判断电平
//     {
//         HAL_Delay(20);
//         if (pin_state == GPIO_PIN_RESET)
//            // HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_SET);
//             ESP_SendToPhone("sound error!\r\n");
//     }
//     else
//     {
//        // HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET);
//     }
// }


void Sound_Detection_Process(Sound_Sensor_Typedef *sensor)
{
    static uint8_t last_state = GPIO_PIN_SET;
    uint8_t curr_state;

    curr_state = HAL_GPIO_ReadPin(sensor->GPIOx, sensor->GPIO_Pin);

    // 下降沿触发（SET -> RESET）
    if (last_state == GPIO_PIN_SET && curr_state == GPIO_PIN_RESET)
    {
        
        sensor->anomalous=1;
    }

    last_state = curr_state;
}


// 创建并配置传感器对象
Sound_Sensor_Typedef Create_Sound_Sensor(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    Sound_Sensor_Typedef sensor;

    sensor.GPIOx = GPIOx;
    sensor.GPIO_Pin = GPIO_Pin;
    sensor.anomalous=0;
    sensor.Init = Sound_Detection_Init; // 关键：指向你的函数
    sensor.Alarm = Sound_Detection_Process;
    return sensor; // 返回结构体副本(值传递)
}

/*
Sound_Sensor_Typedef* Create_Sound_Sensor(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    Sound_Sensor_Typedef sensor;  // 局部变量，在栈上分配

    sensor.GPIOx = GPIOx;
    sensor.GPIO_Pin = GPIO_Pin;
    sensor.Init = Sound_Detection_Init;

    return &sensor;  // 错 危险：返回局部变量的地址
}
问题所在：
1.内存生命周期问题：
2.sensor 是在栈上分配的局部变量
3.函数返回时，sensor 的内存空间会被释放
这里返回的指针指向已被释放的内存
*/

#ifndef SOUND_H_
#define SOUND_H_
#include "main.h"

typedef struct Sound_Sensor_Typedef Sound_Sensor_Typedef;

// 结构体定义
struct Sound_Sensor_Typedef
{
    GPIO_TypeDef *GPIOx;
    uint16_t GPIO_Pin;
    uint8_t anomalous;
    void (*Init)(Sound_Sensor_Typedef *self);
    void (*Alarm)(Sound_Sensor_Typedef *self);
};

void Sound_Detection_Init(Sound_Sensor_Typedef *sensor);
void Sound_Detection_Process(Sound_Sensor_Typedef *sensor);
Sound_Sensor_Typedef Create_Sound_Sensor(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);

#endif

/*
typedef struct Sound_Sensor_Typedef
{
    GPIO_TypeDef *GPIOx;
    uint16_t GPIO_Pin;
    void (*Init)(struct Sound_Sensor_Typedef *self);  // 必须用 struct Sound_Sensor_Typedef
    void (*Alarm)(struct Sound_Sensor_Typedef *self);
} Sound_Sensor_Typedef;

//  错误：Sound_Sensor_Typedef 还未定义完成
void (*Init)(Sound_Sensor_Typedef *self);

//  正确：使用 struct Sound_Sensor_Typedef
void (*Init)(struct Sound_Sensor_Typedef *self);

*/

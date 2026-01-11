#ifndef FLAME_H_
#define FLAME_H_
#include "main.h"


typedef struct Flame_Typedef Flame_Typedef;
struct Flame_Typedef
{
    GPIO_TypeDef *GPIOx;
    uint16_t GPIO_Pin;
    uint8_t anomalous;

    void (*Init)(struct Flame_Typedef *self);
    void (*Alarm)(struct Flame_Typedef *self);
};

void Flame_Sensor_Init(Flame_Typedef *sensor);
void Flame_Sensor_Process(Flame_Typedef *sensor);
Flame_Typedef Create_Flame_Sensor(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);

#endif

#ifndef VIBRATION_H_
#define VIBRATION_H_
#include "main.h"

typedef struct Vibration_Typedef Vibration_Typedef;
struct Vibration_Typedef
{
    GPIO_TypeDef *GPIOx;
    uint16_t GPIO_Pin;
    uint8_t anomalous;
    void (*Init)(struct Vibration_Typedef *self);
    void (*Alarm)(struct Vibration_Typedef *self);
};

void Vibration_Sensor_Init(Vibration_Typedef *sensor);
void Vibration_Sensor_Process(Vibration_Typedef *sensor);
Vibration_Typedef Create_Vibration_Sensor(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);

#endif

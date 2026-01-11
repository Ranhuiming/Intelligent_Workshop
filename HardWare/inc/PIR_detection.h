#ifndef PIR_H_
#define PIR_H_
#include "main.h"

typedef struct PIR_Typedef PIR_Typedef;
struct PIR_Typedef
{
    GPIO_TypeDef *GPIOx;
    uint16_t GPIO_Pin;
    uint8_t anomalous;
    void (*Init)(struct PIR_Typedef *self);
    void (*Alarm)(struct PIR_Typedef *self);
};

void PIR_Sensor_Init(PIR_Typedef *sensor);
void PIR_Sensor_Process(PIR_Typedef *sensor);
PIR_Typedef Create_PIR_Sensor(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);

#endif

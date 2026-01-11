#ifndef _CONTROL_H_
#define _CONTROL_H_
#include "main.h"

void key_scan(void);
void Alarm_Process(struct Flame_Typedef *flame, struct PIR_Typedef *pir, struct Sound_Sensor_Typedef *sound, struct Vibration_Typedef *vibration);
#endif

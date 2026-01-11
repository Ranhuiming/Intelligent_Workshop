#ifndef __DHT11_H
#define __DHT11_H

#include "main.h"

typedef struct DHT11_Typedef DHT11_Typedef;
struct DHT11_Typedef
{
    uint8_t temperature;
    uint8_t humidity;

    GPIO_TypeDef *GPIOx;
    uint16_t GPIO_Pin;

    uint8_t (*Init)(struct DHT11_Typedef *sensor);
    uint8_t (*Read_Data)(struct DHT11_Typedef *self);
};

DHT11_Typedef Create_DHT11_Sensor(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);

// HAL库使用函数操作，不使用宏直接操作寄存器
extern void DHT11_DQ_OUT_SET(struct DHT11_Typedef *sensor);    // 输出高电平
extern void DHT11_DQ_OUT_RESET(struct DHT11_Typedef *sensor);  // 输出低电平
extern uint8_t DHT11_DQ_IN_READ(struct DHT11_Typedef *sensor); // 读取输入电平

// 模式切换函数
extern void DHT11_IO_OUT(struct DHT11_Typedef *sensor); // 设置为输出模式
extern void DHT11_IO_IN(struct DHT11_Typedef *sensor);  // 设置为输入模式

// 函数声明
uint8_t DHT11_Init(struct DHT11_Typedef *sensor);      // 初始化DHT11
uint8_t DHT11_Read_Data(struct DHT11_Typedef *sensor); // 读取温湿度
uint8_t DHT11_Read_Byte(struct DHT11_Typedef *sensor); // 读出一个字节
uint8_t DHT11_Read_Bit(struct DHT11_Typedef *sensor);  // 读出一个位
uint8_t DHT11_Check(struct DHT11_Typedef *sensor);     // 检测是否存在DHT11
void DHT11_Rst(struct DHT11_Typedef *sensor);          // 复位DHT11

#endif

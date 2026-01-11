#include "Control.h"

bool key_pressed = false; // 按键用来恢复正常运行态
extern bool relay_state;
extern bool Alarm_Lamp_state;

void key_scan()
{
    static uint8_t last_state = GPIO_PIN_SET;
    uint8_t curr_state;

    curr_state = HAL_GPIO_ReadPin(key_GPIO_Port, key_Pin);
    // 下降沿触发（SET -> RESET）
    if (last_state == GPIO_PIN_SET && curr_state == GPIO_PIN_RESET)
    {
        key_pressed = true;
    }

    last_state = curr_state;
}

void Alarm_Process(struct Flame_Typedef *flame, struct PIR_Typedef *pir, struct Sound_Sensor_Typedef *sound, struct Vibration_Typedef *vibration)
{
    static bool flag = false; // ensure only run one time!
    if (flame->anomalous || pir->anomalous || sound->anomalous || vibration->anomalous)
    {
        relay_state = true;
        Alarm_Lamp_state = true;
        flag = true;
    }

    if (relay_state & flag)
    {
        if (flame->anomalous)
        {
            ESP_SendToPhone("出现明火，请及时处理!\r\n");
            flame->anomalous = 0;
        }
        if (pir->anomalous)
        {
            ESP_SendToPhone("人员靠近危险区域\r\n");
            pir->anomalous = 0;
        }
        if (sound->anomalous)
        {
            ESP_SendToPhone("声音异常!\r\n");
            sound->anomalous = 0;
        }
        if (vibration->anomalous)
        {
            ESP_SendToPhone("异常震动!\r\n");
            vibration->anomalous = 0;
        }
        // 断电
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);
        HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_SET);
        flag = false;
    }
    if (key_pressed)
    {
        relay_state = false;
        Alarm_Lamp_state = false;
        flag = false;
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET);           // 继电器恢复，电源电路继续接通
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET);            // 警示灯熄灭
        HAL_GPIO_WritePin(Buzzer_GPIO_Port, Buzzer_Pin, GPIO_PIN_RESET); // 蜂鸣器停止鸣响
        key_pressed = false;
    }
}

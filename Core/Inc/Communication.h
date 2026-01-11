#ifndef _COMMUNICATION_H_
#define _COMMUNICATION_H_
#include "main.h"

#define WIFI_ESP_01S 0
#if WIFI_ESP_01S
#define ESP_MAX_DATA_LEN 128

// ESP指令执行状态枚举
typedef enum
{
    ESP_OK = 0,     // 执行成功
    ESP_ERROR,      // 执行错误（收到ERROR响应）
    ESP_TIMEOUT,    // 等待响应超时
    ESP_NO_RESPONSE // 无任何响应
} ESP_Status_t;

typedef struct
{
    uint8_t data[ESP_MAX_DATA_LEN];
    uint16_t length;
    uint8_t connection_id;
} ESP_RxPacket_t;

ESP_Status_t ESP_SendATCommand(const char *cmd, const char *expected_response, uint32_t timeout_ms);
// 初始化解析器
void ESP_ParserInit(void);

// 喂入一个字节的原始数据，返回true表示解析出一个完整数据包
bool ESP_ParserFeedByte(uint8_t byte, ESP_RxPacket_t *out_packet);
void SendHEXResponse(uint8_t cmd, uint8_t status);
// 示例协议处理函数
void ProcessHEXProtocol(const ESP_RxPacket_t *packet);
void ESP_SendString(const char *str);
void ESP_Printf(const char *format, ...);

void ESP_Init(void);
void ESP_StartServer(void);
ESP_Status_t ESP_ConnectToWiFi(const char *ssid, const char *password);
ESP_Status_t ESP_DisconnectWiFi(void);

#endif

typedef struct Command Command;
struct Command
{
    uint8_t min_length;   // 接收命令最小长度
    uint8_t buffer_size;  // 缓冲区数组长度
    uint8_t *buffer;      // 缓冲区数组
    uint8_t data[128];    // 指令存放数组
    size_t commandLength; // 指令长度
    uint8_t readIndex;    // 循环缓冲区读索引
    uint8_t writeIndex;   // 循环缓冲区写索引

    void (*Init)(struct Command *self);
};

void Get_Command_Buffer(struct Command *command);
struct Command Create_Command_Objection(uint8_t min_length, uint8_t buffer_size);

void Command_AddReadIndex(struct Command *command, uint8_t length);
uint8_t Command_Read(struct Command *command, uint8_t i);
uint8_t Command_GetLength(struct Command *command);
uint8_t Command_GetRemain(struct Command *command);
void Command_Write(struct Command *command, uint8_t *data, uint8_t length);
void Command_GetCommand(struct Command *command);

/// @brief  write by chatgpt
/// @param
void ESP_Init(void);
bool ESP_SendAT(const char *cmd, const char *ack, uint32_t timeout);
bool ESP_ConnectWiFi(const char *ssid, const char *pwd);
void ESP_StartTCPServer(void);
void ESP_UART_StartReceive(void);
bool ESP_SendToPhone(const char *msg);

#endif

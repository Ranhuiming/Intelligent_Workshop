#include "Communication.h"

static int8_t esp_link_id = -1; // 当前有效连接，-1 表示无连接
static uint8_t esp_rx_byte;     // 串口接收缓冲

void Get_Command_Buffer(struct Command *command)
{
    command->buffer = (uint8_t *)malloc(command->buffer_size * sizeof(uint8_t));
    if (!command->buffer)
    {
        // Uart_Print("缓冲区内存数组申请失败！\r\n");
        return;
    }
    // else
    // {
    //     Uart_Print("缓冲区内存数组申请成功！\r\n");
    // }
}

/**
 * @brief 命令结构体对象初始化
 *
 * @param min_length 接收数据最小长度
 * @param buffer_size 数据存放缓冲区的大小
 * @return struct Command
 */
struct Command Create_Command_Objection(uint8_t min_length, uint8_t buffer_size)
{
    struct Command command;
    command.min_length = min_length;
    command.buffer_size = buffer_size;
    command.buffer = NULL;
    memset(command.data, 0, sizeof(command.data));
    command.commandLength = 0;
    command.readIndex = 0;
    command.writeIndex = 0;
    command.Init = Get_Command_Buffer;
    return command;
}

/**
 * @brief 增加读索引
 * @param command 传入的结构体对象，要求为指针变量
 * @param length 要增加的长度
 */
void Command_AddReadIndex(struct Command *command, uint8_t length)
{
    command->readIndex += length;
    command->readIndex %= command->buffer_size;
}

/**
 * @brief 读取第i位数据 超过缓存区长度自动循环
 * @param command 传入的结构体对象，要求为指针变量
 * @param i 要读取的数据索引
 */

uint8_t Command_Read(struct Command *command, uint8_t i)
{
    uint8_t index = i % (command->buffer_size);
    return command->buffer[index];
}

/**
 * @brief 计算未处理的数据长度
 * @param command 传入的结构体对象，要求为指针变量
 * @return 未处理的数据长度
 */
uint8_t Command_GetLength(struct Command *command)
{
    return (command->writeIndex + command->buffer_size - command->readIndex) % command->buffer_size;
}

/**
 * @brief 计算缓冲区剩余空间
 * @param command 传入的结构体对象，要求为指针变量
 * @return 剩余空间
 * @retval 0 缓冲区已满
 * @retval 1~BUFFER_SIZE-1 剩余空间
 * @retval BUFFER_SIZE 缓冲区为空
 */
uint8_t Command_GetRemain(struct Command *command)
{
    return command->buffer_size - Command_GetLength(command);
}

/**
 * @brief 向缓冲区写入数据
 * @param command 传入的结构体对象，要求为指针变量
 * @param data 要写入的数据指针
 * @param length 要写入的数据长度
 */
void Command_Write(struct Command *command, uint8_t *data, uint8_t length)
{
    // 如果缓冲区不足 则不写入数据 返回
    if (Command_GetRemain(command) < length)
        return;
    // 使用memcpy函数将数据写入缓冲区
    if (command->writeIndex + length < command->buffer_size)
    {
        memcpy(command->buffer + command->writeIndex, data, length);
        command->writeIndex += length;
    }
    else
    {
        uint8_t firstLength = command->buffer_size - command->writeIndex;
        memcpy(command->buffer + command->writeIndex, data, firstLength);
        memcpy(command->buffer, data + firstLength, length - firstLength);
        command->writeIndex = length - firstLength;
    }
    command->commandLength = length;
}

/**
 * @brief 尝试获取一条指令
 * @param command 指令存放指针
 * @return 获取的指令长度
 * @retval 0 没有获取到指令
 */
void Command_GetCommand(struct Command *command)
{
    // 寻找完整指令
    while (1)
    {
        // 如果缓冲区长度小于COMMAND_MIN_LENGTH 则不可能有完整的指令
        if (Command_GetLength(command) < command->min_length)
            return;
        // 如果不是包头 则跳过 重新开始寻找
        if (Command_Read(command, command->readIndex) != 0xAA)
        {
            Command_AddReadIndex(command, 1);
            continue;
        }
        // 如果缓冲区长度小于指令长度 则不可能有完整的指令
        uint8_t length = Command_Read(command, command->readIndex + 1);
        if (Command_GetLength(command) < length)
            return;
        // 如果校验和不正确 则跳过 重新开始寻找
        uint8_t sum = 0;
        for (uint8_t i = 0; i < length - 1; i++)
        {
            sum += Command_Read(command, command->readIndex + i);
        }
        if (sum != Command_Read(command, command->readIndex + length - 1))
        {
            Command_AddReadIndex(command, 1);
            continue;
        }
        // 如果找到完整指令 则将指令写入data,返回指令长度
        for (uint8_t i = 0; i < length; i++)
        {
            command->data[i] = Command_Read(command, command->readIndex + i);
        }
        Command_AddReadIndex(command, length);
        command->commandLength = length;
    }
}

// //////////////////WIFI Communication///////////////////////

/**
 * @brief ESP01S初始化
 *
 */
void ESP_Init(void)
{
    HAL_Delay(3000);

    if (!ESP_SendAT("AT", "OK", 2000))
    {
        Uart_Print("ESP no response\r\n");
        return;
    }

    ESP_SendAT("ATE0", "OK", 1000);
    ESP_SendAT("AT+CWMODE=1", "OK", 1000);
}

/**
 * @brief ESP发送AT指令
 *
 * @param cmd
 * @param ack  应该收到的应答信号
 * @param timeout
 * @return true
 * @return false
 */
bool ESP_SendAT(const char *cmd, const char *ack, uint32_t timeout)
{
    char buf[256] = {0};
    uint16_t idx = 0;
    uint32_t tick = HAL_GetTick();

    HAL_UART_Transmit(&huart1, (uint8_t *)cmd, strlen(cmd), 100);
    HAL_UART_Transmit(&huart1, (uint8_t *)"\r\n", 2, 100);

    while (HAL_GetTick() - tick < timeout)
    {
        uint8_t ch;
        if (HAL_UART_Receive(&huart1, &ch, 1, 10) == HAL_OK)
        {
            if (idx < sizeof(buf) - 1)
                buf[idx++] = ch;

            buf[idx] = 0;

            if (ack && strstr(buf, ack))
                return true;

            if (strstr(buf, "ERROR") || strstr(buf, "FAIL"))
                return false;
        }
    }
    return false;
}

/**
 * @brief ESP连接WiFi
 *
 * @param ssid wifi名称
 * @param pwd  wifi密码
 * @return true
 * @return false
 */
bool ESP_ConnectWiFi(const char *ssid, const char *pwd)
{
    char cmd[128];
    snprintf(cmd, sizeof(cmd),
             "AT+CWJAP=\"%s\",\"%s\"", ssid, pwd);

    if (!ESP_SendAT(cmd, "GOT IP", 15000))
        return false;

    ESP_SendAT("AT+CIFSR", "CIFSR", 2000);
    return true;
}

/**
 * @brief ESP开启TCP服务
 *
 */
void ESP_StartTCPServer(void)
{
    ESP_SendAT("AT+CIPMUX=1", "OK", 1000);
    ESP_SendAT("AT+CIPSERVER=1,8080", "OK", 1000);

    Uart_Print("ESP TCP Server started @8080\r\n");
}

void ESP_UART_StartReceive(void)
{
    HAL_UART_Receive_IT(&huart1, &esp_rx_byte, 1);
}

/**
 * @brief ESP向手机发送信息
 *
 * @param msg
 * @return true
 * @return false
 */
bool ESP_SendToPhone(const char *msg)
{
    if (esp_link_id < 0)
        return false;

    char cmd[32];
    uint16_t len = strlen(msg);

    /* 1. 发送 AT+CIPSEND */
    snprintf(cmd, sizeof(cmd),
             "AT+CIPSEND=%d,%d", esp_link_id, len);

    HAL_UART_Transmit(&huart1,
                      (uint8_t *)cmd,
                      strlen(cmd),
                      1000);
    HAL_UART_Transmit(&huart1,
                      (uint8_t *)"\r\n",
                      2,
                      1000);

    /* 2. 等待 '>' —— 注意：这里只接收，不再发送任何东西 */
    uint8_t ch;
    uint32_t tick = HAL_GetTick();
    while (HAL_GetTick() - tick < 1000)
    {
        if (HAL_UART_Receive(&huart1, &ch, 1, 10) == HAL_OK)
        {
            if (ch == '>')
                break;
        }
    }

    /* 3. 发送真正的 TCP payload（只此一次） */
    HAL_UART_Transmit(&huart1,
                      (uint8_t *)msg,
                      len,
                      1000);

    /* 4. 等待 SEND OK（仍然只接收） */
    char buf[32] = {0};
    uint8_t idx = 0;
    tick = HAL_GetTick();

    while (HAL_GetTick() - tick < 2000)
    {
        if (HAL_UART_Receive(&huart1, &ch, 1, 10) == HAL_OK)
        {
            if (idx < sizeof(buf) - 1)
                buf[idx++] = ch;

            if (strstr(buf, "SEND OK"))
                return true;

            if (strstr(buf, "ERROR") || strstr(buf, "FAIL"))
                return false;
        }
    }

    return false;
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    static char line[128];
    static uint8_t idx = 0;

    if (huart == &huart1)
    {
        if (idx < sizeof(line) - 1)
            line[idx++] = esp_rx_byte;

        if (esp_rx_byte == '\n')
        {
            line[idx] = 0;

            // 解析连接
            if (strstr(line, "CONNECT"))
            {
                esp_link_id = line[0] - '0';
                Uart_Print("Client connected: id=%d\r\n", esp_link_id);
            }

            // 解析断开
            if (strstr(line, "CLOSED"))
            {
                Uart_Print("Client disconnected\r\n");
                esp_link_id = -1;
            }

            idx = 0;
        }

        HAL_UART_Receive_IT(&huart1, &esp_rx_byte, 1);
    }
}

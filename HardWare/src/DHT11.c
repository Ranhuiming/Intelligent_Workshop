#include "DHT11.h"

// 输出模式下的设置/读取
void DHT11_DQ_OUT_SET(struct DHT11_Typedef *sensor)
{
	HAL_GPIO_WritePin(sensor->GPIOx, sensor->GPIO_Pin, GPIO_PIN_SET);
}

void DHT11_DQ_OUT_RESET(struct DHT11_Typedef *sensor)
{
	HAL_GPIO_WritePin(sensor->GPIOx, sensor->GPIO_Pin, GPIO_PIN_RESET);
}

// 输入模式下的读取
uint8_t DHT11_DQ_IN_READ(struct DHT11_Typedef *sensor)
{
	return HAL_GPIO_ReadPin(sensor->GPIOx, sensor->GPIO_Pin);
}

void DHT11_IO_OUT(struct DHT11_Typedef *sensor)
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

	// 禁用JTAG以释放PA15（如果需要）
	__HAL_AFIO_REMAP_SWJ_NOJTAG();

	GPIO_InitStruct.Pin = sensor->GPIO_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;	  // 推挽输出
	GPIO_InitStruct.Pull = GPIO_NOPULL;			  // 不需要上拉/下拉
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH; // 高速
	HAL_GPIO_Init(sensor->GPIOx, &GPIO_InitStruct);
}

void DHT11_IO_IN(struct DHT11_Typedef *sensor)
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

	// 禁用JTAG以释放PA15（如果需要）
	__HAL_AFIO_REMAP_SWJ_NOJTAG();

	GPIO_InitStruct.Pin = sensor->GPIO_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT; // 输入模式
	GPIO_InitStruct.Pull = GPIO_PULLUP;		// 上拉（DHT11推荐）
	HAL_GPIO_Init(sensor->GPIOx, &GPIO_InitStruct);
}

// 复位DHT11
void DHT11_Rst(struct DHT11_Typedef *sensor)
{
	DHT11_IO_OUT(sensor);		// SET OUTPUT
	DHT11_DQ_OUT_RESET(sensor); // 拉低DQ
	HAL_Delay(20);				// 拉低至少18ms
	DHT11_DQ_OUT_SET(sensor);	// DQ=1
	delay_us(30);				// 主机拉高20~40us
}

// 等待DHT11的回应
// 返回1:未检测到DHT11的存在
// 返回0:存在
uint8_t DHT11_Check(struct DHT11_Typedef *sensor)
{
	uint8_t retry = 0;
	DHT11_IO_IN(sensor);							// SET INPUT
	while (DHT11_DQ_IN_READ(sensor) && retry < 100) // DHT11会拉低40~80us
	{
		retry++;
		delay_us(1);
	};
	if (retry >= 100)
		return 1;
	else
		retry = 0;
	while (!DHT11_DQ_IN_READ(sensor) && retry < 100) // DHT11拉低后会再次拉高40~80us
	{
		retry++;
		delay_us(1);
	};
	if (retry >= 100)
		return 1;
	return 0;
}

// 从DHT11读取一个位
// 返回值：1/0
uint8_t DHT11_Read_Bit(struct DHT11_Typedef *sensor)
{
	uint8_t retry = 0;
	while (DHT11_DQ_IN_READ(sensor) && retry < 100) // 等待变为低电平
	{
		retry++;
		delay_us(1);
	}
	retry = 0;
	while (!DHT11_DQ_IN_READ(sensor) && retry < 100) // 等待变高电平
	{
		retry++;
		delay_us(1);
	}
	delay_us(40); // 等待40us
	if (DHT11_DQ_IN_READ(sensor))
		return 1;
	else
		return 0;
}

// 从DHT11读取一个字节
// 返回值：读到的数据
uint8_t DHT11_Read_Byte(struct DHT11_Typedef *sensor)
{
	uint8_t i, dat;
	dat = 0;
	for (i = 0; i < 8; i++)
	{
		dat <<= 1;
		dat |= DHT11_Read_Bit(sensor);
	}
	return dat;
}

// 从DHT11读取一次数据
// temp:温度值(范围:0~50°)
// humi:湿度值(范围:20%~90%)
// 返回值：0,正常;1,读取失败
uint8_t DHT11_Read_Data(struct DHT11_Typedef *sensor)
{
	uint8_t buf[5];
	uint8_t i;
	DHT11_Rst(sensor);
	if (DHT11_Check(sensor) == 0)
	{
		for (i = 0; i < 5; i++) // 读取40位数据
		{
			buf[i] = DHT11_Read_Byte(sensor);
		}
		if ((buf[0] + buf[1] + buf[2] + buf[3]) == buf[4])
		{
			sensor->humidity = buf[0];
			sensor->temperature = buf[2];
		}
	}
	else
		return 1;
	return 0;
}

// 初始化DHT11的IO口 DQ 同时检测DHT11的存在
// 返回1:不存在
// 返回0:存在
uint8_t DHT11_Init(struct DHT11_Typedef *sensor)
{
	DHT11_Rst(sensor);			// 复位DHT11
	return DHT11_Check(sensor); // 等待DHT11的回应
}

DHT11_Typedef Create_DHT11_Sensor(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
	DHT11_Typedef sensor;
	sensor.GPIOx = GPIOx;
	sensor.GPIO_Pin = GPIO_Pin;
	sensor.Init = DHT11_Init;
	sensor.Read_Data = DHT11_Read_Data;
	return sensor;
}

/*
 * modbus.c
 *
 *  Created on: May 8, 2026
 *      Author: Indefol
 */

#include "modbus.h"
#include "string.h"
static UART_HandleTypeDef *modbus_uart;

static uint8_t tx[256], rx[256];
static int16_t holding_register[HOLDING_REGISTER_COUNT];

uint16_t modbusCRC(uint8_t *buf, uint16_t len)
{
	uint16_t crc = 0xFFFF;

	for(uint8_t pos = 0; pos < len; pos++)
	{
		crc ^= (uint16_t)buf[pos];
		for(uint8_t i=0; i< 8; i++)
		{
			if( crc&0x0001)
			{
				crc >>= 1;
				crc ^= 0xA001;
			}
			else
			{
				crc >>= 1;
			}
		}
	}
	return crc;
}

void RS485_Send(uint8_t *data, uint16_t len)
{
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
	HAL_UART_Transmit(modbus_uart, data, len, 10);
	while(__HAL_UART_GET_FLAG(modbus_uart, UART_FLAG_TC) == RESET);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
}

void modbus_Init(UART_HandleTypeDef *huart)
{
	modbus_uart = huart;
	//When PA4 is low, MAX485 is in receiver mode
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, 0);
}
void modbusPoll()
{
	uint16_t len=0;

	__HAL_UART_CLEAR_OREFLAG(modbus_uart);
	__HAL_UART_CLEAR_NEFLAG(modbus_uart);
	__HAL_UART_CLEAR_FEFLAG(modbus_uart);
	if(HAL_UART_Receive(modbus_uart, rx, 8, 15 ) == HAL_OK)
	{
		if(rx[0] != 0x03) return;
		if(rx[1] == 0x03)
		{
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_RESET);
			uint16_t startReg = rx[2]<<8 | rx[3];
			uint16_t regCount = rx[4]<<8 | rx[5];

			tx[0] = 0x03;
			tx[1] = 0x03;
			tx[2] = regCount*2;
			for(int i =0; i < regCount; i++)
			{
				uint16_t value = holding_register[startReg + i];
				tx[3 + i*2] = value>>8;
				tx[4 + i*2] = value&0xFF;
			}
			len = 3 + regCount*2;
			uint16_t crc = modbusCRC(tx, len);
			tx[len++] = crc & 0xFF;
			tx[len++] = crc >> 8;
			RS485_Send(tx, len);
		}
	}
    else
    {
        /* ② Nếu lỗi/timeout → reset hẳn UART state */
        HAL_UART_AbortReceive(modbus_uart);
        __HAL_UART_CLEAR_OREFLAG(modbus_uart);
    }
}

void modbus_SetHoldingRegister(uint16_t pos, uint16_t data)
{
	holding_register[pos] = data;
}

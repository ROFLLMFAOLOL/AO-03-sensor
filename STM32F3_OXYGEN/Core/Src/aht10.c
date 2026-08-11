/*
 * aht10.c
 *
 *  Created on: May 13, 2026
 *      Author: Indefol
 */
#include "aht10.h"
uint32_t humidity, temp=0;

HAL_StatusTypeDef aht10_read(I2C_HandleTypeDef *hi2c,aht10 *data)
{
	uint8_t tx[3];
	uint8_t rx[6];
	tx[0] = 0xAC;
	tx[1] = 0x33;
	tx[2] = 0x00;
	HAL_I2C_Master_Transmit(hi2c, AHT_ADDR, tx, 3, HAL_MAX_DELAY);
	HAL_Delay(80);
	if(HAL_I2C_Master_Receive(hi2c, AHT_ADDR, rx, 6, HAL_MAX_DELAY) != HAL_OK)
	{
		return HAL_ERROR;
	}
	humidity= ((uint32_t)(rx[1])<<12) | ((uint32_t)(rx[2])<<4) | ((uint32_t)(rx[3]&0xF0)>>4);
	temp = ((uint32_t)(rx[3]&0x0F)<<16) | ((uint32_t)((rx[4])<<8) | (uint32_t)(rx[5]));
	data->humidity = (float)((humidity/1048576.0f)*100.0f);
	data->temp = (float)((temp/1048576.0f)*200.0f - 50);
	return HAL_OK;
}


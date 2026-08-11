/*
 * EEPROM.c
 *
 *  Created on: Mar 18, 2026
 *      Author: Indefol
 */
#include "EEPROM.h"

void EEPROM_Write(uint16_t addr, int16_t data)
{
	int8_t tx[2];
	tx[0] = (int8_t)(data>>8);    //8 bits high
	tx[1] = (int8_t)(data&0xFF);  //8 bits low
    HAL_I2C_Mem_Write(&hi2c2, EEPROM_ADDR, addr,I2C_MEMADD_SIZE_16BIT, tx, 2, HAL_MAX_DELAY);
	HAL_Delay(6);
}

int16_t EEPROM_Read(uint16_t adr)
{
	uint8_t rx[2];
	HAL_I2C_Mem_Read(&hi2c2, EEPROM_ADDR, adr, I2C_MEMADD_SIZE_16BIT, rx, 2, HAL_MAX_DELAY);
	return (int16_t)((rx[0]<<8)|rx[1]);
}

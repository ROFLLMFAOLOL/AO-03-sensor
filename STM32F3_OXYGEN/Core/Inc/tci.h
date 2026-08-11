/*
 * tci.h
 *
 *  Created on: May 14, 2026
 *      Author: Indefol
 */

#ifndef INC_TCI_H_
#define INC_TCI_H_

#include "stm32f3xx_hal.h"
#include "modbus.h"

extern I2C_HandleTypeDef hi2c2;

#define TCI_ADDR (0x36<<1)

int16_t tci_read(I2C_HandleTypeDef *hi2c, uint8_t humidity, uint8_t temp);

#endif /* INC_TCI_H_ */

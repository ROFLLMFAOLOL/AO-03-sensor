/*
 * EEPROM.h
 *
 *  Created on: Mar 18, 2026
 *      Author: Indefol
 */

#ifndef INC_EEPROM_H_
#define INC_EEPROM_H_

#include "stm32f3xx_hal.h"
extern I2C_HandleTypeDef hi2c2;

#define EEPROM_ADDR (0x50<<1)   //8bit address

void EEPROM_Write(uint16_t adr, int16_t data);

int16_t EEPROM_Read(uint16_t adr);



#endif /* INC_EEPROM_H_ */

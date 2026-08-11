/*
 * modbus.h
 *
 *  Created on: May 8, 2026
 *      Author: Indefol
 */

#ifndef INC_MODBUS_H_
#define INC_MODBUS_H_

#include "stm32f3xx_hal.h"

#define MB_SLAVE_ID 0x03
#define HOLDING_REGISTER_COUNT 10

void modbus_Init(UART_HandleTypeDef *huart);
void modbusPoll(void);
uint16_t modbusCRC(uint8_t *buf, uint16_t len);
void modbus_SetHoldingRegister(uint16_t pos, uint16_t data);



#endif /* INC_MODBUS_H_ */

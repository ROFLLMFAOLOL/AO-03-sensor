/*
 * aht10.h
 *
 *  Created on: May 13, 2026
 *      Author: Indefol
 */

#ifndef INC_AHT10_H_
#define INC_AHT10_H_
#include "stm32f3xx_hal.h"
#define AHT_ADDR (0x38<<1)

typedef struct {
	float humidity;
	float temp;
} aht10;

HAL_StatusTypeDef aht10_read(I2C_HandleTypeDef *hi2c,aht10 *data);


#endif /* INC_AHT10_H_ */

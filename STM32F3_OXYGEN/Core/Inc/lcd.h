/*
 * lcd.h
 *
 *  Created on: Feb 26, 2026
 *      Author: DinhPhamHongQuan
 */
#include "stm32f3xx_hal.h"

extern I2C_HandleTypeDef hi2c1;

#ifndef LCD_H_
#define LCD_H_

#define LCD_ADDR 0x4E

void lcd_send_cmd(char cmd);
void lcd_send_data(char data);
void lcd_init();
void lcd_send_string(char *str);
void lcd_put_cur(int row, int col);
void lcd_clear();

#endif /* INC_LCD_H_ */

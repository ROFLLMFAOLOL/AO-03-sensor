#include "tci.h"

static uint16_t crc16_check(const uint8_t *data, uint16_t len)
{
    uint16_t crc = 0xFFFF;

    for(uint16_t i = 0; i < len; i++)
    {
        crc ^= (uint16_t)data[i] << 8;

        for(uint8_t b = 0; b < 8; b++)
        {
            if(crc & 0x8000)
            {
                crc = (crc << 1) ^ 0x1021;
            }
            else
            {
                crc <<= 1;
            }
        }
    }

    return crc;
}

int16_t tci_read(I2C_HandleTypeDef *hi2c, uint8_t humidity, uint8_t temp)
{
    uint8_t tx[7];
    uint8_t rx[5];

    tx[0] = 0xA8;
    tx[1] = 0x00;
    tx[2] = humidity;
    tx[3] = temp;
    tx[4] = 0x64;

    uint16_t crc = crc16_check(tx, 5);

    tx[5] = (uint8_t)(crc >> 8);
    tx[6] = (uint8_t)(crc & 0xFF);

    if(HAL_I2C_Master_Transmit(hi2c, TCI_ADDR, tx, 7, 30) != HAL_OK)
    {
        return 0;
    }

    HAL_Delay(80);

    if(HAL_I2C_Master_Receive(hi2c, TCI_ADDR, rx, 5, 30) != HAL_OK)
    {
        return 0;
    }

    uint16_t crc_rx =
            ((uint16_t)rx[3] << 8) |
             (uint16_t)rx[4];

    uint16_t crc_cal = crc16_check(rx, 3);

    if(crc_rx != crc_cal)
    {
        return 0;
    }
    if((int16_t)(rx[1] << 8) | rx[2]<=0) return 0;
    else if((int16_t)(rx[1] << 8) | rx[2]>=400) return 400;
    return ((int16_t)rx[1] << 8) | rx[2];
}

#ifndef I2C_H
#define I2C_H

#include "driver/i2c.h"
#include "esp_err.h"

#define I2C_MASTER_NUM I2C_NUM_0

#define I2C_MASTER_SDA_IO 37
#define I2C_MASTER_SCL_IO 38

#define I2C_MASTER_FREQ_HZ 400000

#define MPU6050_ADDR 0x68
#define LCD1602_ADDR 0x27
#define MPU6050_WAKE 0x00

esp_err_t i2c_master_init(void);

#endif
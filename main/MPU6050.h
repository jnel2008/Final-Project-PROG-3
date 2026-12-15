#ifndef MPU6050_H
#define MPU6050_H

#include <stdint.h>
#include <stddef.h>
#include "esp_err.h"

// MPU6050 register addresses
#define MPU6050_WHO_AM_I_REG  0x75
#define MPU6050_PWR_MGMT_1   0x6B
#define MPU6050_ACCEL_XOUT_H 0x3B
#define MPU6050_WAKE_ADDR    0x00

// Function declarations
esp_err_t mpu6050_write_byte(uint8_t reg_addr, uint8_t data);

esp_err_t mpu6050_read_bytes(uint8_t reg_addr, uint8_t *data, size_t len);

#endif
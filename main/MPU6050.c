#include "I2C.h"
#include "MPU6050.h"

//read byte from MPU
esp_err_t mpu6050_read_bytes(
    uint8_t reg_addr,
    uint8_t *data,
    size_t len
)
{
    return i2c_master_write_read_device(
        I2C_MASTER_NUM,
        MPU6050_ADDR,
        &reg_addr,
        1,
        data,
        len,
        pdMS_TO_TICKS(1000)
    );
}

//write byte to MPU
esp_err_t mpu6050_write_byte(uint8_t reg_addr, uint8_t data)
{
    uint8_t buf[2] = {
        reg_addr,
        data
    };

    return i2c_master_write_to_device(
        I2C_MASTER_NUM,
        MPU6050_ADDR,
        buf,
        sizeof(buf),
        pdMS_TO_TICKS(1000)
    );
}
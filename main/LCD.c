#include "LCD.h"
#include "I2C.h"

#include <stdint.h>

#include "hd44780.h"
#include "driver/i2c.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


//send byte to LCD
static esp_err_t lcd_i2c_write(
    const hd44780_t *lcd,
    uint8_t data
)
{
    (void)lcd;

    return i2c_master_write_to_device(
        I2C_MASTER_NUM,
        LCD1602_ADDR,
        &data,
        1,
        pdMS_TO_TICKS(100)
    );
}


//lcd config
static hd44780_t lcd = {
    .write_cb = lcd_i2c_write,

    .font = HD44780_FONT_5X8,
    .lines = 2,

    .pins = {
        .rs = 0,
        .e = 2,

        .d4 = 4,
        .d5 = 5,
        .d6 = 6,
        .d7 = 7,

        .bl = 3
    }
};

//initialize the LCD
esp_err_t lcd1602_init(void)
{
    return hd44780_init(&lcd);
}

//clear the screen
esp_err_t lcd1602_clear(void)
{
    return hd44780_clear(&lcd);
}

//place cursor
esp_err_t lcd1602_set_cursor(uint8_t col, uint8_t row)
{
    return hd44780_gotoxy(&lcd, col, row);
}

//print a character to the screen
esp_err_t lcd1602_print(const char *text)
{
    return hd44780_puts(&lcd, text);
}

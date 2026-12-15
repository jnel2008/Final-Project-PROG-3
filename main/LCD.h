#ifndef LCD_H
#define LCD_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

esp_err_t lcd1602_init(void);
esp_err_t lcd1602_clear(void);
esp_err_t lcd1602_print(const char *text);
esp_err_t lcd1602_set_cursor(uint8_t col, uint8_t row);

#endif
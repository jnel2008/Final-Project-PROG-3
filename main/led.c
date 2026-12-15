#include "stdio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "driver/adc.h"
#include "math.h"
#include "string.h"
#include "esp_log.h"            // ESP-IDF logging macros (ESP_LOGI, ESP_LOGE)
#include "esp_err.h"            // ESP-IDF error codes and ESP_ERROR_CHECK macro
#include "driver/i2c.h"         // ESP-IDF I2C Master driver API
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led.h"

void led_setup(){ //sets up direction and pullup configuration for the RGB LED
    gpio_set_pull_mode(BLUE, GPIO_PULLUP_ONLY);
    gpio_set_direction(BLUE, GPIO_MODE_OUTPUT);

    gpio_set_pull_mode(RED, GPIO_PULLUP_ONLY);
    gpio_set_direction(RED, GPIO_MODE_OUTPUT);

    gpio_set_pull_mode(GREEN, GPIO_PULLUP_ONLY);
    gpio_set_direction(GREEN, GPIO_MODE_OUTPUT);
}

//Changes color of RGB LED. arg1 is for red, arg2 for green, arg3 for blue
void led(int valueR, int valueG, int valueB){
      gpio_set_level(RED, valueR);
      gpio_set_level(GREEN, valueG);
      gpio_set_level(BLUE, valueB);
}
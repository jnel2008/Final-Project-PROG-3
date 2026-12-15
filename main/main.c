#include "stdio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "driver/adc.h"
#include "math.h"
#include "string.h"         // ESP-IDF logging macros (ESP_LOGI, ESP_LOGE)
#include "esp_err.h"            // ESP-IDF error codes and ESP_ERROR_CHECK macro
#include "driver/i2c.h"         // ESP-IDF I2C Master driver API
#include "led.h"
#include "LCD.h"
#include "MPU6050.h"
#include "I2C.h"
#include "keypad.h"

//keypad stuff
char passwd[5] = {0};
const char Rightpasswd[] = "1234";
int inputs = 0;


void app_main(void)
{
    //setup I2C
    //esp_err_t err = i2c_master_init();

    //set up LEDS
    led_setup();

    //set up keypad
    keypad_setup();

    //set led to blue
    led(1, 1, 0);

    //wake MPU (crashes ESP so dont use this for now)
    //ESP_ERROR_CHECK(mpu6050_write_byte(MPU6050_PWR_MGMT_1, 0x00));

    printf("Enter Password:");

    while (1)
    {
        char key = scan_keypad();

        if (key != '\0')
        {
            printf("*");  //hides inputted keys

            if (key == '*')
            {
                //clear password when * is pressed
                memset(passwd, 0, sizeof(passwd));

                //reset input array
                inputs = 0;

                printf("Password cleared!\nEnter Password:");
            }
        }
        
        //checking validity of password
        if(strcmp(passwd, Rightpasswd) == 0){ //if correct
            printf("Correct Password\n");
            for(int i = 0; i < 4; i++){
            led(1, 0, 1); //set light to green
            vTaskDelay(pdMS_TO_TICKS(500));
            led(1, 1, 1); //turn LED off to create blinking
            vTaskDelay(pdMS_TO_TICKS(500));
            }
            printf("Accel: | Gyro: | Temp:");
            //mpu6050_read_bytes(); //fix with actual values
        }
        
         if(strcmp(passwd, Rightpasswd) != 0){ //if incorrect
            printf("Incorrect Password, try again.\n");
            for(int i = 0; i < 4; i++)
            led(0, 1, 1); //set light to red
            vTaskDelay(pdMS_TO_TICKS(500));
            led(1, 1, 1); //turn LED off to create blinking
            vTaskDelay(pdMS_TO_TICKS(500));
        }

        vTaskDelay(pdMS_TO_TICKS(50));

        
    }

    
}

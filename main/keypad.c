#include "stdio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "keypad.h"

//rows & cols array
int scanRowPins[ROWS] = {17, 13, 8, 3};
int colPins[COLS] = {40, 9, 10, 11};

char key = '\0';

char keys[ROWS][COLS] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

//sets up keypad GPIO and pullup configuration
void keypad_setup(){

  //setting ROWS GPIO mode to input
   for(int r_dir = 0; r_dir < ROWS; r_dir++){
    gpio_set_direction(scanRowPins[r_dir], GPIO_MODE_INPUT);
   }

    //setting COLS GPIO mode to input
   for(int c_dir = 0; c_dir < COLS; c_dir++){
    gpio_set_direction(colPins[c_dir], GPIO_MODE_INPUT);
   }

    //setting ROWS GPIO mode to pullup
   for(int r_pull = 0; r_pull < ROWS; r_pull++){
    gpio_set_pull_mode(scanRowPins[r_pull], GPIO_PULLUP_ONLY);
   }

   //setting COLS GPIO mode to pullup
   for(int c_pull = 0; c_pull < COLS; c_pull++){
    gpio_set_pull_mode(colPins[c_pull], GPIO_PULLUP_ONLY);
   }

}

//scans keypad for input
char scan_keypad(void) {

    uint8_t scanVal;
    for (int i = 0; i < ROWS; i++) {
        scanVal = ~(1 << i); 

        for (int j = 0; j < ROWS; j++) {
            // 1. here, 'pins' can be either row pins or column pins. Select the correct one
            uint8_t currentBit = (scanVal >> j) & 1;  //created variable to store the bitwise read
            gpio_set_level(scanRowPins[j], currentBit); 
        }
        vTaskDelay(pdMS_TO_TICKS(5));

        for (int k = 0; k < COLS; k++) {
            // 2. pullup configuration
            //set check condition to 0
            if (gpio_get_level(colPins[k]) == 0) { 
                while (gpio_get_level(colPins[k]) == 0) {
                    vTaskDelay(pdMS_TO_TICKS(50));
                }
                return keys[i][k]; //set parameters to i and k as they are used for rows and cols
            }
        }
    }

    key = scan_keypad();

    return '\0';
  }
  
  

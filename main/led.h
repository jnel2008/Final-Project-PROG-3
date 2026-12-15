#ifndef LED_H
#define LED_H

#define RED GPIO_NUM_4
#define GREEN  GPIO_NUM_5
#define BLUE GPIO_NUM_6

void led_setup();

void led(int valueR, int valueG, int valueB);

#endif
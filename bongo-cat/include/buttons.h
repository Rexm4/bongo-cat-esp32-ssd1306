#ifndef BUTTONS_H__
#define BUTTONS_H__

#include <driver/gpio.h>
#include <stdbool.h>

#define BTN_RIGHT GPIO_NUM_2
#define BTN_LEFT  GPIO_NUM_3

void buttons_init(void);

bool button_right_pressed(void);
bool button_left_pressed(void);

#endif  // BUTTONS_H__

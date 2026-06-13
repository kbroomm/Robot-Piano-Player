#ifndef PWM_H
#define PWM_H

#include "main.h"
#include "app_config.h"
#include <stdbool.h>

#define FORWARD true
#define REVERSE false

#define key_width PIANO_KEY_WIDTH_M

void move(bool direction, float percent, uint16_t finger);
void stop(uint16_t finger);
void home_position(void);
float set_final_position(int16_t note, int16_t octave);

#endif /* PWM_H */

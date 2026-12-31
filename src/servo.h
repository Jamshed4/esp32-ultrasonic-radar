#ifndef SERVO_H
#define SERVO_H

#include "driver/ledc.h"

void servo_init(void);
void servo_set_angle(void);
void servo_get_angle(void);
void servo_set_pulse_us(void);
uint32_t get_duty_pulse(uint8_t angle);

#endif

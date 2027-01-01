#ifndef SERVO_H
#define SERVO_H

#include "driver/ledc.h"
#include "driver/gpio.h"

void servo_init(void);
void servo_set_angle(uint8_t angle);
float servo_get_angle(void);
void servo_set_pulse_us(uint32_t pulse_us);
uint32_t pulse_to_duty(uint32_t pulse_us);

#endif

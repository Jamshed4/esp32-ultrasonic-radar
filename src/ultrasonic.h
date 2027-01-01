#ifndef ULTRASONIC_H
#define ULTRASONIC_H

// C library
#include <stdint.h>

// ESP-IDF library
#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"


float read_distance_cm(int64_t pulse);
void print_distance(int64_t pulse);
int64_t pulse_distance(gpio_num_t TRIG_PIN, gpio_num_t ECHO_PIN);
//float Average_Distance(void);

#endif

#include "servo.h"

static ledc_timer_t my_timer = LEDC_TIMER_0;

#define SERVO_GPIO GPIO_NUM_19 
#define SERVO_SPEED_MODE LEDC_HIGH_SPEED_MODE 
#define SERVO_CHANNEL LEDC_CHANNEL_0

#define MAX_ANGLE 180
#define MIN_ANGLE 0
#define MAX_DUTY_PULSE_US 20000
#define MAX_PULSE 2500
#define MIN_PULSE 500

static uint8_t current_angle = 0;

void servo_init(void) {
    ledc_timer_config_t ledc_timer = {
        .speed_mode = SERVO_SPEED_MODE,
        .duty_resolution = LEDC_TIMER_13_BIT,
        .timer_num = my_timer,
        .freq_hz = 50,
        .clk_cfg = LEDC_AUTO_CLK
    };

    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    ledc_channel_config_t ledc_channel = {
        .gpio_num = SERVO_GPIO,
        .speed_mode = SERVO_SPEED_MODE,
        .channel = SERVO_CHANNEL,
        .timer_sel = LEDC_TIMER_0,
        .duty = 0,
        .hpoint = 0,
    };

    
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));
}

void servo_set_angle(uint8_t angle) {
    // ensuring that the current angle cannot exceed the limits defined
    if(angle > MAX_ANGLE) {
        angle = MAX_ANGLE;
    } else if(angle < MIN_ANGLE) {
        angle = MIN_ANGLE;
    }
    current_angle = angle;

    // linearly interpolates angle (degrees) into a pulse width (microseconds)
    uint32_t pulse_us = MIN_PULSE + ((angle - MIN_ANGLE) / (float)(MAX_ANGLE - MIN_ANGLE)) * (MAX_PULSE - MIN_PULSE);
    servo_set_pulse_us(pulse_us);

}

float servo_get_angle(void) {
    return current_angle;
}


void servo_set_pulse_us(uint32_t pulse_us) {
    ESP_ERROR_CHECK(ledc_set_duty(SERVO_SPEED_MODE, SERVO_CHANNEL, pulse_to_duty(pulse_us)));
    ESP_ERROR_CHECK(ledc_update_duty(SERVO_SPEED_MODE, SERVO_CHANNEL));

}

uint32_t pulse_to_duty(uint32_t pulse_us) {
    // ensures pulse doesnt exceed the limit of 20000
    if(pulse_us > MAX_DUTY_PULSE_US) {
        pulse_us = MAX_DUTY_PULSE_US;
    }

    // max duty ticks for 13 bit ledc value (2^13 - 1 = 8191)
    uint64_t dutyResolution = (1U << 13) - 1;
    uint32_t duty = (((uint64_t)pulse_us * dutyResolution) / MAX_DUTY_PULSE_US);
    return duty; 
}
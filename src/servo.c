#include "servo.h"


ledc_timer_t my_timer = LEDC_TIMER_0;

#define LEDC 16

void servo_init(void) {
    ledc_timer_config_t ledc_timer = {
        .speed_mode = LEDC_HIGH_SPEED_MODE,
        .duty_resolution = LEDC_TIMER_13_BIT,
        .timer_num = my_timer,
        .freq_hz = 50,
        .clk_cfg = LEDC_AUTO_CLK
    };

    ledc_timer_config(&ledc_timer);

    ledc_channel_config_t ledc_channel = {
        .gpio_num = LEDC,
        .speed_mode = LEDC_HIGH_SPEED_MODE,
        .channel = LEDC_CHANNEL_0,
        .timer_sel = LEDC_TIMER_0,
        .duty = 0,
        .hpoint = 0,
    };

    
    ledc_channel_config(&ledc_channel);
}

void servo_set_angle(void) {

}

void servo_get_angle(void) {

}

void servo_set_pulse_us(void) {

}
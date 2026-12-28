#include "servo.h"

ledc_timer_t my_timer = LEDC_TIMER_0;

void servo_init(void) {
    ledc_timer_config_t ledc_timer = {
        .speed_mode = LEDC_HIGH_SPEED_MODE,
        .duty_resolution = LEDC_TIMER_10_BIT,
        .timer_num = my_timer,
        .freq_hz = 50,
        .clk_cfg = LEDC_AUTO_CLK
    };

    ledc_channel_config_t ledc_config = {

    };

    ledc_timer_config(&ledc_timer);
    ledc_channel_config(&ledc_config);
}

void servo_set_angle(void) {

}

void servo_get_angle(void) {

}

void servo_set_pulse_us(void) {

}
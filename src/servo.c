#include "servo.h"

ledc_timer_t my_timer = LEDC_TIMER_0;

#define SERVO_GPIO 19 
#define SERVO_MODE LEDC_HIGH_SPEED_MODE 
#define SERVO_CHANNEL LEDC_CHANNEL_0

#define MAX_ANGLE 180
#define MIN_ANGLE 0


void servo_init(void) {
    ledc_timer_config_t ledc_timer = {
        .speed_mode = SERVO_MODE,
        .duty_resolution = LEDC_TIMER_13_BIT,
        .timer_num = my_timer,
        .freq_hz = 50,
        .clk_cfg = LEDC_AUTO_CLK
    };

    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    ledc_channel_config_t ledc_channel = {
        .gpio_num = SERVO_GPIO,
        .speed_mode = SERVO_MODE,
        .channel = SERVO_CHANNEL,
        .timer_sel = LEDC_TIMER_0,
        .duty = 0,
        .hpoint = 0,
    };

    
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));
}

void servo_set_angle(void) {

}

float servo_get_angle(void) {

}

void servo_set_pulse_us(uint32_t pulse_us) {

}

uint32_t angle_to_duty_cycle(uint8_t angle) {
    
}
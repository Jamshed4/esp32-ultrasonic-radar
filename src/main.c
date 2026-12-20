#include <stdio.h>
#include <stdint.h>

#include "ultrasonic.h"
#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"


#define ECHO 23
#define TRIG 22

int64_t pulseDistance(void);


void app_main(void) {
    gpio_config_t i_conf = {
        .pin_bit_mask = (1ULL << ECHO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config_t o_conf = {
        .pin_bit_mask = (1ULL << TRIG),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };

    gpio_config(&i_conf);
    gpio_config(&o_conf);

    gpio_set_level(TRIG, 0);
    esp_rom_delay_us(10);

    while(1) {
        int64_t pulse = pulseDistance();
        if(pulse == -1) {
            printf("Distance is out of range\n");
        } else {
            float distance = read_distance_cm(pulse);
            printf("The distance is: %.2fcm\n", distance);
        }
        vTaskDelay(pdMS_TO_TICKS(60));
    }
}

int64_t pulseDistance(void) { 

    gpio_set_level(TRIG, 1);
    esp_rom_delay_us(10);
    gpio_set_level(TRIG, 0);
    esp_rom_delay_us(10);

    int64_t start_wait = esp_timer_get_time();
    while(gpio_get_level(ECHO) == 0 && (start_wait - esp_timer_get_time()) < 30000) {}
    if((esp_timer_get_time() - start_wait)  >= 30000) {
        return -1;
    }
    int64_t high = esp_timer_get_time();

    start_wait = esp_timer_get_time();

    while(gpio_get_level(ECHO) == 1 && (start_wait - esp_timer_get_time()) < 30000) {}
    if((esp_timer_get_time() - start_wait) >= 30000) {
        return -1;
    }
    int64_t low = esp_timer_get_time();

    int64_t pulse = low - high;
    return pulse;
}
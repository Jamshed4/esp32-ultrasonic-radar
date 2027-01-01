// C Libraries
#include <stdio.h>
#include <stdint.h>

//ESP-IDF Libraries
#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"

//Header Files
#include "ultrasonic.h"
#include "servo.h"

// defines names for pins I am using so we dont have to manually type out numbers
#define ECHO GPIO_NUM_22
#define TRIG GPIO_NUM_23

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

    ESP_ERROR_CHECK(gpio_config(&i_conf));
    ESP_ERROR_CHECK(gpio_config(&o_conf));

    // initalises the servo timer and channel
    servo_init();

    gpio_set_level(TRIG, 0);
    esp_rom_delay_us(10);

    // where the radar will continously scan
    while(1) {
        int64_t pulse = pulse_distance(TRIG,ECHO);
        print_distance(pulse);
        vTaskDelay(pdMS_TO_TICKS(60));
    }
}

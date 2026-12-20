#include <stdio.h>
#include <stdint.h>

#include "ultrasonic.h"
#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"

#define ECHO 23
#define TRIG 22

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
        if (pulse == -1) {
            printf("Distance is out of range\n");
        } else {
            float distance = read_distance_cm(pulse);
            printf("The distance is: %.2fcm\n", distance);
        }
        vTaskDelay(pdMS_TO_TICKS(60));
    }
}

#include "ultrasonic.h"
#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"

#define TRIG 23
#define ECHO 22

float read_distance_cm(int64_t pulse) {
    return ((pulse *  0.0343) / 2);
}

void print_distance(int64_t pulse) {
    if (pulse == -1) {
        printf("Distance is out of range\n");
    } else {
        float distance = read_distance_cm(pulse);
        printf("The distance is: %.2fcm\n", distance);
    }
    
}

int64_t pulse_distance(void) {

    gpio_set_level(TRIG, 1);
    esp_rom_delay_us(10);
    gpio_set_level(TRIG, 0);
    esp_rom_delay_us(10);

    int64_t start_wait = esp_timer_get_time();
    while(gpio_get_level(ECHO) == 0 && (esp_timer_get_time() - start_wait) < 30000) {}
    if(gpio_get_level(ECHO) == 0) {
        return -1;
    }
    int64_t high = esp_timer_get_time();

    start_wait = esp_timer_get_time();

    while(gpio_get_level(ECHO) == 1 && (esp_timer_get_time() - start_wait) < 30000) {}
    if(gpio_get_level(ECHO) == 1) {
        return -1;
    }
    int64_t low = esp_timer_get_time();

    int64_t pulse = low - high;
    return pulse;
}

/*float Average_Distance(void) {
    int n = 0;
    float avgDistance = 0;

    int64_t pulse = 0;
    float distance = 0;

    while(n < 5) {
        pulse = pulseDistance();

        if(pulse != -1) {
           printf("Index: %d\n", n);
            distance = read_distance_cm(pulse);
            printf("Current Distance is: %.2f\n", distance);
            avgDistance = avgDistance + distance;
            n++;
        }
    }
    return avgDistance = avgDistance / n;
}

PUT IN MAIN FUCTION IF YOU WANT TO TEST

float avgDistance = Average_Distance();
printf("The average distance is: %.2f\n", avgDistance);
vTaskDelay(pdMS_TO_TICKS(60));
*/

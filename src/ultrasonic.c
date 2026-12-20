#include <stdint.h>
#include "ultrasonic.h"

float read_distance_cm(int64_t pulse) {
    return ((pulse *  0.0343) / 2);
}
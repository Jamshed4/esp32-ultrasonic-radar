#include <stdio.h>
#include "ultrasonic.h"

float read_distance_cm(int pulse) {
    return ((pulse *  0.0343) / 2);
}
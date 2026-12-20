#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include <stdint.h>

float read_distance_cm(int64_t pulse);
int64_t pulseDistance(void);
//float Average_Distance(void);

#endif

#ifndef SERVOS_H
#define SERVOS_H

#include "driver/mcpwm_prelude.h"

extern mcpwm_cmpr_handle_t comparators[8];

// fonction pour mettre un servo à un angle précis
void set_servo_angle(int servo_index, int angle);

#endif // SERVOS_H
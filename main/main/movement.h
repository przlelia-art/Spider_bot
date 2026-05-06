#ifndef MOVEMENT_H
#define MOVEMENT_H

#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "servos.h"

// Raccourci pour pas écrire vTaskDelay à chaque fois
#define WAIT_MS(ms) vTaskDelay(pdMS_TO_TICKS(ms))

// une "frame" c'est la position de tous les servos à un instant T
typedef struct {
    int      angles[8];    // angle de chacun des 8 servos
    uint32_t duration_ms;  // combien de temps on reste dans cette position
} SpiderFrame;

#endif // MOVEMENT_H
#ifndef MOVEMENT_H
#define MOVEMENT_H

#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/ledc.h"

#define WAIT_MS(ms) vTaskDelay(pdMS_TO_TICKS(ms))

#define LEDC_MODE        LEDC_LOW_SPEED_MODE
#define NUM_SERVOS       8

// angles de départ de ton camarade, on construit tout autour
static const int servo_start_angles[NUM_SERVOS] = {
    90, 90, 85, 80, 95, 120, 80, 135
};

// la même fonction que dans main.c pour convertir un angle en duty
static uint32_t angle_to_duty(uint32_t angle) {
    uint32_t pulse_us = 500 + (angle * (2500 - 500)) / 180;
    return (pulse_us * 16384) / 20000;
}

// bouger un servo
static void set_servo_angle(int index, int angle) {
    if (index < 0 || index >= NUM_SERVOS) return;
    if (angle < 0)   angle = 0;
    if (angle > 180) angle = 180;
    ledc_set_duty(LEDC_MODE, (ledc_channel_t)index, angle_to_duty(angle));
    ledc_update_duty(LEDC_MODE, (ledc_channel_t)index);
}

// une frame = position des 8 servos à un instant T (angles 0 à 180°)
typedef struct {
    int      angles[8];
    uint32_t duration_ms;
} SpiderFrame;

static void play_sequence(const SpiderFrame* frames, int n, int repeats)
{
    for (int r = 0; r < repeats; r++)
        for (int f = 0; f < n; f++) {
            for (int s = 0; s < NUM_SERVOS; s++)
                set_servo_angle(s, frames[f].angles[s]);
            WAIT_MS(frames[f].duration_ms);
        }
}

// position neutre = exactement les angles de départ de ton camarade
static const SpiderFrame neutral_seq[] = {
    { { 90, 90, 85, 80, 95, 120, 80, 135 }, 500 },
};
void do_neutral(void) { play_sequence(neutral_seq, 1, 1); }

// marche — angles construits autour des angles de départ
static const SpiderFrame walk_seq[] = {
    { {  70,  90,  85, 100,  65, 120,  80, 165 }, 200 },
    { { 110,  90,  85,  60,  95, 120,  80, 135 }, 200 },
    { {  90,  70, 105,  80,  95,  90, 110, 135 }, 200 },
    { {  90, 110,  65,  80,  95, 120,  80, 135 }, 200 },
};
void do_walk(int steps) { play_sequence(walk_seq, 4, steps); }

// danse
static const SpiderFrame dance_seq[] = {
    { {  60, 120,  55,  50,  95, 120,  80, 135 }, 300 },
    { { 120,  60, 115, 110,  95, 120,  80, 135 }, 300 },
    { {  90,  90,  85,  80,  50,  75,  35,  90 }, 400 },
    { {  90,  90,  85,  80, 140, 165, 125, 180 }, 400 },
    { {  90,  90,  85,  80,  95, 120,  80, 135 }, 300 },
};
void do_dance(void) { play_sequence(dance_seq, 5, 3); }

#endif // MOVEMENT_H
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

// cette fonction prend un tableau de frames et les joue dans l'ordre
// repeat permet de rejouer la séquence plusieurs fois si besoin
static void play_sequence(const SpiderFrame* frames, int n, int repeats)
{
    for (int r = 0; r < repeats; r++)
        for (int f = 0; f < n; f++) {
            for (int s = 0; s < 8; s++)
                set_servo_angle(s, frames[f].angles[s]); // on bouge chaque servo
            WAIT_MS(frames[f].duration_ms); // on attend avant la frame suivante
        }
}

// tous les servos à 0 = le robot est bien centré et stable
static const SpiderFrame neutral_seq[] = {
    { { 0, 0, 0, 0, 0, 0, 0, 0 }, 500 },
};

void do_neutral(void)
{
    play_sequence(neutral_seq, 1, 1);
}

static const SpiderFrame walk_seq[] = {
    // on lève les pattes avant-droite et arrière-gauche en même temps
    { { -20,   0,   0,  20, -30,   0,   0,  30 }, 200 },
};

// on pose ces mêmes pattes vers l'avant
    { {  20,   0,   0, -20,   0,   0,   0,   0 }, 200 },

// maintenant c'est l'autre diagonale qui se lève
    { {   0, -20,  20,   0,   0, -30,  30,   0 }, 200 },

// on pose cette deuxième diagonale vers l'avant, un cycle complet
    { {   0,  20, -20,   0,   0,   0,   0,   0 }, 200 },

// steps = nombre de cycles de marche qu'on veut faire
void do_walk(int steps)
{
    play_sequence(walk_seq, 4, steps);
}

static const SpiderFrame dance_seq[] = {
    // le robot se penche sur la gauche
    { { -30,  30, -30,  30,   0,   0,   0,   0 }, 300 },
};

// puis sur la droite
    { {  30, -30,  30, -30,   0,   0,   0,   0 }, 300 },

// les jambes montent
    { {   0,   0,   0,   0, -45,  45, -45,  45 }, 400 },

// les jambes descendent
    { {   0,   0,   0,   0,  45, -45,  45, -45 }, 400 },

// retour au centre pour finir proprement
    { {   0,   0,   0,   0,   0,   0,   0,   0 }, 300 },
};

// on joue la danse 3 fois
void do_dance(void)
{
    play_sequence(dance_seq, 5, 3);
}

#endif // MOVEMENT_H
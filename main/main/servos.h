#ifndef SERVOS_H // si c'est pas encore défini
#define SERVOS_H // alors définit le maintenant

#include "driver/mcpwm_prelude.h" // accès a tous les fonctions de MCPWM

extern mcpwm_cmpr_handle_t comparators[8];

// fonction pour mettre un servo à un angle précis
void set_servo_angle(int servo_index, int angle);

#endif // fin de la portection de l'inclusion
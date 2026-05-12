#ifndef SERVOS_H // si c'est pas encore défini
#define SERVOS_H // alors définit le maintenant

#include "driver/mcpwm_prelude.h" // accès a tous les fonctions de MCPWM

extern mcpwm_cmpr_handle_t comparators[8];
extern uint32_t example_angle_to_compare(int angle);
extern uint32_t angle_to_duty(uint32_t angle);

// fonction pour mettre un servo à un angle précis
void set_servo_angle(int servo_index, int angle)
    {
        ESP_ERROR_CHECK(mcpwm_comparator_set_compare_value(comparators[servo_index], example_angle_to_compare(angle)));
    }

#endif // fin de la portection de l'inclusion
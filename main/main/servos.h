#ifndef SERVOS_H // si c'est pas encore défini
#define SERVOS_H // alors définit le maintenant

#include "driver/ledc.h" // accès aux fonctions LEDC

// on déclare les fonctions définies dans main.c
extern uint32_t angle_to_duty(uint32_t angle);

// fonction pour mettre un servo à un angle précis
void set_servo_angle(int servo_index, int angle)
{
    ledc_set_duty(LEDC_LOW_SPEED_MODE, (ledc_channel_t)servo_index, angle_to_duty(angle));
    ledc_update_duty(LEDC_LOW_SPEED_MODE, (ledc_channel_t)servo_index);
}

#endif // fin de la protection de l'inclusion
#include <stdio.h>

#define SERVO_MIN_PULSEWIDTH_US 500  // Largeur d'impulsion minimale en microsecondes
#define SERVO_MAX_PULSEWIDTH_US 2500  // Largeur d'impulsion maximale en microsecondes
#define SERVO_MIN_DEGREE        -90   // Minimum angle
#define SERVO_MAX_DEGREE        90    // Maximum angle

// on définit les pins des servos moteurs
#define SERVO_0_GPIO 1
#define SERVO_1_GPIO 2
#define SERVO_2_GPIO 4
#define SERVO_3_GPIO 6
#define SERVO_4_GPIO 8
#define SERVO_5_GPIO 10
#define SERVO_6_GPIO 13
#define SERVO_7_GPIO 14



void app_main(void)
{
    // 1. Initialiser les pins des servos
    // 2. Initialiser l'I2C pour l'écran
    // 3. Faire bouger les servos
}

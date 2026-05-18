#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/ledc.h"  // driver PWM pour contrôler les servos
#include "driver/i2c.h"
#include "servos.h"

static const char *TAG = "spider_bot";

// Paramètres PWM pour les servos
#define SERVO_MIN_PULSEWIDTH_US 500  // largeur d'impulsion minimale en microsecondes
#define SERVO_MAX_PULSEWIDTH_US 2500 // largeur d'impulsion maximale en microsecondes
#define SERVO_MAX_DEGREE 180  // angle maximum
#define LEDC_MODE LEDC_LOW_SPEED_MODE // mode basse vitesse
#define LEDC_DUTY_RES LEDC_TIMER_14_BIT   // résolution du timer
#define LEDC_FREQUENCY 50   // fréquence standard des servos (50Hz = 20ms)
#define NUM_SERVOS 8    // nombre de servos


// on définit les pins de l'I2C
#define I2C_SDA_GPIO 33
#define I2C_SCL_GPIO 35
#define I2C_MASTER_FREQ_HZ 100000

// tableau des pins des servos
static const int servo_gpios[NUM_SERVOS] = {
    1, 2, 4, 6, 8, 10, 13, 14
};

// angles neutres de chaque servo
static const int servo_start_angles[NUM_SERVOS] = {
    90,  // servo 0 - R1 hanche droite avant
    90,  // servo 1 - R2 hanche droite arrière
    85,  // servo 2 - L1 hanche gauche avant
    80,  // servo 3 - L2 hanche gauche arrière
    95,  // servo 4 - R4 jambe droite arrière
    120, // servo 5 - R3 jambe droite avant
    90,  // servo 6 - L3 jambe gauche avant
    150  // servo 7 - L4 jambe gauche arrière
};

// angles actuels des servos
static int servo_angles[NUM_SERVOS];

// noms des servos pour les logs
static const char *noms[NUM_SERVOS] = {
    "R1 hanche droite avant",
    "R2 hanche droite arriere",
    "L1 hanche gauche avant",
    "L2 hanche gauche arriere",
    "R4 jambe droite arriere",
    "R3 jambe droite avant",
    "L3 jambe gauche avant",
    "L4 jambe gauche arriere"
};

// conversion angle -> duty cycle (durée du pulse PWM)
uint32_t angle_to_duty(uint32_t angle) {
    uint32_t pulse_us = SERVO_MIN_PULSEWIDTH_US +
        (angle * (SERVO_MAX_PULSEWIDTH_US - SERVO_MIN_PULSEWIDTH_US))
        / SERVO_MAX_DEGREE;
    return (pulse_us * 16384) / 20000;
}

// initialisation de l'écran I2C
static void i2c_init()
{
    int i2c_master_port = I2C_NUM_0; // on définit le port
    i2c_config_t conf; // création de la config
    conf.mode = I2C_MODE_MASTER; // ESP32 = maître
    conf.sda_io_num = I2C_SDA_GPIO; // on définit le pin SDA (données)
    conf.sda_pullup_en = GPIO_PULLUP_ENABLE; // on stabilise le signal
    conf.scl_io_num = I2C_SCL_GPIO; // on définit le pin SCL (horloge)
    conf.scl_pullup_en = GPIO_PULLUP_ENABLE; // pareil que le SDA
    conf.master.clk_speed = I2C_MASTER_FREQ_HZ; // on définit la vitesse de communication
    i2c_param_config(i2c_master_port, &conf); // on applique la config
    i2c_driver_install(i2c_master_port, conf.mode, 0, 0, 0); // on installe le driver I2C
}

void app_main(void)
{
    // initialisation du timer LEDC — le chef d'orchestre du PWM
    ledc_timer_config_t timer_cfg = {
        .speed_mode = LEDC_MODE,      // mode basse vitesse
        .duty_resolution = LEDC_DUTY_RES,  // résolution 14 bits
        .timer_num = LEDC_TIMER_0,   // on utilise le timer 0
        .freq_hz = LEDC_FREQUENCY, // 50Hz = fréquence standard des servos
        .clk_cfg = LEDC_AUTO_CLK,  // source d'horloge automatique
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer_cfg));

    // initialisation des 8 canaux LEDC (un par servo)
    for (int i = 0; i < NUM_SERVOS; i++) {
        ledc_channel_config_t ch_cfg = {
            .speed_mode = LEDC_MODE,            // mode basse vitesse
            .channel = (ledc_channel_t)i,    // canal i (0 à 7)
            .timer_sel = LEDC_TIMER_0,         // on utilise le timer 0
            .intr_type = LEDC_INTR_DISABLE,    // pas d'interruption
            .gpio_num = servo_gpios[i],        // pin GPIO du servo i
            .duty = 0,                     // duty cycle initial à 0
            .hpoint = 0,
        };
        ESP_ERROR_CHECK(ledc_channel_config(&ch_cfg));
        servo_angles[i] = servo_start_angles[i]; // on stocke l'angle de démarrage
    }

    // mise à l'angle de démarrage de tous les servos
    ESP_LOGI(TAG, "Mise en position de démarrage");
    for (int i = 0; i < NUM_SERVOS; i++) {
        ledc_set_duty(LEDC_MODE, (ledc_channel_t)i, angle_to_duty(servo_start_angles[i]));
        ledc_update_duty(LEDC_MODE, (ledc_channel_t)i);
    }
    vTaskDelay(pdMS_TO_TICKS(1000)); // on attend 1 seconde que tous les servos soient en position

    // initialisation I2C pour l'écran OLED
    i2c_init();

    while (1) {
        // étape 1 : hanches à gauche
        ledc_set_duty(LEDC_MODE, 0, angle_to_duty(60));
        ledc_update_duty(LEDC_MODE, 0);
        ledc_set_duty(LEDC_MODE, 1, angle_to_duty(60));
        ledc_update_duty(LEDC_MODE, 1);
        ledc_set_duty(LEDC_MODE, 2, angle_to_duty(110));
        ledc_update_duty(LEDC_MODE, 2);
        ledc_set_duty(LEDC_MODE, 3, angle_to_duty(110));
        ledc_update_duty(LEDC_MODE, 3);
        vTaskDelay(pdMS_TO_TICKS(1000));

        // étape 2 : hanches à droite
        ledc_set_duty(LEDC_MODE, 0, angle_to_duty(110));
        ledc_update_duty(LEDC_MODE, 0);
        ledc_set_duty(LEDC_MODE, 1, angle_to_duty(110));
        ledc_update_duty(LEDC_MODE, 1);
        ledc_set_duty(LEDC_MODE, 2, angle_to_duty(60));
        ledc_update_duty(LEDC_MODE, 2);
        ledc_set_duty(LEDC_MODE, 3, angle_to_duty(60));
        ledc_update_duty(LEDC_MODE, 3);
        vTaskDelay(pdMS_TO_TICKS(1000));

        // étape 3 : jambes en haut
        ledc_set_duty(LEDC_MODE, 4, angle_to_duty(50));
        ledc_update_duty(LEDC_MODE, 4);
        ledc_set_duty(LEDC_MODE, 5, angle_to_duty(50));
        ledc_update_duty(LEDC_MODE, 5);
        ledc_set_duty(LEDC_MODE, 6, angle_to_duty(50));
        ledc_update_duty(LEDC_MODE, 6);
        ledc_set_duty(LEDC_MODE, 7, angle_to_duty(50));
        ledc_update_duty(LEDC_MODE, 7);
        vTaskDelay(pdMS_TO_TICKS(1000));

        // étape 4 : jambes en bas
        ledc_set_duty(LEDC_MODE, 4, angle_to_duty(150));
        ledc_update_duty(LEDC_MODE, 4);
        ledc_set_duty(LEDC_MODE, 5, angle_to_duty(150));
        ledc_update_duty(LEDC_MODE, 5);
        ledc_set_duty(LEDC_MODE, 6, angle_to_duty(150));
        ledc_update_duty(LEDC_MODE, 6);
        ledc_set_duty(LEDC_MODE, 7, angle_to_duty(150));
        ledc_update_duty(LEDC_MODE, 7);
        vTaskDelay(pdMS_TO_TICKS(1000));

        // étape 5 : retour position neutre
        ledc_set_duty(LEDC_MODE, 0, angle_to_duty(servo_start_angles[0]));
        ledc_update_duty(LEDC_MODE, 0);
        ledc_set_duty(LEDC_MODE, 1, angle_to_duty(servo_start_angles[1]));
        ledc_update_duty(LEDC_MODE, 1);
        ledc_set_duty(LEDC_MODE, 2, angle_to_duty(servo_start_angles[2]));
        ledc_update_duty(LEDC_MODE, 2);
        ledc_set_duty(LEDC_MODE, 3, angle_to_duty(servo_start_angles[3]));
        ledc_update_duty(LEDC_MODE, 3);
        ledc_set_duty(LEDC_MODE, 4, angle_to_duty(servo_start_angles[4]));
        ledc_update_duty(LEDC_MODE, 4);
        ledc_set_duty(LEDC_MODE, 5, angle_to_duty(servo_start_angles[5]));
        ledc_update_duty(LEDC_MODE, 5);
        ledc_set_duty(LEDC_MODE, 6, angle_to_duty(servo_start_angles[6]));
        ledc_update_duty(LEDC_MODE, 6);
        ledc_set_duty(LEDC_MODE, 7, angle_to_duty(servo_start_angles[7]));
        ledc_update_duty(LEDC_MODE, 7);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
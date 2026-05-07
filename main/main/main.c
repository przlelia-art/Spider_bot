#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/mcpwm_prelude.h"
#include "driver/i2c.h"
#include "servos.h"

static const char *TAG = "spider_bot";

#define SERVO_MIN_PULSEWIDTH_US 500  // Largeur d'impulsion minimale en microsecondes
#define SERVO_MAX_PULSEWIDTH_US 2500  // Largeur d'impulsion maximale en microsecondes
#define SERVO_MIN_DEGREE -90 // Minimum angle
#define SERVO_MAX_DEGREE 90 // Maximum angle

// on définit les pins des servos moteurs
#define SERVO_0_GPIO 1
#define SERVO_1_GPIO 2
#define SERVO_2_GPIO 4
#define SERVO_3_GPIO 6
#define SERVO_4_GPIO 8
#define SERVO_5_GPIO 10
#define SERVO_6_GPIO 13
#define SERVO_7_GPIO 14

#define SERVO_TIMEBASE_RESOLUTION_HZ 1000000 // précision du timer 1MHz = 1 tick par microseconde)
#define SERVO_TIMEBASE_PERIOD 20000 // période du signal PWM (20000 ticks = 20ms, soit 50Hz)

// on définit les pins de l'I2C
#define I2C_SDA_GPIO 33
#define I2C_SCL_GPIO 35
#define I2C_MASTER_FREQ_HZ 100000

uint32_t example_angle_to_compare(int angle)
{
    return (angle - SERVO_MIN_DEGREE) * (SERVO_MAX_PULSEWIDTH_US - SERVO_MIN_PULSEWIDTH_US) / (SERVO_MAX_DEGREE - SERVO_MIN_DEGREE) + SERVO_MIN_PULSEWIDTH_US; // convertion d'un angle  en durée de pulse en PWM
}

// initialisation de l'écran I2C
static void i2c_init()
{
    int i2c_master_port = I2C_NUM_0; // on définit le port 
    i2c_config_t conf; // création de la config
    conf.mode = I2C_MODE_MASTER; // ESP32 = maître
    conf.sda_io_num = I2C_SDA_GPIO; // on définit le pin SDA(données)
    conf.sda_pullup_en = GPIO_PULLUP_ENABLE; // on stabilise le signal
    conf.scl_io_num = I2C_SCL_GPIO; // on définit le pin SCL(horloge)
    conf.scl_pullup_en = GPIO_PULLUP_ENABLE; // pareil que le SDA
    conf.master.clk_speed = I2C_MASTER_FREQ_HZ; // on définit la vitesse de communication
    i2c_param_config(i2c_master_port, &conf); // on applique la config à l'écran
    i2c_driver_install(i2c_master_port, conf.mode, 0, 0, 0); // on installe le driver I2C, les 0 = pas de buffer(zone de mémoire temporaire)
}

    // création d'un tableau pour pouvoir rappeler plus facilement les pins
    int servo_gpios[8] = {
        SERVO_0_GPIO, SERVO_1_GPIO, SERVO_2_GPIO, SERVO_3_GPIO,
        SERVO_4_GPIO, SERVO_5_GPIO, SERVO_6_GPIO, SERVO_7_GPIO
    };
    mcpwm_cmpr_handle_t comparators[8] = {}; // tableau de 8 comparators(= définit l'angle du servo)
    mcpwm_gen_handle_t generators[8] = {}; // tableau de 8 generators(il envoie le signal PWM sur le pin GPIO du sevo)

void app_main(void)
{
    // création d'un timer pour synchroniser le movement du spider bot
    mcpwm_timer_handle_t timer = NULL; // création de la variable pour stocker le timer null pour le moment
    mcpwm_timer_config_t timer_config = {
        .group_id = 0, // on utilise le groupen MCPWM par défaut
        .clk_src = MCPWM_TIMER_CLK_SRC_PLL_F160M, // source de l'horloge
        .resolution_hz = SERVO_TIMEBASE_RESOLUTION_HZ, // précision d'1MHz
        .period_ticks = SERVO_TIMEBASE_PERIOD, // fréquence standard des servos
        .count_mode = MCPWM_TIMER_COUNT_MODE_UP, // timer qui compte vers le haut 
    };
    ESP_ERROR_CHECK(mcpwm_new_timer(&timer_config, &timer)); // on créer vraiment le timer en utilisant la config et le esp error check vérifie que tout c'est bien passé

    for (int i = 0; i < 8; i++) { // répétition du code pour les 8 servos 
        mcpwm_oper_handle_t oper = NULL;
        mcpwm_operator_config_t operator_config = {
            .group_id = 0,
        };
        ESP_ERROR_CHECK(mcpwm_new_operator(&operator_config, &oper));
        ESP_ERROR_CHECK(mcpwm_operator_connect_timer(oper, timer)); // création de l'operator et on le connecte au timer - lien entre le timer et le servo

        mcpwm_comparator_config_t comparator_config = {
            .flags.update_cmp_on_tez = true,
        };
        ESP_ERROR_CHECK(mcpwm_new_comparator(oper, &comparator_config, &comparators[i])); //création du comparator pour le servo, c'est celui qui va définir l'angle en comparant la valeur du timer avec la durée de pulse souhaitée

        mcpwm_generator_config_t generator_config = {
            .gen_gpio_num = servo_gpios[i],
        };
        ESP_ERROR_CHECK(mcpwm_new_generator(oper, &generator_config, &generators[i])); // on créer le genrator sur le bon pin GPIO, c'est lui qui envoie physiquement le signal au servo

        ESP_ERROR_CHECK(mcpwm_generator_set_action_on_timer_event(generators[i], MCPWM_GEN_TIMER_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, MCPWM_TIMER_EVENT_EMPTY, MCPWM_GEN_ACTION_HIGH))); // le signal est HIGH quand le timer repart de zéro
        ESP_ERROR_CHECK(mcpwm_generator_set_action_on_compare_event(generators[i], MCPWM_GEN_COMPARE_EVENT_ACTION(MCPWM_TIMER_DIRECTION_UP, comparators[i], MCPWM_GEN_ACTION_LOW))); // le signal est LOW quand le timer atteint la valeur du comparator
    
    }

    // faire en sorte que le timer démarre 
    ESP_LOGI(TAG, "Enable and start timer"); // message de log pour dire que le timer va démarrer 
    ESP_ERROR_CHECK(mcpwm_timer_enable(timer)); // on active le timer 
    ESP_ERROR_CHECK(mcpwm_timer_start_stop(timer, MCPWM_TIMER_START_NO_STOP)); // on démarre le timer le MCPWM_TIMER_START_NO_STOP signifie qu'il tourne en continu sans jamais s'arrêter

    // 2. Initialiser l'I2C pour l'écran
    i2c_init();

    // 3. Faire bouger les servos
    // test - faire bouger le servo 0
    while (1) {
        set_servo_angle(0, -45);
        vTaskDelay(pdMS_TO_TICKS(1000));
        set_servo_angle(0, 45);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

}

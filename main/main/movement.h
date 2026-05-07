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
    int      angles[4];    // angle de chacun des 4 servos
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


//Avancer tout droit 

void step_forward(unsigned int step) {
  move_speed = leg_move_speed;
  while (step-- > 0) {
    if (sst.site_now[2][1] == y_start) {
      // leg 2&1 move
      set_site(2, x_default + x_offset, y_start, z_up);
      wait_all_reach();
      set_site(2, x_default + x_offset, y_start + 2 * y_step, z_up);
      wait_all_reach();
      set_site(2, x_default + x_offset, y_start + 2 * y_step, z_default);
      wait_all_reach();

      move_speed = body_move_speed;

      set_site(0, x_default + x_offset, y_start, z_default);
      set_site(1, x_default + x_offset, y_start + 2 * y_step, z_default);
      set_site(2, x_default - x_offset, y_start + y_step, z_default);
      set_site(3, x_default - x_offset, y_start + y_step, z_default);
      wait_all_reach();

      move_speed = leg_move_speed;

      set_site(1, x_default + x_offset, y_start + 2 * y_step, z_up);
      wait_all_reach();
      set_site(1, x_default + x_offset, y_start, z_up);
      wait_all_reach();
      set_site(1, x_default + x_offset, y_start, z_default);
      wait_all_reach();
    } else {
      //      leg 0&3 move
      set_site(0, x_default + x_offset, y_start, z_up);
      wait_all_reach();
      set_site(0, x_default + x_offset, y_start + 2 * y_step, z_up);
      wait_all_reach();
      set_site(0, x_default + x_offset, y_start + 2 * y_step, z_default);
      wait_all_reach();

      move_speed = body_move_speed;

      set_site(0, x_default - x_offset, y_start + y_step, z_default);
      set_site(1, x_default - x_offset, y_start + y_step, z_default);
      set_site(2, x_default + x_offset, y_start, z_default);
      set_site(3, x_default + x_offset, y_start + 2 * y_step, z_default);
      wait_all_reach();

      move_speed = leg_move_speed;

      set_site(3, x_default + x_offset, y_start + 2 * y_step, z_up);
      wait_all_reach();
      set_site(3, x_default + x_offset, y_start, z_up);
      wait_all_reach();
      set_site(3, x_default + x_offset, y_start, z_default);
      wait_all_reach();
    }
  }
}


//Avancer en arrière

void step_back(unsigned int step) {
  move_speed = leg_move_speed;
  while (step-- > 0) {
    if (sst.site_now[3][1] == y_start) {
      // leg 3&0 move
      set_site(3, x_default + x_offset, y_start, z_up);
      wait_all_reach();
      set_site(3, x_default + x_offset, y_start + 2 * y_step, z_up);
      wait_all_reach();
      set_site(3, x_default + x_offset, y_start + 2 * y_step, z_default);
      wait_all_reach();

      move_speed = body_move_speed;

      set_site(0, x_default + x_offset, y_start + 2 * y_step, z_default);
      set_site(1, x_default + x_offset, y_start, z_default);
      set_site(2, x_default - x_offset, y_start + y_step, z_default);
      set_site(3, x_default - x_offset, y_start + y_step, z_default);
      wait_all_reach();

      move_speed = leg_move_speed;

      set_site(0, x_default + x_offset, y_start + 2 * y_step, z_up);
      wait_all_reach();
      set_site(0, x_default + x_offset, y_start, z_up);
      wait_all_reach();
      set_site(0, x_default + x_offset, y_start, z_default);
      wait_all_reach();
    } else {
      // leg 1&2 move
      set_site(1, x_default + x_offset, y_start, z_up);
      wait_all_reach();
      set_site(1, x_default + x_offset, y_start + 2 * y_step, z_up);
      wait_all_reach();
      set_site(1, x_default + x_offset, y_start + 2 * y_step, z_default);
      wait_all_reach();

      move_speed = body_move_speed;

      set_site(0, x_default - x_offset, y_start + y_step, z_default);
      set_site(1, x_default - x_offset, y_start + y_step, z_default);
      set_site(2, x_default + x_offset, y_start + 2 * y_step, z_default);
      set_site(3, x_default + x_offset, y_start, z_default);
      wait_all_reach();

      move_speed = leg_move_speed;

      set_site(2, x_default + x_offset, y_start + 2 * y_step, z_up);
      wait_all_reach();
      set_site(2, x_default + x_offset, y_start, z_up);
      wait_all_reach();
      set_site(2, x_default + x_offset, y_start, z_default);
      wait_all_reach();
    }
  }
}


//Avancer à gauche

void body_left(int i) {
  set_site(0, sst.site_now[0][0] + i, KEEP, KEEP);
  set_site(1, sst.site_now[1][0] + i, KEEP, KEEP);
  set_site(2, sst.site_now[2][0] - i, KEEP, KEEP);
  set_site(3, sst.site_now[3][0] - i, KEEP, KEEP);
  wait_all_reach();
}


//Avancer à droite

void body_right(int i) {
  set_site(0, sst.site_now[0][0] - i, KEEP, KEEP);
  set_site(1, sst.site_now[1][0] - i, KEEP, KEEP);
  set_site(2, sst.site_now[2][0] + i, KEEP, KEEP);
  set_site(3, sst.site_now[3][0] + i, KEEP, KEEP);
  wait_all_reach();
}

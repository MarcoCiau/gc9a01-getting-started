// Carrusel LVGL: rota todos los demos solos (sin touch).
// Pausa de 3 s en cada pantalla.
#include "demos.h"

static const uint32_t DEMO_PAUSE_MS = 3000;

static lv_obj_t *screens[4];
static uint32_t current = 0;

static void rotate_cb(lv_timer_t *t) {
  LV_UNUSED(t);
  current = (current + 1) % 4;
  // auto_del = false: no destruimos la pantalla, la reutilizamos.
  lv_screen_load_anim(screens[current], LV_SCREEN_LOAD_ANIM_MOVE_LEFT, 400, 0,
                      false);
}

lv_obj_t *demo_carousel_create(void) {
  screens[0] = demo_hello_create();
  screens[1] = demo_gauge_create();
  screens[2] = demo_clock_create();
  screens[3] = demo_loader_create();

  lv_timer_create(rotate_cb, DEMO_PAUSE_MS, NULL);
  return screens[0];
}

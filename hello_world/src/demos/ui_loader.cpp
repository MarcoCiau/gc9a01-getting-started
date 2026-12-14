// Micro UI 3 - Pantalla de arranque con spinner y pasos.
// Los pasos son una SIMULACION: cada 1.2 s avanza al siguiente texto.
// En un proyecto real, avanza el paso cuando termine cada tarea (WiFi, sensor...).
#include "demos.h"

static lv_obj_t *spinner;
static lv_obj_t *step_label;
static lv_obj_t *ok_icon;

static const char *STEPS[] = {"Iniciando", "Conectando WiFi", "Leyendo sensor", "Listo"};
static const uint32_t STEP_COUNT = sizeof(STEPS) / sizeof(STEPS[0]);

static void step_cb(lv_timer_t *t) {
  static uint32_t idx = 0;
  idx = (idx + 1) % STEP_COUNT;  // al llegar a "Listo" vuelve a empezar (demo en loop)

  lv_label_set_text(step_label, STEPS[idx]);
  bool done = (idx == STEP_COUNT - 1);
  if (done) {
    lv_obj_add_flag(spinner, LV_OBJ_FLAG_HIDDEN);
    lv_obj_remove_flag(ok_icon, LV_OBJ_FLAG_HIDDEN);
  } else {
    lv_obj_remove_flag(spinner, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(ok_icon, LV_OBJ_FLAG_HIDDEN);
  }
  LV_UNUSED(t);
}

lv_obj_t *demo_loader_create(void) {
  lv_obj_t *screen = lv_obj_create(NULL);
  lv_obj_set_style_bg_color(screen, lv_color_black(), 0);
  lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

  spinner = lv_spinner_create(screen);
  lv_spinner_set_anim_params(spinner, 1200, 90);
  lv_obj_set_size(spinner, 140, 140);
  lv_obj_align(spinner, LV_ALIGN_CENTER, 0, -18);
  lv_obj_set_style_arc_width(spinner, 10, LV_PART_MAIN);
  lv_obj_set_style_arc_width(spinner, 10, LV_PART_INDICATOR);
  lv_obj_set_style_arc_color(spinner, lv_color_hex(0x1F2937), LV_PART_MAIN);
  lv_obj_set_style_arc_color(spinner, lv_color_hex(0xA78BFA), LV_PART_INDICATOR);

  ok_icon = lv_label_create(screen);
  lv_label_set_text(ok_icon, LV_SYMBOL_OK);
  lv_obj_set_style_text_font(ok_icon, &lv_font_montserrat_48, 0);
  lv_obj_set_style_text_color(ok_icon, lv_color_hex(0x34D399), 0);
  lv_obj_align(ok_icon, LV_ALIGN_CENTER, 0, -18);
  lv_obj_add_flag(ok_icon, LV_OBJ_FLAG_HIDDEN);

  step_label = lv_label_create(screen);
  lv_obj_set_style_text_font(step_label, &lv_font_montserrat_20, 0);
  lv_obj_set_style_text_color(step_label, lv_color_white(), 0);
  lv_label_set_text(step_label, STEPS[0]);
  lv_obj_align(step_label, LV_ALIGN_CENTER, 0, 72);

  lv_timer_create(step_cb, 1200, NULL);
  return screen;
}

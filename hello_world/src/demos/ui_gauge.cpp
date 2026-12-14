// Micro UI 1 - Medidor circular (lv_arc) para pantalla sin touch.
// El valor es SIMULADO con una senoide. Cambia update_cb() por tu sensor real.
#include <math.h>
#include <Arduino.h>
#include "demos.h"

#define GAUGE_MIN 0
#define GAUGE_MAX 50

static lv_obj_t *arc;
static lv_obj_t *value_label;

static lv_color_t color_for(int v) {
  if (v < 20) return lv_color_hex(0x38BDF8);  // frio: azul
  if (v < 35) return lv_color_hex(0x34D399);  // normal: verde
  return lv_color_hex(0xF97316);              // caliente: naranja
}

static void update_cb(lv_timer_t *t) {
  LV_UNUSED(t);
  // Valor simulado: oscila entre ~5 y ~45.
  int v = 25 + (int)(20.0f * sinf(millis() / 2500.0f));

  lv_arc_set_value(arc, v);
  lv_obj_set_style_arc_color(arc, color_for(v), LV_PART_INDICATOR);
  lv_label_set_text_fmt(value_label, "%d", v);
}

lv_obj_t *demo_gauge_create(void) {
  lv_obj_t *screen = lv_obj_create(NULL);
  lv_obj_set_style_bg_color(screen, lv_color_black(), 0);
  lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

  // Arco: 270 grados de barrido, abierto abajo.
  arc = lv_arc_create(screen);
  lv_obj_set_size(arc, 220, 220);
  lv_obj_center(arc);
  lv_arc_set_rotation(arc, 135);
  lv_arc_set_bg_angles(arc, 0, 270);
  lv_arc_set_range(arc, GAUGE_MIN, GAUGE_MAX);
  lv_arc_set_value(arc, GAUGE_MIN);

  lv_obj_set_style_arc_width(arc, 16, LV_PART_MAIN);
  lv_obj_set_style_arc_width(arc, 16, LV_PART_INDICATOR);
  lv_obj_set_style_arc_color(arc, lv_color_hex(0x1F2937), LV_PART_MAIN);
  lv_obj_set_style_arc_rounded(arc, true, LV_PART_INDICATOR);

  // Sin touch: quitamos la perilla y que no sea clickeable.
  lv_obj_remove_style(arc, NULL, LV_PART_KNOB);
  lv_obj_remove_flag(arc, LV_OBJ_FLAG_CLICKABLE);

  // Valor grande en el centro.
  value_label = lv_label_create(screen);
  lv_obj_set_style_text_font(value_label, &lv_font_montserrat_48, 0);
  lv_obj_set_style_text_color(value_label, lv_color_white(), 0);
  lv_label_set_text(value_label, "--");
  lv_obj_align(value_label, LV_ALIGN_CENTER, 0, -8);

  // Etiqueta: nombre arriba del valor y unidad abajo.
  lv_obj_t *title = lv_label_create(screen);
  lv_obj_set_style_text_font(title, &lv_font_montserrat_14, 0);
  lv_obj_set_style_text_color(title, lv_color_hex(0x9CA3AF), 0);
  lv_label_set_text(title, "TEMP");
  lv_obj_align(title, LV_ALIGN_CENTER, 0, -52);

  lv_obj_t *unit = lv_label_create(screen);
  lv_obj_set_style_text_font(unit, &lv_font_montserrat_20, 0);
  lv_obj_set_style_text_color(unit, lv_color_hex(0x9CA3AF), 0);
  lv_label_set_text(unit, "C");
  lv_obj_align(unit, LV_ALIGN_CENTER, 0, 38);

  lv_timer_create(update_cb, 100, NULL);
  update_cb(NULL);
  return screen;
}

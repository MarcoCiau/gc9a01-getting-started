// Micro UI 2 - Reloj con anillo de segundos.
// NO usa WiFi ni RTC: arranca en una hora fija y cuenta con millis().
// Cuando lo necesites real, reemplaza now_seconds() por NTP o un RTC.
#include <Arduino.h>
#include "demos.h"

static lv_obj_t *ring;
static lv_obj_t *time_label;
static lv_obj_t *sec_label;

// Hora de arranque del demo: 10:08:30
static const uint32_t START_SECONDS = 10UL * 3600 + 8 * 60 + 30;

static void update_cb(lv_timer_t *t) {
  LV_UNUSED(t);
  uint32_t ms = millis();
  uint32_t total = (START_SECONDS + ms / 1000) % 86400UL;
  uint32_t h = total / 3600;
  uint32_t m = (total / 60) % 60;
  uint32_t s = total % 60;

  // El anillo avanza con milisegundos para que se vea fluido.
  lv_arc_set_value(ring, (int32_t)(s * 1000 + (ms % 1000)));
  lv_label_set_text_fmt(time_label, "%02u:%02u", (unsigned)h, (unsigned)m);
  lv_label_set_text_fmt(sec_label, "%02u", (unsigned)s);
}

lv_obj_t *demo_clock_create(void) {
  lv_obj_t *screen = lv_obj_create(NULL);
  lv_obj_set_style_bg_color(screen, lv_color_black(), 0);
  lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

  ring = lv_arc_create(screen);
  lv_obj_set_size(ring, 226, 226);
  lv_obj_center(ring);
  lv_arc_set_rotation(ring, 270);  // 0 segundos arriba
  lv_arc_set_bg_angles(ring, 0, 360);
  lv_arc_set_range(ring, 0, 60000);
  lv_arc_set_value(ring, 0);
  lv_obj_set_style_arc_width(ring, 8, LV_PART_MAIN);
  lv_obj_set_style_arc_width(ring, 8, LV_PART_INDICATOR);
  lv_obj_set_style_arc_color(ring, lv_color_hex(0x1F2937), LV_PART_MAIN);
  lv_obj_set_style_arc_color(ring, lv_color_hex(0x22D3EE), LV_PART_INDICATOR);
  lv_obj_remove_style(ring, NULL, LV_PART_KNOB);
  lv_obj_remove_flag(ring, LV_OBJ_FLAG_CLICKABLE);

  time_label = lv_label_create(screen);
  lv_obj_set_style_text_font(time_label, &lv_font_montserrat_48, 0);
  lv_obj_set_style_text_color(time_label, lv_color_white(), 0);
  lv_obj_align(time_label, LV_ALIGN_CENTER, 0, -10);

  sec_label = lv_label_create(screen);
  lv_obj_set_style_text_font(sec_label, &lv_font_montserrat_24, 0);
  lv_obj_set_style_text_color(sec_label, lv_color_hex(0x22D3EE), 0);
  lv_obj_align(sec_label, LV_ALIGN_CENTER, 0, 40);

  lv_timer_create(update_cb, 50, NULL);
  update_cb(NULL);
  return screen;
}

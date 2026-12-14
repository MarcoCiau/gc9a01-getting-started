// Paso 2 - Hello World con LVGL en pantalla redonda.
#include "demos.h"

lv_obj_t *demo_hello_create(void) {
  lv_obj_t *screen = lv_obj_create(NULL);
  lv_obj_set_style_bg_color(screen, lv_color_black(), 0);
  lv_obj_remove_flag(screen, LV_OBJ_FLAG_SCROLLABLE);

  lv_obj_t *label = lv_label_create(screen);
  lv_label_set_text(label, "Hello :D");
  lv_obj_set_style_text_color(label, lv_color_white(), 0);
  lv_obj_set_style_text_font(label, &lv_font_montserrat_36, 0);
  lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

  return screen;
}

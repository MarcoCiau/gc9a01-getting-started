// GC9A01 + ESP32: un solo firmware.
// Activa SOLO un modo (1 = activo, 0 = apagado) y vuelve a subir:
//   TFT_TEST=1, LVGL_DEMOS=0  -> prueba de pantalla SIN LVGL
//   TFT_TEST=0, LVGL_DEMOS=1  -> Hello + gauge + clock + loader (3 s cada una)
#include <Arduino.h>

// ---- Cambia esto ----
#define APP_MODE_TFT_TEST 0
#define APP_MODE_LVGL_DEMOS 1
// ---------------------

#if (APP_MODE_TFT_TEST + APP_MODE_LVGL_DEMOS) != 1
#error "Activa exactamente un modo: uno en 1 y el otro en 0"
#endif

#if APP_MODE_TFT_TEST

#include "tft_test.h"

void setup() { tft_test_setup(); }
void loop() { tft_test_loop(); }

#else  // APP_MODE_LVGL_DEMOS

#include <lvgl.h>
#include <TFT_eSPI.h>
#include "demos/demos.h"

#define DISP_HOR_RES 240
#define DISP_VER_RES 240

// Buffer parcial: 1/10 de pantalla en RGB565 (~11.5 KB).
// LVGL dibuja seccion por seccion y llama a flush por cada una.
#define BYTES_PER_PIXEL (LV_COLOR_FORMAT_GET_SIZE(LV_COLOR_FORMAT_RGB565))
static uint8_t draw_buf[DISP_HOR_RES * DISP_VER_RES / 10 * BYTES_PER_PIXEL];

static TFT_eSPI tft = TFT_eSPI(DISP_HOR_RES, DISP_VER_RES);

static uint32_t my_get_millis(void) { return millis(); }

static void my_disp_flush(lv_display_t *disp, const lv_area_t *area,
                          uint8_t *px_map) {
  uint32_t w = (area->x2 - area->x1 + 1);
  uint32_t h = (area->y2 - area->y1 + 1);

  tft.startWrite();
  tft.setAddrWindow(area->x1, area->y1, w, h);
  // true = intercambiar bytes (LVGL RGB565 LE -> pantalla BE)
  tft.pushColors((uint16_t *)px_map, w * h, true);
  tft.endWrite();

  lv_display_flush_ready(disp);
}

void setup() {
  Serial.begin(115200);
  Serial.println("APP_MODE = LVGL_DEMOS (carrusel 3 s)");
  Serial.printf("LVGL v%d.%d.%d\n", lv_version_major(), lv_version_minor(),
                lv_version_patch());

  tft.begin();
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);

  lv_init();
  lv_tick_set_cb(my_get_millis);

  lv_display_t *display = lv_display_create(DISP_HOR_RES, DISP_VER_RES);
  lv_display_set_buffers(display, draw_buf, NULL, sizeof(draw_buf),
                         LV_DISPLAY_RENDER_MODE_PARTIAL);
  lv_display_set_flush_cb(display, my_disp_flush);

  // Sin touch: no se crea ningun lv_indev.
  lv_screen_load(demo_carousel_create());
  Serial.println("Setup done");
}

void loop() {
  lv_timer_handler();
  delay(5);
}

#endif

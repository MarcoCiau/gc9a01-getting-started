// Prueba de pantalla SIN LVGL.
// Si esto funciona, el cableado y la config de TFT_eSPI estan bien.
// Si no funciona, el problema NO es LVGL.
#include "tft_test.h"

#include <Arduino.h>
#include <TFT_eSPI.h>

static TFT_eSPI tft = TFT_eSPI();

static const int CX = 120;
static const int CY = 120;

static void show_color(uint16_t color, const char *name) {
  tft.fillScreen(color);
  tft.setTextColor(TFT_WHITE, color);
  tft.drawCentreString(name, CX, CY - 12, 4);
  Serial.println(name);
  delay(900);
}

void tft_test_setup(void) {
  Serial.begin(115200);
  Serial.println("APP_MODE = TFT_TEST (sin LVGL)");

  tft.init();
  tft.setRotation(0);

  // 1) Orden de colores: tienes que VER rojo, verde y azul en ese orden.
  show_color(TFT_RED, "ROJO");
  show_color(TFT_GREEN, "VERDE");
  show_color(TFT_BLUE, "AZUL");

  // 2) Circulo en el borde: confirma 240x240 y el centro.
  tft.fillScreen(TFT_BLACK);
  tft.drawCircle(CX, CY, 119, TFT_WHITE);
  tft.drawCircle(CX, CY, 118, TFT_WHITE);

  // 3) Texto centrado.
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.drawCentreString("GC9A01", CX, CY - 30, 4);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.drawCentreString("240 x 240", CX, CY + 5, 2);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.drawCentreString("TFT_eSPI OK", CX, CY + 30, 2);
}

void tft_test_loop(void) {
  // Punto girando: si se mueve fluido, el SPI esta sano.
  static uint16_t angle = 0;
  static int px = -1, py = -1;

  if (px >= 0) {
    tft.fillCircle(px, py, 4, TFT_BLACK);
  }
  float rad = angle * DEG_TO_RAD;
  px = CX + (int)(104 * cosf(rad));
  py = CY + (int)(104 * sinf(rad));
  tft.fillCircle(px, py, 4, TFT_ORANGE);

  angle = (angle + 4) % 360;
  delay(15);
}

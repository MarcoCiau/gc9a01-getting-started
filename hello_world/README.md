# GC9A01 + ESP32 + LVGL 9 — código del proyecto

Pantalla redonda GC9A01 de 1.28" (240×240, sin touch) con ESP32 (`esp32doit-devkit-v1`), TFT_eSPI y LVGL 9.5.0.

Un solo entorno PlatformIO. El modo se elige con un `#define` en `src/main.cpp` (no hace falta `pio run -e ...`).

La configuración de TFT_eSPI va en `build_flags`: no necesitas editar `User_Setup.h`.

## Cómo elegir el modo

En `src/main.cpp` (uno en `1`, el otro en `0`):

```cpp
// Prueba SIN LVGL:
#define APP_MODE_TFT_TEST 1
#define APP_MODE_LVGL_DEMOS 0

// Demos CON LVGL:
#define APP_MODE_TFT_TEST 0
#define APP_MODE_LVGL_DEMOS 1
```

| Flags | Qué hace |
| --- | --- |
| `TFT_TEST=1`, `LVGL_DEMOS=0` | Prueba de pantalla **sin LVGL** (rojo/verde/azul, círculo, punto girando) |
| `TFT_TEST=0`, `LVGL_DEMOS=1` | Carrusel LVGL: Hello → gauge → clock → loader, **3 s** en cada una |

Subir:

```bash
pio run -t upload
pio device monitor
```

## Cableado

| Módulo GC9A01 | ESP32 | Flag en `platformio.ini` |
| --- | --- | --- |
| `VCC` | `3V3` | — |
| `GND` | `GND` | — |
| `SCL` | `GPIO 18` | `TFT_SCLK=18` |
| `SDA` | `GPIO 23` | `TFT_MOSI=23` |
| `CS` | `GPIO 15` | `TFT_CS=15` |
| `DC` | `GPIO 2` | `TFT_DC=2` |
| `RST` | `GPIO 4` | `TFT_RST=4` |

`SDA` y `SCL` son la serigrafía del módulo: es SPI, no I2C. El módulo no tiene MISO (`TFT_MISO=-1`). El backlight no se controla por software en este proyecto.

## Estructura

```text
code/
├── platformio.ini
├── include/lv_conf.h
└── src/
    ├── main.cpp              # Cambia APP_MODE aquí
    ├── tft_test.h / .cpp     # Prueba sin LVGL
    └── demos/
        ├── demos.h
        ├── ui_hello.cpp
        ├── ui_gauge.cpp
        ├── ui_clock.cpp
        ├── ui_loader.cpp
        └── ui_carousel.cpp   # Rota los 4 demos cada 3 s
```

## Micro UIs: qué enseña cada una y qué cambiar

| Micro UI | Concepto LVGL | Para datos reales |
| --- | --- | --- |
| `hello` | Label centrado, Montserrat 36 | Cambia el texto |
| `gauge` | `lv_arc` (270°, rotación 135), color por umbral | Reemplaza la senoide en `update_cb()` |
| `clock` | Arco de 360° como anillo, `lv_timer` de 50 ms | Reemplaza la hora fija por NTP o RTC |
| `loader` | `lv_spinner`, texto de pasos, `LV_SYMBOL_OK` | Avanza el paso al terminar cada tarea real |
| `carousel` | Pantallas pre-creadas + `lv_screen_load_anim` cada 3 s | Cambia pantallas o `DEMO_PAUSE_MS` |

## Ideas de siguientes micro UIs (sin implementar)

| Idea | Widget / técnica | Por qué encaja en pantalla redonda sin touch |
| --- | --- | --- |
| Dos arcos concéntricos (p. ej. temperatura + humedad) | Dos `lv_arc` de distinto tamaño | Aprovecha el borde del círculo |
| Alerta con color e icono parpadeante | `lv_anim` + `LV_SYMBOL_WARNING` | Estado que se entiende de un vistazo |
| Aguja tipo brújula / velocímetro | `lv_line` o imagen rotada | Forma natural en un círculo |
| Temporizador / cuenta regresiva | Arco + `lv_timer` | Reutiliza el patrón del reloj |

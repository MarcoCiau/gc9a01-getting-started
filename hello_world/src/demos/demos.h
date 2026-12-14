#pragma once
#include <lvgl.h>

// Cada micro UI expone UNA funcion que crea su pantalla y la devuelve.
// En modo LVGL, main.cpp carga el carrusel (todas, 3 s por pantalla).
//
// Regla para pantalla redonda 240x240: el contenido importante vive dentro del
// cuadrado inscrito (~170x170 px). Las esquinas del cuadrado no existen.

lv_obj_t *demo_hello_create(void);
lv_obj_t *demo_gauge_create(void);
lv_obj_t *demo_clock_create(void);
lv_obj_t *demo_loader_create(void);
lv_obj_t *demo_carousel_create(void);

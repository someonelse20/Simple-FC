#ifndef BMP384_H
#define BMP384_H

#include <pico/stdlib.h>

// Hardware defs
#define BMP_PIN_INT 16
#define BMP_PIN_CS 5

void BMP384_init();
bool BMP384_check_id();

void BMP384_reset();
void BMP384_clear_mem();

void BMP384_set_ODR(uint8_t ODR);
void BMP384_set_scale(uint8_t scale);

void BMP384_int_handler(uint gpio, uint32_t events);

void BMP384_poll();

float *BMP384_get_pressure();
float *BMP384_get_temp();


#endif

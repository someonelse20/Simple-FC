#ifndef BMP384_H
#define BMP384_H

#include <pico/stdlib.h>

// Hardware defs
#define BMP_PIN_INT 16
#define BMP_PIN_CS 5

// Oversampling rate
#define BMP_OSR_1  0x00
#define BMP_OSR_2  0x01
#define BMP_OSR_4  0x02
#define BMP_OSR_8  0x03
#define BMP_OSR_16 0x04
#define BMP_OSR_32 0x05

// Output Data Rates
#define BMP_ODR_200    0x00
#define BMP_ODR_100    0x00
#define BMP_ODR_50     0x00
#define BMP_ODR_25     0x00
#define BMP_ODR_12p5   0x00
#define BMP_ODR_6p25   0x00
#define BMP_ODR_3p1    0x00
#define BMP_ODR_1p5    0x00
#define BMP_ODR_0p78   0x00
#define BMP_ODR_0p39   0x00
#define BMP_ODR_0p2    0x00
#define BMP_ODR_0p1    0x00
#define BMP_ODR_0p05   0x00
#define BMP_ODR_0p02   0x00
#define BMP_ODR_0p01   0x00
#define BMP_ODR_0p006  0x00
#define BMP_ODR_0p003  0x00
#define BMP_ODR_0p0015 0x00

void BMP384_init();
bool BMP384_check_id();

void BMP384_reset();
void BMP384_clear_mem();

void BMP384_set_ODR(uint8_t ODR);
void BMP384_set_scale(uint8_t scale);

void BMP384_int_handler(uint gpio, uint32_t events);

void BMP384_poll();

float BMP384_get_press();
float BMP384_get_temp();


#endif

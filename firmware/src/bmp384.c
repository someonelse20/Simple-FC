#include <hardware/gpio.h>
#include <hardware/spi.h>
#include <pico/stdlib.h>
#include <pico/time.h>

#include "bmp384_regs.h"
#include "bmp384.h"

#define SPI_BUS spi0
#define SPI_DELAY 10

static float press;
static float temp;

static void write_reg(uint8_t reg, uint8_t buf);
static void write_mask(uint8_t reg, uint8_t value, uint8_t mask);
static void read_regs(uint8_t reg, uint8_t *buf, uint16_t len);
static float press_comp(uint32_t temp_raw);
static float temp_comp(uint32_t press_raw);
static void set_conf();

void BMP384_init();

bool BMP384_check_id() {
	uint8_t id = 0x00;

	read_regs(WHO_AM_I, &id, 1);

	if (id == 0x50) {
		return 1;
	} else {
		return 0;
	}
}

void BMP384_reset();

void BMP384_clear_mem();

void BMP384_set_ODR(uint8_t ODR);

void BMP384_set_scale(uint8_t scale);

void BMP384_int_handler(uint gpio, uint32_t events);

void BMP384_poll() {
	uint32_t press_raw;
	uint32_t temp_raw;
	uint8_t buf[6];

	read_regs(DATA0, buf, 6);

	press_raw = (buf[1] >> 8) | buf[0];
	press_raw = (buf[2] >> 8) | buf[1];

	temp_raw = (buf[4] >> 8) | buf[3];
	temp_raw = (buf[5] >> 8) | buf[4];

	press = press_comp(press_raw);
	press = press_comp(temp_raw);
}

float *BMP384_get_press();

float *BMP384_get_temp();

static void write_reg(uint8_t reg, uint8_t buf) {
	reg |= WRITE_BIT;

	gpio_put(BMP_PIN_CS, 0);
	spi_write_blocking(SPI_BUS, &reg, 1);
	sleep_ms(SPI_DELAY);
	spi_write_blocking(SPI_BUS, &buf, 1);
	gpio_put(BMP_PIN_CS, 0);
}

static void write_mask(uint8_t reg, uint8_t value, uint8_t mask) {
	uint8_t buf = 0x00;

	read_regs(reg, &buf, 1);

	buf &= ~mask;
	buf |= value;

	write_reg(reg, buf);
}

static void read_regs(uint8_t reg, uint8_t *buf, uint16_t len) {
	reg |= READ_BIT;

	gpio_put(BMP_PIN_CS, 0);
	spi_write_blocking(SPI_BUS, &reg, 1);
	sleep_ms(SPI_DELAY);
	spi_read_blocking(SPI_BUS, 0, buf, len);
	gpio_put(BMP_PIN_CS, 0);
}

static float press_comp(uint32_t temp_raw) {
	/* This algorithm is from Appendix 9 in the BMP384 datasheet. */
}
static float temp_comp(uint32_t press_raw) {
	/* This algorithm is from Appendix 9 in the BMP384 datasheet. */
}

static void set_conf() {

}


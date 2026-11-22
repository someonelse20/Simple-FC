#include <hardware/gpio.h>
#include <hardware/spi.h>
#include <pico/stdlib.h>

#include "mmc5983ma_regs.h"
#include "mmc5983ma.h"

#define SPI_BUS spi0
#define SPI_DELAY 10

static float mag[3];

static void write_reg(uint8_t reg, uint8_t buf);
static void write_mask(uint8_t reg, uint8_t value, uint8_t mask);
static void read_regs(uint8_t reg, uint8_t *buf, uint16_t len);
static void set_conf();

void MMC5983MA_init() {
	gpio_init(MMC_PIN_CS);
	gpio_init(MMC_PIN_INT);

	gpio_set_irq_enabled_with_callback(MMC_PIN_INT, GPIO_IRQ_EDGE_RISE, true, MMC5983MA_int_handler);

	if (!MMC5983MA_check_id()) {
		return;
	}

	MMC5983MA_reset();

	set_conf();
}

bool MMC5983MA_check_id() {
	uint8_t id = 0x00;

	read_regs(WHO_AM_I, &id, 1);

	if (id == 0x30) {
		return 1;
	} else {
		return 0;
	}
}

void MMC5983MA_reset() {
	// uint8_t buf = 0x05;
	uint8_t buf = 0b10000000; // Triggers SW reset.

	// Trigger SW reset
	write_reg(CTRL1, buf);

	// Wait for device to boot
	sleep_ms(15); // Datasheet specifies 10ms to boot, using 15ms for good measure

	// Perform reset operation
	buf = 0b00010000;

	write_reg(CTRL0, buf);

	sleep_ms(1); // Reset operation takes 500ns;
}

void MMC5983MA_set_BW(uint8_t BW) {
	write_mask(CTRL1, BW, 0b11111100);
}

void MMC5983MA_set_ODR(uint8_t ODR) {
	// If ODR is 200 Hz, BW must also be 200 Hz per datasheet
	if (ODR == MMC_ODR_0200)
		MMC5983MA_set_BW(MMC_BW_200);

	// If ODR is 1000 Hz, BW must be 800 Hz per datasheet
	if (ODR == MMC_ODR_0200)
		MMC5983MA_set_BW(MMC_BW_800);

	write_mask(CTRL2, ODR, 0b11111000);
}

void MMC5983MA_int_handler(uint gpio, uint32_t events) {
	if (events != GPIO_IRQ_EDGE_RISE)
		return;

	if (gpio == MMC_PIN_INT) {
		MMC5983MA_poll();
	}
}

void MMC5983MA_poll() {
	uint8_t buf[2];

	for (int i = 0; i < 3; i++) {
		read_regs(DATA_INIT, buf, 2);

		mag[i] = (buf[1] >> 8) | buf[0];
	}
}

float *LSM6DSM_get_gyro() {
	return mag;
}

static void write_reg(uint8_t reg, uint8_t buf) {
	reg |= WRITE_BIT;

	gpio_put(MMC_PIN_CS, 0);
	spi_write_blocking(SPI_BUS, &reg, 1);
	sleep_ms(SPI_DELAY);
	spi_write_blocking(SPI_BUS, &buf, 1);
	gpio_put(MMC_PIN_CS, 0);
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

	gpio_put(MMC_PIN_CS, 0);
	spi_write_blocking(SPI_BUS, &reg, 1);
	sleep_ms(SPI_DELAY);
	spi_read_blocking(SPI_BUS, 0, buf, len);
	gpio_put(MMC_PIN_CS, 0);
}

static void set_conf() {
	// Enable IRQ and auto set/reset
	write_reg(CTRL0, 0b00100100);

	// Set ODR to 1000Hz
	MMC5983MA_set_ODR(MMC_ODR_1000);

	// Enable continuous mode
	write_mask(CTRL2, 1, 0b11110111);

	/* TODO:  See if periodic set helps */

	// Set periodic set to every 2000 measurements
	write_mask(CTRL2, 0b111, 0b10001111);

	// Enable periodic set
	write_mask(CTRL2, 1, 0b01111111);
}


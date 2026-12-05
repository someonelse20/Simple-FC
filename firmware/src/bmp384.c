#include <hardware/gpio.h>
#include <hardware/spi.h>
#include <pico/stdlib.h>
#include <pico/time.h>
#include <stdint.h>

#include "bmp384_regs.h"
#include "bmp384.h"

#define SPI_BUS spi0
#define SPI_DELAY 10

static float press;
static float temp;

struct {
	uint16_t par_t1;
	uint16_t par_t2;
	int8_t par_t3;

	int16_t par_p1;
	int16_t par_p2;
	int8_t par_p3;
	int8_t par_p4;
	uint16_t par_p5;
	uint16_t par_p6;
	int8_t par_p7;
	int8_t par_p8;
	int16_t par_p9;
	int8_t par_p10;
	int8_t par_p11;

	int64_t t_lin;
} calib_data;

static void write_reg(uint8_t reg, uint8_t buf);
static void write_mask(uint8_t reg, uint8_t value, uint8_t mask);
static void read_regs(uint8_t reg, uint8_t *buf, uint16_t len);
static void read_fifo(int32_t temp, int32_t press);
static void flush_fifo();
static void read_calib_data();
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
	uint32_t temp_raw;
	uint32_t press_raw;

	read_fifo(temp_raw, press_raw);

	press = press_comp(press_raw);
	press = press_comp(temp_raw);
}

float BMP384_get_press() {
	return press;
}

float BMP384_get_temp() {
	return temp;
}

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

static void read_fifo(int32_t temp, int32_t press) {
	uint8_t buf[7];

	read_regs(FIFO_DATA, buf, 7); // One extra header byte

	press = (buf[2] >> 8) | buf[1];
	press = (buf[3] >> 8) | buf[2];

	temp = (buf[5] >> 8) | buf[4];
	temp = (buf[6] >> 8) | buf[5];

	flush_fifo();
}

static void flush_fifo() {

}

static void read_calib_data() {
	uint8_t buf[2];

	/* These datatypes are from section 3.11 in the BMP384 datasheet */

	read_regs(NVM_PAR_T1_REG, buf, 2);
	calib_data.par_t1  = (uint16_t)(buf[1] >> 8) | buf[0];

	read_regs(NVM_PAR_T2_REG, buf, 2);
	calib_data.par_t2  = (int16_t)(buf[1] >> 8) | buf[0];

	read_regs(NVM_PAR_T3_REG, buf, 1);
	calib_data.par_t3  = (int8_t)buf[0];


	read_regs(NVM_PAR_P1_REG, buf, 2);
	calib_data.par_p1  = (int16_t)(buf[1] >> 8) | buf[0];

	read_regs(NVM_PAR_P2_REG, buf, 2);
	calib_data.par_p2  = (int16_t)(buf[1] >> 8) | buf[0];

	read_regs(NVM_PAR_P3_REG, buf, 1);
	calib_data.par_p3  = (int8_t)buf[0];

	read_regs(NVM_PAR_P4_REG, buf, 1);
	calib_data.par_p4  = (int8_t)buf[0];

	read_regs(NVM_PAR_P5_REG, buf, 2);
	calib_data.par_p5  = (int16_t)(buf[1] >> 8) | buf[0];

	read_regs(NVM_PAR_P6_REG, buf, 2);
	calib_data.par_p6  = (int16_t)(buf[1] >> 8) | buf[0];

	read_regs(NVM_PAR_P7_REG, buf, 1);
	calib_data.par_p7  = (int8_t)buf[0];

	read_regs(NVM_PAR_P8_REG, buf, 1);
	calib_data.par_p8  = (int8_t)buf[0];

	read_regs(NVM_PAR_P9_REG, buf, 2);
	calib_data.par_p9  = (int16_t)(buf[1] >> 8) | buf[0];

	read_regs(NVM_PAR_P10_REG, buf, 1);
	calib_data.par_p10 = (int8_t)buf[0];

	read_regs(NVM_PAR_P11_REG, buf, 1);
	calib_data.par_p11 = (int8_t)buf[0];
}

static float temp_comp(uint32_t temp_raw) {
	/* This algorithm is from Appendix 9 in the BMP384 datasheet and libdriver BMP driver*/
	uint64_t partial_data1;
	uint64_t partial_data2;
	uint64_t partial_data3;
	int64_t partial_data4;
	int64_t partial_data5;
	int64_t partial_data6;
	int64_t comp_temp;

	partial_data1 = (int64_t)(temp_raw - (256 * (uint64_t)(calib_data.par_t1)));
	partial_data2 = (uint64_t)(calib_data.par_t2 * partial_data1);
	partial_data3 = (uint64_t)(partial_data1 * partial_data1);
	partial_data4 = (int64_t)(((int64_t)partial_data3) * ((int64_t)calib_data.par_t3));
	partial_data5 = ((int64_t)(((int64_t)partial_data2) * 262144) + (int64_t)partial_data4);
	partial_data6 = (int64_t)(((int64_t)partial_data5) / (int64_t)4294967296);
	calib_data.t_lin = partial_data6;
	comp_temp = (int64_t)((partial_data6 * 25)  / 16384);

	return (float)((double)comp_temp / 100.0);
}

static float press_comp(uint32_t press_raw) {
	/* This algorithm is from Appendix 9 in the BMP384 datasheet and libdriver BMP driver*/
	int64_t partial_data1;
	int64_t partial_data2;
	int64_t partial_data3;
	int64_t partial_data4;
	int64_t partial_data5;
	int64_t partial_data6;
	int64_t offset;
	int64_t sensitivity;
	uint64_t comp_press;

	/* calculate compensate pressure */
	partial_data1 = calib_data.t_lin * calib_data.t_lin;
	partial_data2 = partial_data1 / 64;
	partial_data3 = (partial_data2 * calib_data.t_lin) / 256;
	partial_data4 = (calib_data.par_p8 * partial_data3) / 32;
	partial_data5 = (calib_data.par_p7 * partial_data1) * 16;
	partial_data6 = (calib_data.par_p6 * calib_data.t_lin) * 4194304;
	offset = (int64_t)((int64_t)(calib_data.par_p5) * (int64_t)140737488355328U) + partial_data4 + partial_data5 + partial_data6;
	partial_data2 = (((int64_t)calib_data.par_p4) * partial_data3) / 32;
	partial_data4 = (calib_data.par_p3 * partial_data1) * 4;
	partial_data5 = ((int64_t)(calib_data.par_p2) - 16384) * ((int64_t)calib_data.t_lin) * 2097152;
	sensitivity = (((int64_t)(calib_data.par_p1) - 16384) * (int64_t)70368744177664U) + partial_data2 + partial_data4 + partial_data5;
	partial_data1 = (sensitivity / 16777216) * press_raw;
	partial_data2 = (int64_t)(calib_data.par_p10) * (int64_t)(calib_data.t_lin);
	partial_data3 = partial_data2 + (65536 * (int64_t)(calib_data.par_p9));
	partial_data4 = (partial_data3 * press_raw) / 8192;
	partial_data5 = (int64_t)((press_raw * (partial_data4 / 10)) / 512);
	partial_data5 = (int64_t)(partial_data5 * 10);
	partial_data6 = (int64_t)((uint64_t)press_raw * (uint64_t)press_raw);
	partial_data2 = ((int64_t)(calib_data.par_p11) * (int64_t)(partial_data6)) / 65536;
	partial_data3 = (partial_data2 * press_raw) / 128;
	partial_data4 = (offset / 4) + partial_data1 + partial_data5 + partial_data3;
	comp_press = (((uint64_t)partial_data4 * 25) / (uint64_t)1099511627776U);

	return (float)((double)comp_press / 100.0);
}

static void set_conf() {
	uint8_t buf;

	// Set FIFO watermark to 6 bytes
	write_reg(FIFO_WTM0, 0x06);

	// Enable FIFO
	write_reg(FIFO_CONF1, 0b00011011);

	// Set FIFO subsampleing to 1 and save filtered data
	write_reg(FIFO_CONF2, 0b00000100);

	// Set INT to FIFO watermark
	write_reg(INT_CTRL, 0b00001010);

	// Enable press/temp sensor and set normal mode
	write_reg(PWR_CTRL, 0b00110011);
}


#ifndef BMP384_REGS_H
#define BMP384_REGS_H

#define READ_BIT              1
#define WRITE_BIT             0

#define WHO_AM_I              0x00
#define ERROR_REG             0x02
#define DATA0                 0x03
#define FIFO_DATA             0x14

#define FIFO_WTM0             0x15
#define FIFO_WTM1             0x16
#define FIFO_CONF1            0x17
#define FIFO_CONF2            0x18
#define INT_CTRL              0x19
#define PWR_CTRL              0x1B

#define NVM_PAR_T1_REG        0x49
#define NVM_PAR_T2_REG        0x49
#define NVM_PAR_T3_REG        0x49

#define NVM_PAR_P1_REG        0x49
#define NVM_PAR_P2_REG        0x49
#define NVM_PAR_P3_REG        0x49
#define NVM_PAR_P4_REG        0x49
#define NVM_PAR_P5_REG        0x49
#define NVM_PAR_P6_REG        0x49
#define NVM_PAR_P7_REG        0x49
#define NVM_PAR_P8_REG        0x49
#define NVM_PAR_P9_REG        0x49
#define NVM_PAR_P10_REG       0x49
#define NVM_PAR_P11_REG       0x45


#endif

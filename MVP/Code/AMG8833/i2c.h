/* i2c.h */

#ifndef I2C_H
#define I2C_H

#include <stdint.h>
#include <avr/io.h>

#define I2C_WRITE           0
#define I2C_READ            1

#define I2C_TIMEOUT 2000U

typedef enum {
    I2C_OK = 0,
    I2C_ERROR_START,
    I2C_ERROR_ADDR_NACK,
    I2C_ERROR_DATA_NACK,
    I2C_ERROR_ARBITRATION,
    I2C_ERROR_TIMEOUT
} i2c_status_t;

typedef enum 
{
    BUS_IDLE = 0,
    BUS_START,
    BUS_SLA,
    BUS_DATA,
    BUS_STOP
}i2c_bus_status;

void i2c_init();

i2c_status_t i2c_start();

void i2c_stop(void);

i2c_status_t i2c_write(uint8_t data);

i2c_status_t i2c_read_ack(uint8_t *data);

i2c_status_t i2c_read_nack(uint8_t *data);

i2c_status_t i2c_write_register(
    uint8_t address,
    uint8_t reg,
    uint8_t data
);

i2c_status_t i2c_read_register(
    uint8_t address,
    uint8_t reg,
    uint8_t *data
);

i2c_status_t i2c_write_register(
    uint8_t address,
    uint8_t reg,
    uint8_t data);

i2c_status_t i2c_read_burst(
    uint8_t address,
    uint8_t reg,
    uint8_t *data,
    uint8_t length);

#endif

/*
 * i2c.c - I2C (TWI) Master Implementation
 */

#include "i2c.h"
#include "../lib/bit_math.h"
#include <avr/io.h>
#include <util/twi.h> /* for TWI status codes */

void I2C_Init(u32 clockSpeed) {
    /* Set SCL frequency: TWBR = ((F_CPU/clockSpeed) - 16) / 2 */
    u32 twbr = ((F_CPU / clockSpeed) - 16) / 2;
    if (twbr > 255) twbr = 255;
    TWSR = 0; /* prescaler 1 */
    TWBR = (u8)twbr;
    /* Enable TWI */
    TWCR = (1 << TWEN);
}

void I2C_Start(void) {
    TWCR = (1 << TWSTA) | (1 << TWEN) | (1 << TWINT);
    while (!(TWCR & (1 << TWINT)));
}

void I2C_Stop(void) {
    TWCR = (1 << TWSTO) | (1 << TWEN) | (1 << TWINT);
    while (TWCR & (1 << TWSTO)); /* wait for stop to complete */
}

u8 I2C_WriteByte(u8 data) {
    TWDR = data;
    TWCR = (1 << TWEN) | (1 << TWINT);
    while (!(TWCR & (1 << TWINT)));
    return TWSR & 0xF8;
}

u8 I2C_ReadByte(u8 ack) {
    if (ack)
        TWCR = (1 << TWEN) | (1 << TWINT) | (1 << TWEA);
    else
        TWCR = (1 << TWEN) | (1 << TWINT);
    while (!(TWCR & (1 << TWINT)));
    return TWDR;
}

u8 I2C_GetStatus(void) {
    return (TWSR & 0xF8);
}
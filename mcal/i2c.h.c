/*
 * i2c.h - I2C (TWI) Master Driver
 */

#ifndef I2C_H
#define I2C_H

#include "../lib/std_types.h"

/* ===================== Public API ===================== */
void I2C_Init(u32 clockSpeed); /* Hz, e.g. 100000 */
void I2C_Start(void);
void I2C_Stop(void);
u8 I2C_WriteByte(u8 data);
u8 I2C_ReadByte(u8 ack); /* ack=1 to send ACK, 0 for NACK */
u8 I2C_GetStatus(void);

#endif /* I2C_H */
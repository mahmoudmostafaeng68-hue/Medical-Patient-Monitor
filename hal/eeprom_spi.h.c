/*
 * eeprom_spi.h - 25LC256 SPI EEPROM Driver
 */

#ifndef EEPROM_SPI_H
#define EEPROM_SPI_H

#include "../lib/std_types.h"

/* ===================== Public API ===================== */
void EEPROM_Init(void);
STD_ReturnType EEPROM_WriteByte(u16 address, u8 data);
STD_ReturnType EEPROM_WritePage(u16 address, const u8 *data, u8 length);
u8 EEPROM_ReadByte(u16 address);
void EEPROM_ReadBuffer(u16 address, u8 *buffer, u16 length);
void EEPROM_WriteEnable(void);
void EEPROM_WriteDisable(void);

#endif /* EEPROM_SPI_H */
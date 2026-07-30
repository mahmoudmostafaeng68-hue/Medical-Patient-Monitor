/*
 * eeprom_spi.c - 25LC256 SPI EEPROM Implementation
 */

#include "eeprom_spi.h"
#include "../mcal/spi.h"
#include "../mcal/dio.h"
#include "../lib/bit_math.h"
#include <util/delay.h>

/* ===================== SPI EEPROM Commands ===================== */
#define EEPROM_CMD_WREN   0x06
#define EEPROM_CMD_WRDI   0x04
#define EEPROM_CMD_READ   0x03
#define EEPROM_CMD_WRITE  0x02
#define EEPROM_CMD_RDSR   0x05
#define EEPROM_CMD_WRSR   0x01

/* ===================== Chip Select Pin ===================== */
#define EEPROM_CS_PORT    DIO_PORTB
#define EEPROM_CS_PIN     DIO_PIN4

static void eeprom_select(void) {
    DIO_SetPinValue(EEPROM_CS_PORT, EEPROM_CS_PIN, DIO_LOW);
    _delay_us(1);
}

static void eeprom_deselect(void) {
    DIO_SetPinValue(EEPROM_CS_PORT, EEPROM_CS_PIN, DIO_HIGH);
    _delay_us(1);
}

static u8 eeprom_read_status(void) {
    u8 status;
    eeprom_select();
    SPI_Transceive(EEPROM_CMD_RDSR);
    status = SPI_Transceive(0x00);
    eeprom_deselect();
    return status;
}

static void eeprom_wait_ready(void) {
    while (eeprom_read_status() & 0x01); /* wait for WIP bit */
}

/* ===================== Public API ===================== */
void EEPROM_Init(void) {
    SPI_Init(SPI_MODE0, SPI_CLOCK_DIV16, 0);
    DIO_SetPinDirection(EEPROM_CS_PORT, EEPROM_CS_PIN, DIO_OUTPUT);
    DIO_SetPinValue(EEPROM_CS_PORT, EEPROM_CS_PIN, DIO_HIGH);
}

STD_ReturnType EEPROM_WriteByte(u16 address, u8 data) {
    EEPROM_WriteEnable();
    eeprom_select();
    SPI_Transceive(EEPROM_CMD_WRITE);
    SPI_Transceive((u8)(address >> 8));
    SPI_Transceive((u8)address);
    SPI_Transceive(data);
    eeprom_deselect();
    eeprom_wait_ready();
    return E_OK;
}

STD_ReturnType EEPROM_WritePage(u16 address, const u8 *data, u8 length) {
    if (length > 64) return E_NOK; /* page size 64 bytes */
    EEPROM_WriteEnable();
    eeprom_select();
    SPI_Transceive(EEPROM_CMD_WRITE);
    SPI_Transceive((u8)(address >> 8));
    SPI_Transceive((u8)address);
    for (u8 i = 0; i < length; i++) {
        SPI_Transceive(data[i]);
    }
    eeprom_deselect();
    eeprom_wait_ready();
    return E_OK;
}

u8 EEPROM_ReadByte(u16 address) {
    u8 data;
    eeprom_select();
    SPI_Transceive(EEPROM_CMD_READ);
    SPI_Transceive((u8)(address >> 8));
    SPI_Transceive((u8)address);
    data = SPI_Transceive(0x00);
    eeprom_deselect();
    return data;
}

void EEPROM_ReadBuffer(u16 address, u8 *buffer, u16 length) {
    eeprom_select();
    SPI_Transceive(EEPROM_CMD_READ);
    SPI_Transceive((u8)(address >> 8));
    SPI_Transceive((u8)address);
    for (u16 i = 0; i < length; i++) {
        buffer[i] = SPI_Transceive(0x00);
    }
    eeprom_deselect();
}

void EEPROM_WriteEnable(void) {
    eeprom_select();
    SPI_Transceive(EEPROM_CMD_WREN);
    eeprom_deselect();
    _delay_us(1);
}

void EEPROM_WriteDisable(void) {
    eeprom_select();
    SPI_Transceive(EEPROM_CMD_WRDI);
    eeprom_deselect();
}
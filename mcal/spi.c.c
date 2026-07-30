/*
 * spi.c - SPI Master Implementation
 */

#include "spi.h"
#include "../lib/bit_math.h"
#include <avr/io.h>
#include <avr/interrupt.h>

static void (*g_spi_callback)(void) = NULL;

void SPI_Init(u8 mode, u8 clockDiv, u8 lsbFirst) {
    /* Set MOSI, SCK, SS as outputs, MISO as input */
    SET_BIT(DDRB, PB5); /* MOSI */
    SET_BIT(DDRB, PB7); /* SCK */
    SET_BIT(DDRB, PB4); /* SS */
    CLR_BIT(DDRB, PB6); /* MISO */

    /* Configure SPCR */
    u8 spcr = (1 << SPE) | (1 << MSTR);
    if (lsbFirst) spcr |= (1 << DORD);
    switch(mode) {
        case SPI_MODE0: break;
        case SPI_MODE1: spcr |= (1 << CPHA); break;
        case SPI_MODE2: spcr |= (1 << CPOL); break;
        case SPI_MODE3: spcr |= (1 << CPOL) | (1 << CPHA); break;
        default: break;
    }
    /* Clock rate */
    spcr |= (clockDiv & 0x03);
    if (clockDiv == SPI_CLOCK_DIV2) {
        spcr |= (1 << SPI2X);
    }
    SPCR = spcr;
    /* Clear any interrupt flag */
    SPSR |= (1 << SPIF);
    /* Enable SPI interrupt if callback provided later */
}

void SPI_Enable(void) {
    SET_BIT(SPCR, SPE);
}

void SPI_Disable(void) {
    CLR_BIT(SPCR, SPE);
}

u8 SPI_Transceive(u8 data) {
    SPDR = data;
    while (!GET_BIT(SPSR, SPIF));
    return SPDR;
}

void SPI_SetCallback(void (*callback)(void)) {
    g_spi_callback = callback;
    if (callback) {
        SET_BIT(SPCR, SPIE);
    } else {
        CLR_BIT(SPCR, SPIE);
    }
}

ISR(SPI_STC_vect) {
    if (g_spi_callback) g_spi_callback();
}
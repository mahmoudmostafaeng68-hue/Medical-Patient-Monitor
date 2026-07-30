/*
 * spi.h - SPI Master Driver
 */

#ifndef SPI_H
#define SPI_H

#include "../lib/std_types.h"

/* ===================== SPI Modes ===================== */
#define SPI_MODE0  0
#define SPI_MODE1  1
#define SPI_MODE2  2
#define SPI_MODE3  3

/* ===================== Clock Rate ===================== */
#define SPI_CLOCK_DIV4   0
#define SPI_CLOCK_DIV16  1
#define SPI_CLOCK_DIV64  2
#define SPI_CLOCK_DIV128 3

/* ===================== Public API ===================== */
void SPI_Init(u8 mode, u8 clockDiv, u8 lsbFirst);
void SPI_Enable(void);
void SPI_Disable(void);
u8 SPI_Transceive(u8 data);
void SPI_SetCallback(void (*callback)(void));

#endif /* SPI_H */
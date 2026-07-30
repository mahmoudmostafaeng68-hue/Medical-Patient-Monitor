/*
 * dio.h - Digital I/O Driver
 */

#ifndef DIO_H
#define DIO_H

#include "../lib/std_types.h"
#include "../lib/bit_math.h"

/* ===================== Ports ===================== */
#define DIO_PORTA      0
#define DIO_PORTB      1
#define DIO_PORTC      2
#define DIO_PORTD      3

#define DIO_PIN0       0
#define DIO_PIN1       1
#define DIO_PIN2       2
#define DIO_PIN3       3
#define DIO_PIN4       4
#define DIO_PIN5       5
#define DIO_PIN6       6
#define DIO_PIN7       7

#define DIO_INPUT      0
#define DIO_OUTPUT     1

#define DIO_LOW        0
#define DIO_HIGH       1

/* ===================== Public API ===================== */
void DIO_SetPinDirection(u8 port, u8 pin, u8 direction);
void DIO_SetPinValue(u8 port, u8 pin, u8 value);
u8   DIO_GetPinValue(u8 port, u8 pin);
void DIO_SetPortDirection(u8 port, u8 direction);
void DIO_SetPortValue(u8 port, u8 value);
u8   DIO_GetPortValue(u8 port);
void DIO_TogglePin(u8 port, u8 pin);
void DIO_EnablePullUp(u8 port, u8 pin);

#endif /* DIO_H */
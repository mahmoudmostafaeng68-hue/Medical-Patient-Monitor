/*
 * dio.c - Digital I/O Implementation
 */

#include "dio.h"
#include <avr/io.h>

/* ===================== Internal Helper ===================== */
static volatile u8* getDDR(u8 port) {
    switch(port) {
        case DIO_PORTA: return &DDRA;
        case DIO_PORTB: return &DDRB;
        case DIO_PORTC: return &DDRC;
        case DIO_PORTD: return &DDRD;
        default: return NULL;
    }
}

static volatile u8* getPORT(u8 port) {
    switch(port) {
        case DIO_PORTA: return &PORTA;
        case DIO_PORTB: return &PORTB;
        case DIO_PORTC: return &PORTC;
        case DIO_PORTD: return &PORTD;
        default: return NULL;
    }
}

static volatile u8* getPIN(u8 port) {
    switch(port) {
        case DIO_PORTA: return &PINA;
        case DIO_PORTB: return &PINB;
        case DIO_PORTC: return &PINC;
        case DIO_PORTD: return &PIND;
        default: return NULL;
    }
}

/* ===================== Public API ===================== */
void DIO_SetPinDirection(u8 port, u8 pin, u8 direction) {
    volatile u8 *ddr = getDDR(port);
    if (ddr == NULL || pin > 7) return;
    if (direction == DIO_OUTPUT)
        SET_BIT(*ddr, pin);
    else
        CLR_BIT(*ddr, pin);
}

void DIO_SetPinValue(u8 port, u8 pin, u8 value) {
    volatile u8 *portReg = getPORT(port);
    if (portReg == NULL || pin > 7) return;
    if (value == DIO_HIGH)
        SET_BIT(*portReg, pin);
    else
        CLR_BIT(*portReg, pin);
}

u8 DIO_GetPinValue(u8 port, u8 pin) {
    volatile u8 *pinReg = getPIN(port);
    if (pinReg == NULL || pin > 7) return 0;
    return GET_BIT(*pinReg, pin);
}

void DIO_SetPortDirection(u8 port, u8 direction) {
    volatile u8 *ddr = getDDR(port);
    if (ddr == NULL) return;
    *ddr = (direction == DIO_OUTPUT) ? 0xFF : 0x00;
}

void DIO_SetPortValue(u8 port, u8 value) {
    volatile u8 *portReg = getPORT(port);
    if (portReg == NULL) return;
    *portReg = value;
}

u8 DIO_GetPortValue(u8 port) {
    volatile u8 *pinReg = getPIN(port);
    if (pinReg == NULL) return 0;
    return *pinReg;
}

void DIO_TogglePin(u8 port, u8 pin) {
    volatile u8 *portReg = getPORT(port);
    if (portReg == NULL || pin > 7) return;
    TGL_BIT(*portReg, pin);
}

void DIO_EnablePullUp(u8 port, u8 pin) {
    DIO_SetPinValue(port, pin, DIO_HIGH);
    DIO_SetPinDirection(port, pin, DIO_INPUT);
}
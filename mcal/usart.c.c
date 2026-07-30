/*
 * usart.c - USART Implementation
 */

#include "usart.h"
#include "../lib/bit_math.h"
#include <avr/io.h>
#include <avr/interrupt.h>

static void (*g_rx_callback)(u8) = NULL;

void USART_Init(u32 baud) {
    /* Calculate UBRR: (F_CPU / (16 * baud)) - 1 */
    u32 ubrr = (F_CPU / (16UL * baud)) - 1;
    UBRRH = (u8)(ubrr >> 8);
    UBRRL = (u8)(ubrr & 0xFF);
    /* Enable TX, RX, and RX interrupt */
    UCSRB = (1 << TXEN) | (1 << RXEN) | (1 << RXCIE);
    /* 8-bit, 1 stop, no parity */
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);
}

void USART_TransmitByte(u8 data) {
    while (!(UCSRA & (1 << UDRE)));
    UDR = data;
}

u8 USART_ReceiveByte(void) {
    while (!(UCSRA & (1 << RXC)));
    return UDR;
}

void USART_TransmitString(const char *str) {
    while (*str) {
        USART_TransmitByte(*str++);
    }
}

u8 USART_DataAvailable(void) {
    return (UCSRA & (1 << RXC));
}

void USART_SetRxCallback(void (*callback)(u8 data)) {
    g_rx_callback = callback;
}

ISR(USART_RXC_vect) {
    u8 data = UDR;
    if (g_rx_callback) g_rx_callback(data);
}
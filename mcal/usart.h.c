/*
 * usart.h - USART Driver (9600 8N1)
 */

#ifndef USART_H
#define USART_H

#include "../lib/std_types.h"

/* ===================== Public API ===================== */
void USART_Init(u32 baud);
void USART_TransmitByte(u8 data);
u8 USART_ReceiveByte(void);
void USART_TransmitString(const char *str);
u8 USART_DataAvailable(void);
void USART_SetRxCallback(void (*callback)(u8 data));

#endif /* USART_H */
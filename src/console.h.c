/*
 * console.h - UART Console and Telemetry
 */

#ifndef CONSOLE_H
#define CONSOLE_H

#include "../lib/std_types.h"

/* ===================== Public API ===================== */
void CON_Init(void);
void CON_SendEvent(const char *event);
void CON_SendFrame(void);
void CON_Parse(void);
void CON_OnRxByte(u8 data);

#endif /* CONSOLE_H */
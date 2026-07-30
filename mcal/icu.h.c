/*
 * icu.h - Input Capture Unit (Timer1) Driver
 */

#ifndef ICU_H
#define ICU_H

#include "../lib/std_types.h"

/* ===================== Trigger Edges ===================== */
#define ICU_EDGE_RISING  1
#define ICU_EDGE_FALLING 0

/* ===================== Public API ===================== */
void ICU_Init(void);
void ICU_Enable(void);
void ICU_Disable(void);
void ICU_SetEdge(u8 edge);          /* ICU_EDGE_RISING or ICU_EDGE_FALLING */
u16 ICU_GetCaptureValue(void);
void ICU_ClearOverflowCounter(void);
u16 ICU_GetOverflowCounter(void);
void ICU_SetCaptureCallback(void (*callback)(u16 value));
void ICU_SetOverflowCallback(void (*callback)(void));

#endif /* ICU_H */
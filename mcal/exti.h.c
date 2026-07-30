/*
 * exti.h - External Interrupt Driver (INT0, INT1, INT2)
 */

#ifndef EXTI_H
#define EXTI_H

#include "../lib/std_types.h"

/* ===================== Interrupt Numbers ===================== */
#define EXTI_INT0      0
#define EXTI_INT1      1
#define EXTI_INT2      2

/* ===================== Trigger Modes ===================== */
#define EXTI_MODE_LOW     0
#define EXTI_MODE_FALLING 1
#define EXTI_MODE_RISING  2
#define EXTI_MODE_ANY     3

/* ===================== Public API ===================== */
void EXTI_Init(void);
void EXTI_Enable(u8 interrupt, u8 mode);
void EXTI_Disable(u8 interrupt);
void EXTI_SetCallback(u8 interrupt, void (*callback)(void));

#endif /* EXTI_H */
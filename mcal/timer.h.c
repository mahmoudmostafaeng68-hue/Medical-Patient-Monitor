/*
 * timer.h - Timer Driver (Timer0, Timer1, Timer2)
 */

#ifndef TIMER_H
#define TIMER_H

#include "../lib/std_types.h"

/* ===================== Timer0 (System Tick) ===================== */
void TIM0_InitCTC(u8 ocrValue);
void TIM0_Start(void);
void TIM0_Stop(void);
void TIM0_SetCallback(void (*callback)(void));

/* ===================== Timer1 (Input Capture) ===================== */
void TIM1_InitCapture(void);
void TIM1_StartCapture(void);
void TIM1_StopCapture(void);
u16 TIM1_GetCapture(void);
void TIM1_SetCaptureCallback(void (*callback)(void));
void TIM1_SetOverflowCallback(void (*callback)(void));

/* ===================== Timer2 (PWM for tones) ===================== */
void TIM2_InitPWM(void);
void TIM2_SetDuty(u8 duty);     /* 0-255 */
void TIM2_SetFrequency(u16 freq); /* Hz, approximate */

#endif /* TIMER_H */
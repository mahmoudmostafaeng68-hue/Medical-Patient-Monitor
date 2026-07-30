/*
 * icu.c - Input Capture Unit Implementation
 */

#include "icu.h"
#include "../lib/bit_math.h"
#include <avr/io.h>
#include <avr/interrupt.h>

/* ===================== Static Variables ===================== */
static void (*g_icu_capture_cb)(u16) = NULL;
static void (*g_icu_overflow_cb)(void) = NULL;
static u16 g_overflowCounter = 0;

/* ===================== Public API ===================== */
void ICU_Init(void) {
    /* Timer1: Normal mode, prescaler 256, noise canceller enabled, rising edge */
    TCCR1A = 0;
    TCCR1B = (1 << CS12) | (1 << ICNC1) | (1 << ICES1);
    TCCR1C = 0;
    /* Enable capture and overflow interrupts */
    TIMSK |= (1 << TICIE1) | (1 << TOIE1);
    g_overflowCounter = 0;
}

void ICU_Enable(void) {
    TCCR1B |= (1 << CS12);
}

void ICU_Disable(void) {
    TCCR1B &= ~(1 << CS12);
}

void ICU_SetEdge(u8 edge) {
    if (edge == ICU_EDGE_RISING)
        SET_BIT(TCCR1B, ICES1);
    else
        CLR_BIT(TCCR1B, ICES1);
}

u16 ICU_GetCaptureValue(void) {
    return ICR1;
}

void ICU_ClearOverflowCounter(void) {
    g_overflowCounter = 0;
}

u16 ICU_GetOverflowCounter(void) {
    return g_overflowCounter;
}

void ICU_SetCaptureCallback(void (*callback)(u16 value)) {
    g_icu_capture_cb = callback;
}

void ICU_SetOverflowCallback(void (*callback)(void)) {
    g_icu_overflow_cb = callback;
}

/* ===================== ISRs ===================== */
ISR(TIMER1_CAPT_vect) {
    if (g_icu_capture_cb) g_icu_capture_cb(ICR1);
}

ISR(TIMER1_OVF_vect) {
    g_overflowCounter++;
    if (g_icu_overflow_cb) g_icu_overflow_cb();
}
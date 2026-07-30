/*
 * timer.c - Timer Implementation
 */

#include "timer.h"
#include "../lib/bit_math.h"
#include <avr/io.h>
#include <avr/interrupt.h>

/* ===================== Timer0 ===================== */
static void (*g_tim0_callback)(void) = NULL;

void TIM0_InitCTC(u8 ocrValue) {
    /* CTC mode, prescaler 1024 */
    TCCR0 = (1 << WGM01) | (1 << CS00) | (1 << CS02);
    OCR0 = ocrValue;
    TIMSK |= (1 << OCIE0);
}

void TIM0_Start(void) {
    /* Already started via prescaler in Init */
}

void TIM0_Stop(void) {
    TCCR0 &= ~((1 << CS00) | (1 << CS01) | (1 << CS02));
}

void TIM0_SetCallback(void (*callback)(void)) {
    g_tim0_callback = callback;
}

ISR(TIMER0_COMP_vect) {
    if (g_tim0_callback) g_tim0_callback();
}

/* ===================== Timer1 ===================== */
static void (*g_tim1_capture_cb)(void) = NULL;
static void (*g_tim1_overflow_cb)(void) = NULL;

void TIM1_InitCapture(void) {
    /* Normal mode, prescaler 256, noise canceller, rising edge */
    TCCR1B = (1 << CS12) | (1 << ICNC1) | (1 << ICES1);
    TCCR1A = 0;
    /* Enable capture and overflow interrupts */
    TIMSK |= (1 << TICIE1) | (1 << TOIE1);
}

void TIM1_StartCapture(void) {
    /* Already active; ensure timer is running */
    TCCR1B |= (1 << CS12);
}

void TIM1_StopCapture(void) {
    TCCR1B &= ~(1 << CS12);
}

u16 TIM1_GetCapture(void) {
    return ICR1;
}

void TIM1_SetCaptureCallback(void (*callback)(void)) {
    g_tim1_capture_cb = callback;
}

void TIM1_SetOverflowCallback(void (*callback)(void)) {
    g_tim1_overflow_cb = callback;
}

ISR(TIMER1_CAPT_vect) {
    if (g_tim1_capture_cb) g_tim1_capture_cb();
}

ISR(TIMER1_OVF_vect) {
    if (g_tim1_overflow_cb) g_tim1_overflow_cb();
}

/* ===================== Timer2 (PWM) ===================== */
void TIM2_InitPWM(void) {
    /* Fast PWM, non-inverting, prescaler 64 */
    TCCR2 = (1 << WGM21) | (1 << WGM20) | (1 << COM21) | (1 << CS21);
}

void TIM2_SetDuty(u8 duty) {
    OCR2 = duty;
}

void TIM2_SetFrequency(u16 freq) {
    /* Fast PWM frequency = F_CPU / (prescaler * 256)
     * With prescaler 64: f = 8e6 / (64*256) ≈ 488 Hz
     * We adjust by changing prescaler? Simpler: we keep prescaler fixed and use OCR2 for duty.
     * For tones, we'll use timer2 but we won't change frequency here; we'll generate tones via a state machine in annunciator.c using the 10ms tick.
     * So we just use PWM for duty (volume). */
    /* Not implemented: frequency change would require changing prescaler or using CTC mode. */
}
/*
 * annunciator.c - Alarm Annunciator Implementation
 */

#include "annunciator.h"
#include "../mcal/dio.h"
#include "../mcal/timer.h"
#include "../src/config.h"
#include <avr/io.h>

/* ===================== Pin Definitions ===================== */
#define LED_HIGH_PORT   DIO_PORTB
#define LED_HIGH_PIN    DIO_PIN0
#define LED_MED_PORT    DIO_PORTB
#define LED_MED_PIN     DIO_PIN1
#define LED_LOW_PORT    DIO_PORTB
#define LED_LOW_PIN     DIO_PIN2
#define LED_BEAT_PORT   DIO_PORTB
#define LED_BEAT_PIN    DIO_PIN3
#define NURSE_CALL_PORT DIO_PORTD
#define NURSE_CALL_PIN  DIO_PIN4
#define BUZZER_PORT     DIO_PORTD
#define BUZZER_PIN      DIO_PIN7

/* ===================== Static Variables ===================== */
static Priority_t g_currentPriority = PRI_NONE;
static u8 g_audioMuted = 0;
static u8 g_nurseCall = 0;

/* Burst pattern state */
static u8 g_burstCount = 0;
static u8 g_burstPhase = 0; /* 0 = off, 1 = on */
static u16 g_burstTimer = 0;
static u16 g_burstRepeatTimer = 0;

/* LED flash state */
static u8 g_ledState = 0;
static u16 g_ledTimer = 0;

/* Self-test state */
static u8 g_selfTestPhase = 0;

/* ===================== Private Helpers ===================== */
static void set_leds(u8 high, u8 med, u8 low) {
    DIO_SetPinValue(LED_HIGH_PORT, LED_HIGH_PIN, high);
    DIO_SetPinValue(LED_MED_PORT, LED_MED_PIN, med);
    DIO_SetPinValue(LED_LOW_PORT, LED_LOW_PIN, low);
}

static void set_buzzer(u8 state) {
    if (g_audioMuted) state = 0;
    DIO_SetPinValue(BUZZER_PORT, BUZZER_PIN, state);
}

/* ===================== Public API ===================== */
void ANN_Init(void) {
    /* LED pins as outputs */
    DIO_SetPinDirection(LED_HIGH_PORT, LED_HIGH_PIN, DIO_OUTPUT);
    DIO_SetPinDirection(LED_MED_PORT, LED_MED_PIN, DIO_OUTPUT);
    DIO_SetPinDirection(LED_LOW_PORT, LED_LOW_PIN, DIO_OUTPUT);
    DIO_SetPinDirection(LED_BEAT_PORT, LED_BEAT_PIN, DIO_OUTPUT);
    DIO_SetPinDirection(NURSE_CALL_PORT, NURSE_CALL_PIN, DIO_OUTPUT);
    DIO_SetPinDirection(BUZZER_PORT, BUZZER_PIN, DIO_OUTPUT);
    /* Turn everything off */
    set_leds(0, 0, 0);
    DIO_SetPinValue(LED_BEAT_PORT, LED_BEAT_PIN, 0);
    DIO_SetPinValue(NURSE_CALL_PORT, NURSE_CALL_PIN, 0);
    set_buzzer(0);
    g_currentPriority = PRI_NONE;
    g_audioMuted = 0;
    g_nurseCall = 0;
    g_burstCount = 0;
    g_burstPhase = 0;
    g_burstTimer = 0;
    g_burstRepeatTimer = 0;
    g_ledState = 0;
    g_ledTimer = 0;
}

void ANN_SetPriority(Priority_t priority) {
    g_currentPriority = priority;
    /* Reset burst patterns */
    g_burstCount = 0;
    g_burstPhase = 0;
    g_burstTimer = 0;
    g_burstRepeatTimer = 0;
    g_ledState = 0;
    g_ledTimer = 0;
}

void ANN_Tick(void) {
    /* Heartbeat LED: flash 50ms on beat (set by vitals) - we use a separate mechanism */
    /* The heartbeat LED is controlled externally; we'll just handle alarm LEDs */

    if (g_currentPriority == PRI_NONE) {
        set_leds(0, 0, 0);
        set_buzzer(0);
        return;
    }

    /* ---- LED Flash Pattern ---- */
    u16 period = 0;
    u8 high = 0, med = 0, low = 0;
    switch (g_currentPriority) {
        case PRI_HIGH:
            period = 500 / 2; /* 2 Hz -> 500ms period */
            g_ledTimer++;
            if (g_ledTimer >= period) {
                g_ledTimer = 0;
                g_ledState = !g_ledState;
            }
            high = g_ledState;
            break;
        case PRI_MEDIUM:
            period = 1000 / 1; /* 0.6 Hz -> ~1667ms, but we use 1 second period for simplicity */
            g_ledTimer++;
            if (g_ledTimer >= 1000) { /* 1 Hz flash - approximate */
                g_ledTimer = 0;
                g_ledState = !g_ledState;
            }
            med = g_ledState;
            break;
        case PRI_LOW:
            low = 1; /* steady on */
            break;
        default: break;
    }
    /* Override if low priority: steady on */
    if (g_currentPriority == PRI_LOW) {
        low = 1;
    }
    set_leds(high, med, low);

    /* ---- Audio Burst Pattern ---- */
    if (g_audioMuted) {
        set_buzzer(0);
        return;
    }

    u8 burstCount = 0;
    u16 onTime = 0, offTime = 0, repeatPeriod = 0;
    switch (g_currentPriority) {
        case PRI_HIGH:
            burstCount = HIGH_BURST_PULSES;
            onTime = 150;   /* ms */
            offTime = 100;  /* ms */
            repeatPeriod = 5000; /* 5s */
            break;
        case PRI_MEDIUM:
            burstCount = MED_BURST_PULSES;
            onTime = 200;
            offTime = 150;
            repeatPeriod = 15000; /* 15s */
            break;
        case PRI_LOW:
            burstCount = LOW_BURST_PULSES;
            onTime = 250;
            offTime = 200;
            repeatPeriod = 0; /* once only */
            break;
        default: break;
    }

    if (burstCount == 0) {
        set_buzzer(0);
        return;
    }

    /* Burst state machine */
    g_burstRepeatTimer++;
    if (repeatPeriod > 0 && g_burstRepeatTimer >= repeatPeriod) {
        g_burstRepeatTimer = 0;
        g_burstCount = 0;
        g_burstPhase = 0;
        g_burstTimer = 0;
    }

    if (g_burstCount < burstCount) {
        if (g_burstPhase == 0) {
            /* Turn on */
            set_buzzer(1);
            g_burstTimer++;
            if (g_burstTimer >= onTime) {
                g_burstTimer = 0;
                g_burstPhase = 1;
            }
        } else {
            /* Turn off */
            set_buzzer(0);
            g_burstTimer++;
            if (g_burstTimer >= offTime) {
                g_burstTimer = 0;
                g_burstPhase = 0;
                g_burstCount++;
            }
        }
    } else {
        /* Burst complete, stay silent until repeat */
        set_buzzer(0);
        if (repeatPeriod == 0) {
            /* Low priority: only once, then stop */
            g_currentPriority = PRI_NONE; /* effectively stop */
        }
    }
}

void ANN_Mute(void) {
    g_audioMuted = 1;
    set_buzzer(0);
}

void ANN_Unmute(void) {
    g_audioMuted = 0;
}

void ANN_SelfTest(void) {
    /* Turn on all LEDs and buzzer for 3s */
    set_leds(1, 1, 1);
    set_buzzer(1);
    g_selfTestPhase = 1;
}

void ANN_SelfTestOff(void) {
    set_leds(0, 0, 0);
    set_buzzer(0);
    g_selfTestPhase = 0;
}

void ANN_UpdateNurseCall(u8 state) {
    g_nurseCall = state;
    DIO_SetPinValue(NURSE_CALL_PORT, NURSE_CALL_PIN, state);
}
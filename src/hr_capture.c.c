/*
 * hr_capture.c - Heart Rate Capture Implementation
 */

#include "hr_capture.h"
#include "../mcal/icu.h"
#include "../src/config.h"
#include <stdlib.h> /* for abs() */

/* ===================== Static Variables ===================== */
static u16 g_intervals[HRV_WINDOW];
static u8 g_intervalIndex = 0;
static u8 g_intervalCount = 0;
static u16 g_lastCapture = 0;
static u16 g_hrBpm = 0;
static u16 g_hrvMs = 0;
static u8 g_asystoleFlag = 0;
static u16 g_noBeatTimer = 0;   /* counts 10ms ticks without capture */
static u16 g_overflowCount = 0;

/* ===================== Private Helpers ===================== */
static u16 compute_hr(u16 intervalTicks) {
    if (intervalTicks == 0) return 0;
    return HR_NUM / intervalTicks;
}

static u16 compute_hrv(void) {
    if (g_intervalCount < 2) return 0;
    u32 sum = 0;
    u8 count = (g_intervalCount < HRV_WINDOW) ? g_intervalCount : HRV_WINDOW;
    for (u8 i = 1; i < count; i++) {
        u16 diff = (g_intervals[i] > g_intervals[i-1]) ?
                   (g_intervals[i] - g_intervals[i-1]) :
                   (g_intervals[i-1] - g_intervals[i]);
        sum += diff;
    }
    sum /= (count - 1);
    /* Convert to ms: ticks * 32 µs -> ms */
    return (u16)((sum * 32) / 1000);
}

static u16 median_of_last_3(void) {
    if (g_intervalCount == 0) return 0;
    if (g_intervalCount == 1) return g_intervals[0];
    if (g_intervalCount == 2) {
        /* Average of two */
        return (u16)(((u32)g_intervals[0] + g_intervals[1]) / 2);
    }
    /* Median of last 3 values (indices count-3, count-2, count-1) */
    u8 idx = g_intervalCount;
    u16 a = g_intervals[(idx - 3) % HRV_WINDOW];
    u16 b = g_intervals[(idx - 2) % HRV_WINDOW];
    u16 c = g_intervals[(idx - 1) % HRV_WINDOW];
    /* Simple sort: find median */
    if (a > b) { u16 t = a; a = b; b = t; }
    if (b > c) { u16 t = b; b = c; c = t; }
    if (a > b) { u16 t = a; a = b; b = t; }
    return b;
}

/* ===================== Public API ===================== */
void HRC_Init(void) {
    for (u8 i = 0; i < HRV_WINDOW; i++) g_intervals[i] = 0;
    g_intervalIndex = 0;
    g_intervalCount = 0;
    g_lastCapture = 0;
    g_hrBpm = 0;
    g_hrvMs = 0;
    g_asystoleFlag = 0;
    g_noBeatTimer = 0;
    g_overflowCount = 0;
    ICU_Init();
    ICU_SetCaptureCallback(HRC_OnCapture);
    ICU_SetOverflowCallback(HRC_OnOverflow);
}

void HRC_Start(void) {
    ICU_Enable();
    ICU_ClearOverflowCounter();
    g_noBeatTimer = 0;
    g_asystoleFlag = 0;
}

void HRC_Stop(void) {
    ICU_Disable();
}

u16 HRC_GetBpm(void) {
    return g_hrBpm;
}

u16 HRC_GetHrvMs(void) {
    return g_hrvMs;
}

u8 HRC_IsAsystole(void) {
    return g_asystoleFlag;
}

void HRC_Reset(void) {
    HRC_Init();
}

void HRC_OnCapture(u16 captureValue) {
    u16 interval = 0;
    if (g_lastCapture != 0) {
        /* Compute delta, handling overflow */
        if (captureValue >= g_lastCapture) {
            interval = captureValue - g_lastCapture;
        } else {
            interval = (65535 - g_lastCapture) + captureValue + 1;
        }
        /* Store interval */
        g_intervals[g_intervalIndex] = interval;
        g_intervalIndex = (g_intervalIndex + 1) % HRV_WINDOW;
        if (g_intervalCount < HRV_WINDOW) g_intervalCount++;
        /* Compute HR from median of last 3 */
        u16 med = median_of_last_3();
        g_hrBpm = compute_hr(med);
        /* Compute HRV */
        g_hrvMs = compute_hrv();
        /* Reset asystole timer */
        g_noBeatTimer = 0;
        g_asystoleFlag = 0;
        /* Clear overflow counter */
        ICU_ClearOverflowCounter();
    }
    g_lastCapture = captureValue;
}

void HRC_OnOverflow(void) {
    /* Overflow counter increments; if we have no capture for ASYSTOLE_TICKS (4s), set asystole */
    g_noBeatTimer++;
    if (g_noBeatTimer >= ASYSTOLE_TICKS) {
        g_asystoleFlag = 1;
        g_hrBpm = 0; /* invalidate HR */
    }
}
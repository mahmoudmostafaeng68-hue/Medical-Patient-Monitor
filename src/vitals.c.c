/*
 * vitals.c - Vital Signs Implementation
 */

#include "vitals.h"
#include "../mcal/adc.h"
#include "../hal/panel.h"
#include "../mcal/icu.h"
#include "../mcal/dio.h"
#include <string.h>
#include <stdlib.h>

/* ===================== Static Variables ===================== */
static Vitals_t g_vitals = {0};
static u8 g_spo2Filter[8];
static u8 g_spo2Index = 0;
static u16 g_tempFilter[16];
static u8 g_tempIndex = 0;
static u8 g_respFilter[8];
static u8 g_respIndex = 0;

/* NIBP state */
typedef enum {
    NIBP_IDLE,
    NIBP_INFLATE,
    NIBP_HOLD,
    NIBP_DEFLATE,
    NIBP_RESULT
} NIBP_State_t;

static NIBP_State_t g_nibpState = NIBP_IDLE;
static u16 g_nibpTimer = 0;
static u8 g_nibpSys = 0;
static u8 g_nibpDia = 0;
static u8 g_nibpAge = 0; /* minutes since last result */

/* ===================== Private Helpers ===================== */
static u16 scale_hr(u16 intervalTicks) {
    if (intervalTicks == 0) return 0;
    return HR_NUM / intervalTicks;
}

static u8 scale_spo2(u16 adcVal) {
    /* ADC 0-1023 -> 70-100% (linear) */
    if (adcVal >= 1023) return 100;
    if (adcVal <= 0) return 70;
    return 70 + (u8)((adcVal * 30) / 1023);
}

static u16 scale_temp(u16 adcVal) {
    /* ADC 0-1023 -> 300-450 (30.0-45.0 °C) */
    if (adcVal >= 1023) return 450;
    if (adcVal <= 0) return 300;
    return 300 + (u16)((adcVal * 150) / 1023);
}

static u8 scale_resp(u16 adcVal) {
    /* ADC 0-1023 -> 0-60 breaths/min */
    if (adcVal >= 1023) return 60;
    if (adcVal <= 0) return 0;
    return (u8)((adcVal * 60) / 1023);
}

static u8 scale_nibp(u16 adcVal) {
    /* ADC 0-1023 -> 50-250 mmHg */
    if (adcVal >= 1023) return 250;
    if (adcVal <= 0) return 50;
    return 50 + (u8)((adcVal * 200) / 1023);
}

/* ===================== Public API ===================== */
void VIT_Init(void) {
    memset(&g_vitals, 0, sizeof(Vitals_t));
    for (u8 i = 0; i < 8; i++) {
        g_spo2Filter[i] = 95;
        g_respFilter[i] = 12;
    }
    for (u8 i = 0; i < 16; i++) {
        g_tempFilter[i] = 370;
    }
    g_nibpState = NIBP_IDLE;
    g_nibpTimer = 0;
    g_nibpSys = 120;
    g_nibpDia = 80;
    g_nibpAge = 0;
}

void VIT_UpdateFast(void) {
    /* Read HR from HR capture module (implemented in hr_capture.c) */
    /* We'll use extern variables from hr_capture */
    extern u16 g_hrBpm;
    extern u16 g_hrvMs;
    g_vitals.hrBpm = g_hrBpm;
    g_vitals.hrvMs = g_hrvMs;
    
    /* SpO2: read ADC0, filter with 8-sample moving average */
    u16 adc = ADC_ReadChannel(0);
    u8 raw = scale_spo2(adc);
    g_spo2Filter[g_spo2Index] = raw;
    g_spo2Index = (g_spo2Index + 1) & 0x07;
    u32 sum = 0;
    for (u8 i = 0; i < 8; i++) sum += g_spo2Filter[i];
    g_vitals.spo2Pct = (u8)(sum / 8);
    
    /* Respiration: read ADC3, filter with 8-sample average */
    adc = ADC_ReadChannel(3);
    raw = scale_resp(adc);
    g_respFilter[g_respIndex] = raw;
    g_respIndex = (g_respIndex + 1) & 0x07;
    sum = 0;
    for (u8 i = 0; i < 8; i++) sum += g_respFilter[i];
    g_vitals.respBpm = (u8)(sum / 8);
    
    /* Beat flag is set by hr_capture */
    /* Perfusion (bonus): use SpO2 signal amplitude (not implemented) */
    g_vitals.perfusionPct = 80; /* placeholder */
}

void VIT_UpdateSlow(void) {
    /* Temperature: read ADC1, filter with 16-sample moving average */
    u16 adc = ADC_ReadChannel(1);
    u16 raw = scale_temp(adc);
    g_tempFilter[g_tempIndex] = raw;
    g_tempIndex = (g_tempIndex + 1) & 0x0F;
    u32 sum = 0;
    for (u8 i = 0; i < 16; i++) sum += g_tempFilter[i];
    g_vitals.tempCx10 = (u16)(sum / 16);
    
    /* NIBP state machine */
    if (g_nibpState == NIBP_IDLE) {
        /* Auto-cycle every 15 minutes? We'll implement later via timer */
        /* For now, we only take manual readings. We'll simulate from ADC2 */
        /* In real project, we would have a command to trigger NIBP */
    } else {
        g_nibpTimer++;
        switch (g_nibpState) {
            case NIBP_INFLATE:
                if (g_nibpTimer >= 50) {
                    g_nibpState = NIBP_HOLD;
                    g_nibpTimer = 0;
                }
                break;
            case NIBP_HOLD:
                if (g_nibpTimer >= 20) {
                    g_nibpState = NIBP_DEFLATE;
                    g_nibpTimer = 0;
                }
                break;
            case NIBP_DEFLATE:
                if (g_nibpTimer >= 200) {
                    /* Read ADC2 for systolic */
                    adc = ADC_ReadChannel(2);
                    g_nibpSys = scale_nibp(adc);
                    g_nibpDia = (u8)(g_nibpSys * 2 / 3); /* crude diastolic */
                    g_nibpAge = 0;
                    g_vitals.nibpSys = g_nibpSys;
                    g_vitals.nibpDia = g_nibpDia;
                    g_nibpState = NIBP_RESULT;
                    g_nibpTimer = 0;
                }
                break;
            case NIBP_RESULT:
                if (g_nibpTimer >= 30) {
                    g_nibpState = NIBP_IDLE;
                    g_nibpTimer = 0;
                }
                break;
            default: break;
        }
    }
    /* Increment NIBP age if valid result */
    if (g_nibpSys > 0) {
        g_nibpAge++;
        /* Keep vitals updated */
        g_vitals.nibpSys = g_nibpSys;
        g_vitals.nibpDia = g_nibpDia;
    }
    
    /* Update monitor seconds (once per second) */
    g_vitals.monitorSec++;
    
    /* Check for sensor fault: if any ADC pinned at 0 or 1023 for 5s? We'll check in alarm condition */
}

const Vitals_t* VIT_GetCurrent(void) {
    return &g_vitals;
}

void VIT_SetCodeBlue(void) {
    g_vitals.codeBlue = 1;
}

void VIT_SetLeadOff(u8 state) {
    g_vitals.leadOff = state;
    if (state) {
        /* Invalidate HR */
        g_vitals.hrBpm = 0;
    }
}

void VIT_SetProbeOff(u8 state) {
    g_vitals.probeOff = state;
    if (state) {
        g_vitals.spo2Pct = 0;
    }
}

void VIT_Reset(void) {
    memset(&g_vitals, 0, sizeof(Vitals_t));
    g_nibpState = NIBP_IDLE;
    g_nibpTimer = 0;
    g_nibpSys = 0;
    g_nibpDia = 0;
    g_nibpAge = 0;
}

/* ===================== Alarm Condition Checkers ===================== */
u8 VIT_IsAsystole(const Vitals_t *v) {
    /* Asystole if no beat for 4s. This is detected in hr_capture. */
    extern u8 g_asystoleFlag;
    return g_asystoleFlag;
}

u8 VIT_IsHRHigh(const Vitals_t *v) {
    extern u16 g_hrHighLimit;
    if (v->leadOff) return 0;
    return (v->hrBpm > g_hrHighLimit);
}

u8 VIT_IsHRLow(const Vitals_t *v) {
    extern u16 g_hrLowLimit;
    if (v->leadOff) return 0;
    return (v->hrBpm > 0 && v->hrBpm < g_hrLowLimit);
}

u8 VIT_IsSpo2Low(const Vitals_t *v) {
    extern u8 g_spo2LowLimit;
    if (v->probeOff) return 0;
    return (v->spo2Pct > 0 && v->spo2Pct < g_spo2LowLimit);
}

u8 VIT_IsApnea(const Vitals_t *v) {
    return (v->respBpm == 0);
}

u8 VIT_IsTempHigh(const Vitals_t *v) {
    extern u16 g_tempHighLimit;
    return (v->tempCx10 > g_tempHighLimit);
}

u8 VIT_IsTempLow(const Vitals_t *v) {
    extern u16 g_tempLowLimit;
    return (v->tempCx10 > 0 && v->tempCx10 < g_tempLowLimit);
}

u8 VIT_IsNIBPHigh(const Vitals_t *v) {
    extern u8 g_nibpHighLimit;
    if (g_nibpAge > 30) return 0; /* stale reading >30 minutes */
    return (v->nibpSys > g_nibpHighLimit);
}

u8 VIT_IsNIBPLow(const Vitals_t *v) {
    extern u8 g_nibpLowLimit;
    if (g_nibpAge > 30) return 0;
    return (v->nibpSys > 0 && v->nibpSys < g_nibpLowLimit);
}

u8 VIT_IsRespHigh(const Vitals_t *v) {
    extern u8 g_respHighLimit;
    return (v->respBpm > g_respHighLimit);
}

u8 VIT_IsRespLow(const Vitals_t *v) {
    extern u8 g_respLowLimit;
    return (v->respBpm > 0 && v->respBpm < g_respLowLimit);
}

u8 VIT_IsArrhythmia(const Vitals_t *v) {
    extern u16 g_hrvLimit;
    return (v->hrvMs > g_hrvLimit);
}

u8 VIT_IsLeadOff(const Vitals_t *v) {
    return v->leadOff;
}

u8 VIT_IsProbeOff(const Vitals_t *v) {
    return v->probeOff;
}

u8 VIT_IsSensorFault(const Vitals_t *v) {
    /* Check if any ADC input is at 0 or 1023 for >5s (handled elsewhere) */
    /* We'll use a simple flag set by periodic check */
    static u8 faultCounter = 0;
    u16 adc0 = ADC_GetLastValue(0);
    u16 adc1 = ADC_GetLastValue(1);
    u16 adc2 = ADC_GetLastValue(2);
    u16 adc3 = ADC_GetLastValue(3);
    if (adc0 == 0 || adc0 == 1023 ||
        adc1 == 0 || adc1 == 1023 ||
        adc2 == 0 || adc2 == 1023 ||
        adc3 == 0 || adc3 == 1023) {
        faultCounter++;
        if (faultCounter >= 5) { /* 5 seconds */
            g_vitals.sensorFault = 1;
            return 1;
        }
    } else {
        faultCounter = 0;
        g_vitals.sensorFault = 0;
    }
    return g_vitals.sensorFault;
}

u8 VIT_IsCodeBlue(const Vitals_t *v) {
    return v->codeBlue;
}
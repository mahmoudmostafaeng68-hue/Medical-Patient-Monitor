/*
 * vitals.h - Vital Signs Measurement and Condition Checkers
 */

#ifndef VITALS_H
#define VITALS_H

#include "../lib/std_types.h"
#include "../src/config.h"

/* ===================== Vitals Structure ===================== */
typedef struct {
    u16 hrBpm;          /* 0-250, 0 = no beat */
    u16 hrvMs;          /* mean absolute successive difference in ms */
    u8 spo2Pct;         /* 70-100 */
    u16 tempCx10;       /* 300-450 (30.0-45.0 °C) */
    u8 nibpSys;         /* 50-250 mmHg */
    u8 nibpDia;         /* derived, ~2/3 of systolic */
    u8 respBpm;         /* 0-60 breaths/min */
    u8 perfusionPct;    /* bonus: pulse strength */
    u8 leadOff    : 1;
    u8 probeOff   : 1;
    u8 beatFlag   : 1;
    u8 codeBlue   : 1;
    u8 sensorFault: 1;
    u8 reserved   : 3;
    u32 monitorSec;     /* seconds monitoring this patient */
} Vitals_t;

/* ===================== Public API ===================== */
void VIT_Init(void);
void VIT_UpdateFast(void);    /* HR, HRV, SpO2, Resp (0.5s) */
void VIT_UpdateSlow(void);    /* Temp, NIBP cycle (1s) */
const Vitals_t* VIT_GetCurrent(void);
void VIT_SetCodeBlue(void);
void VIT_SetLeadOff(u8 state);
void VIT_SetProbeOff(u8 state);
void VIT_Reset(void);

/* Condition checkers for alarm table */
u8 VIT_IsAsystole(const Vitals_t *v);
u8 VIT_IsHRHigh(const Vitals_t *v);
u8 VIT_IsHRLow(const Vitals_t *v);
u8 VIT_IsSpo2Low(const Vitals_t *v);
u8 VIT_IsApnea(const Vitals_t *v);
u8 VIT_IsTempHigh(const Vitals_t *v);
u8 VIT_IsTempLow(const Vitals_t *v);
u8 VIT_IsNIBPHigh(const Vitals_t *v);
u8 VIT_IsNIBPLow(const Vitals_t *v);
u8 VIT_IsRespHigh(const Vitals_t *v);
u8 VIT_IsRespLow(const Vitals_t *v);
u8 VIT_IsArrhythmia(const Vitals_t *v);
u8 VIT_IsLeadOff(const Vitals_t *v);
u8 VIT_IsProbeOff(const Vitals_t *v);
u8 VIT_IsSensorFault(const Vitals_t *v);
u8 VIT_IsCodeBlue(const Vitals_t *v);

#endif /* VITALS_H */
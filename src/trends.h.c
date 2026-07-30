/*
 * trends.h - Trend Buffers (RAM 60 samples, EEPROM 24 samples)
 */

#ifndef TRENDS_H
#define TRENDS_H

#include "../lib/std_types.h"
#include "../src/vitals.h"

/* ===================== Trend Sample Structure ===================== */
typedef struct {
    u8 hr;              /* bpm, clipped to 250 */
    u8 spo2;            /* % */
    u8 tempX2Minus60;   /* (tempCx10 - 300) / 5, fits 0..30 */
    u8 nibpSys;         /* mmHg */
    u8 resp;            /* breaths/min */
    u8 alarmMask;       /* highest priority active at this sample */
} TrendSample_t;

/* ===================== Public API ===================== */
void TRD_Init(void);
void TRD_Sample(const Vitals_t *vitals);
void TRD_FlushToEEPROM(void);
void TRD_GetRamTrend(TrendSample_t *buffer, u16 *count);
void TRD_GetEepromTrend(TrendSample_t *buffer, u16 *count);
void TRD_Clear(void);

#endif /* TRENDS_H */
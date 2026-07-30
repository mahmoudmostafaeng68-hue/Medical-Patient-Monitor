/*
 * trends.c - Trend Buffers Implementation
 */

#include "trends.h"
#include "../hal/eeprom_spi.h"
#include "../src/config.h"
#include <string.h>

/* ===================== Static Variables ===================== */
static TrendSample_t g_ramTrend[TREND_RAM_DEPTH];
static u16 g_ramHead = 0;
static u16 g_ramCount = 0;

/* EEPROM addresses */
#define EEPROM_TREND_BASE  0x0040
#define EEPROM_TREND_SIZE  (TREND_EEP_DEPTH * sizeof(TrendSample_t))

static u16 g_eepromHead = 0; /* stored in EEPROM profile */

/* ===================== Private Helpers ===================== */
static u8 compress_temp(u16 tempCx10) {
    if (tempCx10 < 300) return 0;
    if (tempCx10 > 450) return 30;
    return (u8)((tempCx10 - 300) / 5);
}

static u16 decompress_temp(u8 compressed) {
    return (u16)(compressed * 5 + 300);
}

/* ===================== Public API ===================== */
void TRD_Init(void) {
    for (u16 i = 0; i < TREND_RAM_DEPTH; i++) {
        memset(&g_ramTrend[i], 0xFF, sizeof(TrendSample_t));
    }
    g_ramHead = 0;
    g_ramCount = 0;
    /* eepromHead will be loaded from profile */
}

void TRD_Sample(const Vitals_t *vitals) {
    TrendSample_t sample;
    sample.hr = (vitals->hrBpm > 250) ? 250 : (u8)vitals->hrBpm;
    sample.spo2 = vitals->spo2Pct;
    sample.tempX2Minus60 = compress_temp(vitals->tempCx10);
    sample.nibpSys = vitals->nibpSys;
    sample.resp = vitals->respBpm;
    sample.alarmMask = 0; /* will be set by alarm_mgr; we'll set it later, placeholder */

    g_ramTrend[g_ramHead] = sample;
    g_ramHead = (g_ramHead + 1) % TREND_RAM_DEPTH;
    if (g_ramCount < TREND_RAM_DEPTH) g_ramCount++;
}

void TRD_FlushToEEPROM(void) {
    /* Write the entire RAM trend to EEPROM history? No, we write one compressed sample every 10 min.
     * We'll take the latest sample from RAM and store it at EEPROM_TREND_BASE + (eepromHead * sizeof(TrendSample_t)).
     * eepromHead is maintained in profile.
     */
    if (g_ramCount == 0) return;
    u16 idx = (g_ramHead - 1) % TREND_RAM_DEPTH; /* most recent */
    TrendSample_t sample = g_ramTrend[idx];
    u16 addr = EEPROM_TREND_BASE + (g_eepromHead * sizeof(TrendSample_t));
    EEPROM_WritePage(addr, (const u8*)&sample, sizeof(TrendSample_t));
    g_eepromHead = (g_eepromHead + 1) % TREND_EEP_DEPTH;
    /* Save head to profile (will be done by profile save) */
}

void TRD_GetRamTrend(TrendSample_t *buffer, u16 *count) {
    u16 c = (g_ramCount < TREND_RAM_DEPTH) ? g_ramCount : TREND_RAM_DEPTH;
    *count = c;
    if (c == 0) return;
    u16 start = (g_ramHead - c) % TREND_RAM_DEPTH;
    for (u16 i = 0; i < c; i++) {
        u16 idx = (start + i) % TREND_RAM_DEPTH;
        buffer[i] = g_ramTrend[idx];
    }
}

void TRD_GetEepromTrend(TrendSample_t *buffer, u16 *count) {
    /* Read all valid EEPROM trend records */
    u16 c = 0;
    for (u16 i = 0; i < TREND_EEP_DEPTH; i++) {
        u16 addr = EEPROM_TREND_BASE + (i * sizeof(TrendSample_t));
        TrendSample_t sample;
        EEPROM_ReadBuffer(addr, (u8*)&sample, sizeof(TrendSample_t));
        if (sample.hr == 0xFF && sample.spo2 == 0xFF) break; /* assume erased */
        buffer[c++] = sample;
    }
    *count = c;
}

void TRD_Clear(void) {
    for (u16 i = 0; i < TREND_RAM_DEPTH; i++) {
        memset(&g_ramTrend[i], 0xFF, sizeof(TrendSample_t));
    }
    g_ramHead = 0;
    g_ramCount = 0;
    /* Clear EEPROM trend by writing 0xFF to all records */
    u8 ff = 0xFF;
    for (u16 i = 0; i < TREND_EEP_DEPTH; i++) {
        u16 addr = EEPROM_TREND_BASE + (i * sizeof(TrendSample_t));
        EEPROM_WriteByte(addr, 0xFF); /* just mark first byte; we'll check validity later */
    }
    g_eepromHead = 0;
}
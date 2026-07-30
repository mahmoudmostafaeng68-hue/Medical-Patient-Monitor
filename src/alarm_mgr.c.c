/*
 * alarm_mgr.c - Alarm Manager Implementation
 */

#include "alarm_mgr.h"
#include "../src/config.h"
#include "../src/console.h"

/* ===================== Alarm Table ===================== */
static const AlarmDef_t g_alarmTable[] = {
    /* 0 */ { "ASYSTOLE",      PRI_HIGH,   CLASS_PHYSIO,   400, 100, 1, VIT_IsAsystole },
    /* 1 */ { "HR HIGH",       PRI_HIGH,   CLASS_PHYSIO,   500, 100, 1, VIT_IsHRHigh },
    /* 2 */ { "HR LOW",        PRI_HIGH,   CLASS_PHYSIO,   500, 100, 1, VIT_IsHRLow },
    /* 3 */ { "SPO2 LOW",      PRI_HIGH,   CLASS_PHYSIO,  1000, 100, 1, VIT_IsSpo2Low },
    /* 4 */ { "APNEA",         PRI_HIGH,   CLASS_PHYSIO,  2000, 100, 1, VIT_IsApnea },
    /* 5 */ { "TEMP HIGH",     PRI_MEDIUM, CLASS_PHYSIO,  3000, 100, 1, VIT_IsTempHigh },
    /* 6 */ { "TEMP LOW",      PRI_MEDIUM, CLASS_PHYSIO,  3000, 100, 1, VIT_IsTempLow },
    /* 7 */ { "NIBP HIGH",     PRI_MEDIUM, CLASS_PHYSIO,   500, 100, 1, VIT_IsNIBPHigh },
    /* 8 */ { "NIBP LOW",      PRI_HIGH,   CLASS_PHYSIO,   500, 100, 1, VIT_IsNIBPLow },
    /* 9 */ { "RESP HIGH",     PRI_MEDIUM, CLASS_PHYSIO,  3000, 100, 1, VIT_IsRespHigh },
    /* 10*/ { "RESP LOW",      PRI_MEDIUM, CLASS_PHYSIO,  3000, 100, 1, VIT_IsRespLow },
    /* 11*/ { "ARRHYTHMIA",    PRI_MEDIUM, CLASS_PHYSIO,  1000, 100, 1, VIT_IsArrhythmia },
    /* 12*/ { "LEAD OFF",      PRI_MEDIUM, CLASS_TECHNICAL,100, 100, 1, VIT_IsLeadOff },
    /* 13*/ { "PROBE OFF",     PRI_MEDIUM, CLASS_TECHNICAL,100, 100, 1, VIT_IsProbeOff },
    /* 14*/ { "SENSOR FAULT",  PRI_MEDIUM, CLASS_TECHNICAL,500, 100, 1, VIT_IsSensorFault },
    /* 15*/ { "CODE BLUE",     PRI_HIGH,   CLASS_PHYSIO,     0, 100, 1, VIT_IsCodeBlue },
};
#define ALARM_COUNT (sizeof(g_alarmTable) / sizeof(g_alarmTable[0]))

/* ===================== Alarm States ===================== */
static AlarmState_t g_alarmState[ALARM_COUNT];
static Priority_t g_highestPriority = PRI_NONE;
static u16 g_activeMask = 0;
static u32 g_tickCounter = 0;

/* ===================== Private Helpers ===================== */
static void updatePriority(void) {
    g_highestPriority = PRI_NONE;
    g_activeMask = 0;
    for (u8 i = 0; i < ALARM_COUNT; i++) {
        if (g_alarmState[i].active || g_alarmState[i].latched) {
            g_activeMask |= (1 << i);
            if (g_alarmTable[i].priority > g_highestPriority) {
                g_highestPriority = g_alarmTable[i].priority;
            }
        }
    }
}

static void logAlarmEvent(u8 id, const char *event) {
    char buf[64];
    snprintf(buf, sizeof(buf), "!EVT,ALARM,%s,%d,%s",
             event, id, g_alarmTable[id].name);
    CON_SendEvent(buf);
}

/* ===================== Public API ===================== */
void ALM_Init(void) {
    for (u8 i = 0; i < ALARM_COUNT; i++) {
        g_alarmState[i].active = 0;
        g_alarmState[i].latched = 0;
        g_alarmState[i].silenced = 0;
        g_alarmState[i].escalated = 0;
        g_alarmState[i].acknowledged = 0;
        g_alarmState[i].onTimer = 0;
        g_alarmState[i].offTimer = 0;
        g_alarmState[i].silenceTimer = 0;
        g_alarmState[i].ageSeconds = 0;
    }
    g_highestPriority = PRI_NONE;
    g_activeMask = 0;
    g_tickCounter = 0;
}

void ALM_Evaluate(const Vitals_t *vitals) {
    g_tickCounter++;
    u8 anyChanged = 0;

    for (u8 i = 0; i < ALARM_COUNT; i++) {
        AlarmState_t *s = &g_alarmState[i];
        const AlarmDef_t *d = &g_alarmTable[i];
        u8 condition = d->condition(vitals);

        if (condition) {
            if (!s->active) {
                s->onTimer++;
                if (s->onTimer >= d->onDelayTicks) {
                    s->active = 1;
                    s->latched = d->latching;
                    s->ageSeconds = 0;
                    logAlarmEvent(i, "SET");
                    anyChanged = 1;
                }
            } else {
                s->ageSeconds++;
                /* Escalation: medium unacknowledged for 60s -> high */
                if (!s->acknowledged && d->priority == PRI_MEDIUM &&
                    s->ageSeconds >= ESCALATE_DEFAULT && !s->escalated) {
                    s->escalated = 1;
                    logAlarmEvent(i, "ESCALATE");
                    anyChanged = 1;
                }
            }
            s->offTimer = 0;
        } else {
            if (s->active) {
                s->offTimer++;
                if (s->offTimer >= d->offDelayTicks) {
                    if (s->latched && !s->acknowledged) {
                        /* keep latched */
                    } else {
                        s->active = 0;
                        s->latched = 0;
                        logAlarmEvent(i, "CLR");
                        anyChanged = 1;
                    }
                }
            }
        }
    }

    if (anyChanged) {
        updatePriority();
    }
}

void ALM_Silence(void) {
    if (g_highestPriority == PRI_NONE) return;
    for (u8 i = 0; i < ALARM_COUNT; i++) {
        if (g_alarmState[i].active) {
            g_alarmState[i].silenced = 1;
            g_alarmState[i].silenceTimer = SILENCE_DEFAULT * 100; /* 100 ticks/sec */
        }
    }
    CON_SendEvent("!EVT,ALARM,SILENCE");
}

void ALM_Acknowledge(u8 alarmId) {
    if (alarmId >= ALARM_COUNT) return;
    AlarmState_t *s = &g_alarmState[alarmId];
    if (s->latched) {
        s->acknowledged = 1;
        if (!s->active) {
            s->latched = 0;
        }
        logAlarmEvent(alarmId, "ACK");
        updatePriority();
    }
}

void ALM_AcknowledgeAll(void) {
    for (u8 i = 0; i < ALARM_COUNT; i++) {
        if (g_alarmState[i].latched) {
            ALM_Acknowledge(i);
        }
    }
}

Priority_t ALM_GetHighestPriority(void) {
    return g_highestPriority;
}

u16 ALM_GetActiveMask(void) {
    return g_activeMask;
}

const AlarmState_t* ALM_GetState(u8 alarmId) {
    if (alarmId >= ALARM_COUNT) return NULL;
    return &g_alarmState[alarmId];
}

const char* ALM_GetName(u8 alarmId) {
    if (alarmId >= ALARM_COUNT) return "UNKNOWN";
    return g_alarmTable[alarmId].name;
}

u8 ALM_IsTechnical(u8 alarmId) {
    if (alarmId >= ALARM_COUNT) return 0;
    return (g_alarmTable[alarmId].klass == CLASS_TECHNICAL);
}

u8 ALM_IsPhysiological(u8 alarmId) {
    if (alarmId >= ALARM_COUNT) return 0;
    return (g_alarmTable[alarmId].klass == CLASS_PHYSIO);
}

void ALM_Reset(void) {
    ALM_Init();
}
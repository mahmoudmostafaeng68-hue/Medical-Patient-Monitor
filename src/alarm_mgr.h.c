/*
 * alarm_mgr.h - Alarm Manager
 */

#ifndef ALARM_MGR_H
#define ALARM_MGR_H

#include "../lib/std_types.h"
#include "../src/vitals.h"

/* ===================== Alarm Definitions ===================== */
typedef struct {
    const char *name;
    Priority_t priority;
    AlarmClass_t klass;
    u16 onDelayTicks;
    u16 offDelayTicks;
    u8 latching;
    u8 (*condition)(const Vitals_t *v);
} AlarmDef_t;

typedef struct {
    u8 active      : 1;
    u8 latched     : 1;
    u8 silenced    : 1;
    u8 escalated   : 1;
    u8 acknowledged: 1;
    u16 onTimer;
    u16 offTimer;
    u16 silenceTimer;
    u16 ageSeconds;
} AlarmState_t;

/* ===================== Public API ===================== */
void ALM_Init(void);
void ALM_Evaluate(const Vitals_t *vitals);
void ALM_Silence(void);
void ALM_Acknowledge(u8 alarmId);
void ALM_AcknowledgeAll(void);
Priority_t ALM_GetHighestPriority(void);
u16 ALM_GetActiveMask(void);
const AlarmState_t* ALM_GetState(u8 alarmId);
const char* ALM_GetName(u8 alarmId);
u8 ALM_IsTechnical(u8 alarmId);
u8 ALM_IsPhysiological(u8 alarmId);
void ALM_Reset(void);

#endif /* ALARM_MGR_H */
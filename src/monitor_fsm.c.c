/*
 * monitor_fsm.c - Monitor State Machine Implementation
 */

#include "monitor_fsm.h"
#include "alarm_mgr.h"
#include "annunciator.h"
#include "vitals.h"
#include "trends.h"
#include "menu.h"
#include "console.h"
#include "hr_capture.h"
#include "../hal/lcd_i2c.h"
#include "../src/config.h"
#include <string.h>

/* ===================== Static Variables ===================== */
static MonState_t g_state = MON_INIT;
static u32 g_standbyTimer = 0;
static u32 g_silenceTimer = 0;
static u8 g_standbyReminder = 0;

/* ===================== Private Helpers ===================== */
static void lcd_update_monitoring(const Vitals_t *v) {
    char line1[17], line2[17];
    snprintf(line1, sizeof(line1), "HR%3u SpO2%3u%%", v->hrBpm, v->spo2Pct);
    if (v->leadOff) snprintf(line1, sizeof(line1), "HR--- SpO2---");
    if (v->probeOff) {
        /* SpO2 invalid */
        snprintf(line1, sizeof(line1), "HR%3u SpO2---", v->hrBpm);
    }
    snprintf(line2, sizeof(line2), "T%2u.%u %u/%u R%2u",
             v->tempCx10/10, v->tempCx10%10, v->nibpSys, v->nibpDia, v->respBpm);
    LCD_WriteStringAt(0, 0, line1);
    LCD_WriteStringAt(1, 0, line2);
}

static void lcd_update_alarm(const Vitals_t *v, u16 alarmMask) {
    /* Show alarm banner on line 2, alternating with vitals */
    static u8 toggle = 0;
    toggle ^= 1;
    if (toggle) {
        lcd_update_monitoring(v);
    } else {
        /* Show first active alarm */
        for (u8 i = 0; i < 16; i++) {
            if (alarmMask & (1 << i)) {
                const char *name = ALM_GetName(i);
                char buf[17];
                snprintf(buf, sizeof(buf), "!!%s!!", name);
                LCD_WriteStringAt(1, 0, buf);
                break;
            }
        }
    }
}

/* ===================== Public API ===================== */
void FSM_Init(void) {
    g_state = MON_INIT;
    g_standbyTimer = 0;
    g_silenceTimer = 0;
    g_standbyReminder = 0;
}

void FSM_Update(void) {
    const Vitals_t *v = VIT_GetCurrent();
    u16 alarmMask = ALM_GetActiveMask();
    Priority_t pri = ALM_GetHighestPriority();

    switch (g_state) {
        case MON_INIT:
            /* Self-test done, go to monitoring */
            g_state = MON_MONITORING;
            HRC_Start();
            LCD_Clear();
            LCD_WriteStringAt(0, 0, "Monitor Ready");
            break;

        case MON_MONITORING:
            if (pri != PRI_NONE) {
                g_state = MON_ALARM;
                ANN_SetPriority(pri);
                /* Log event */
                CON_SendEvent("!EVT,ALARM,SET");
            } else {
                ANN_SetPriority(PRI_NONE);
                lcd_update_monitoring(v);
            }
            break;

        case MON_ALARM:
            if (pri == PRI_NONE) {
                /* All alarms cleared, go back to monitoring */
                g_state = MON_MONITORING;
                ANN_SetPriority(PRI_NONE);
                ALM_AcknowledgeAll(); /* auto-ack if cleared */
                CON_SendEvent("!EVT,ALARM,CLR,ALL");
            } else {
                ANN_SetPriority(pri);
                lcd_update_alarm(v, alarmMask);
                /* Check escalation (handled in alarm_mgr) */
            }
            break;

        case MON_SILENCED:
            /* Silence timer counts down; handled in alarm_mgr, we just show remaining */
            {
                const AlarmState_t *s = ALM_GetState(0); /* any alarm */
                if (s && s->silenceTimer > 0) {
                    u16 rem = s->silenceTimer / 100; /* in seconds */
                    char buf[17];
                    snprintf(buf, sizeof(buf), "SIL %03u", rem);
                    LCD_WriteStringAt(0, 12, buf);
                }
            }
            if (pri == PRI_NONE) {
                g_state = MON_MONITORING;
                ANN_SetPriority(PRI_NONE);
            } else {
                ANN_SetPriority(pri);
                lcd_update_alarm(v, alarmMask);
            }
            break;

        case MON_STANDBY:
            g_standbyTimer++;
            if (g_standbyTimer % 6000 == 0) { /* every 60s */
                CON_SendEvent("!EVT,STANDBY,REMINDER");
                /* Chirp (handled by annunciator? We'll just blink a message) */
            }
            LCD_WriteStringAt(0, 0, "STANDBY");
            char buf[17];
            snprintf(buf, sizeof(buf), "Elapsed %lu s", g_standbyTimer/100);
            LCD_WriteStringAt(1, 0, buf);
            break;

        case MON_MENU:
            /* Menu renders itself; alarms still active */
            if (pri != PRI_NONE) {
                ANN_SetPriority(pri);
                lcd_update_alarm(v, alarmMask);
            } else {
                ANN_SetPriority(PRI_NONE);
            }
            break;

        case MON_ADMIT:
            /* Admission form */
            LCD_WriteStringAt(0, 0, "Admitting...");
            break;

        default: break;
    }
}

MonState_t FSM_GetState(void) {
    return g_state;
}

void FSM_SetState(MonState_t state) {
    g_state = state;
}

void FSM_ToggleStandby(void) {
    if (g_state == MON_STANDBY) {
        g_state = MON_MONITORING;
        HRC_Start();
        LCD_Clear();
        CON_SendEvent("!EVT,STANDBY,OFF");
    } else if (g_state == MON_MONITORING || g_state == MON_ALARM || g_state == MON_SILENCED) {
        g_state = MON_STANDBY;
        HRC_Stop();
        g_standbyTimer = 0;
        ALM_Reset(); /* clear all alarms when entering standby */
        ANN_SetPriority(PRI_NONE);
        CON_SendEvent("!EVT,STANDBY,ON");
    }
}

void FSM_Admit(const char *patientId, Profile_t profile) {
    /* Suspend monitoring, clear trends, load profile */
    g_state = MON_ADMIT;
    HRC_Stop();
    VIT_Reset();
    TRD_Clear();
    ALM_Reset();
    ANN_SetPriority(PRI_NONE);
    /* Load profile based on profile argument */
    /* (profile loading would set limit variables) */
    CON_SendEvent("!EVT,ADMIT");
    /* After admission, go to monitoring */
    g_state = MON_MONITORING;
    HRC_Start();
    LCD_Clear();
}
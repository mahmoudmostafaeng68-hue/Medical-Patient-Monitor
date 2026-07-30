/*
 * monitor_fsm.h - Monitor State Machine
 */

#ifndef MONITOR_FSM_H
#define MONITOR_FSM_H

#include "../lib/std_types.h"

/* ===================== Public API ===================== */
void FSM_Init(void);
void FSM_Update(void);
MonState_t FSM_GetState(void);
void FSM_SetState(MonState_t state);
void FSM_ToggleStandby(void);
void FSM_Admit(const char *patientId, Profile_t profile);

#endif /* MONITOR_FSM_H */
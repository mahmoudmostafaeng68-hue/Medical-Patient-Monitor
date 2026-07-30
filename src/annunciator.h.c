/*
 * annunciator.h - Alarm Annunciator (LEDs, Buzzer)
 */

#ifndef ANNUNCIATOR_H
#define ANNUNCIATOR_H

#include "../lib/std_types.h"

/* ===================== Public API ===================== */
void ANN_Init(void);
void ANN_SetPriority(Priority_t priority);
void ANN_Tick(void);    /* Called every 10ms */
void ANN_Mute(void);    /* Silences audio only */
void ANN_Unmute(void);
void ANN_SelfTest(void);
void ANN_SelfTestOff(void);
void ANN_UpdateNurseCall(u8 state); /* 1 = assert, 0 = release */

#endif /* ANNUNCIATOR_H */
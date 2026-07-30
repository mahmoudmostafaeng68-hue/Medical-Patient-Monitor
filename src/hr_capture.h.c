/*
 * hr_capture.h - Heart Rate Capture and Variability
 */

#ifndef HR_CAPTURE_H
#define HR_CAPTURE_H

#include "../lib/std_types.h"

/* ===================== Public API ===================== */
void HRC_Init(void);
void HRC_Start(void);
void HRC_Stop(void);
u16 HRC_GetBpm(void);
u16 HRC_GetHrvMs(void);
u8 HRC_IsAsystole(void);
void HRC_Reset(void);

/* Callbacks from ICU */
void HRC_OnCapture(u16 captureValue);
void HRC_OnOverflow(void);

#endif /* HR_CAPTURE_H */
/*
 * panel.h - Front Panel Button Handler
 */

#ifndef PANEL_H
#define PANEL_H

#include "../lib/std_types.h"

/* ===================== Button Identifiers ===================== */
#define PANEL_BTN_SILENCE  0
#define PANEL_BTN_MENU     1
#define PANEL_BTN_UP       2
#define PANEL_BTN_DOWN     3
#define PANEL_BTN_STANDBY  4
#define PANEL_BTN_CODEBLUE 5

/* ===================== Public API ===================== */
void Panel_Init(void);
void Panel_Update(void);
u8 Panel_GetButtonState(u8 button);      /* 1 if pressed now (debounced) */
u8 Panel_GetButtonEvent(u8 button);      /* 1 if button was just pressed (edge) */
void Panel_SetCallback(u8 button, void (*callback)(void));

#endif /* PANEL_H */
/*
 * menu.h - LCD Menu for Editing Alarm Limits
 */

#ifndef MENU_H
#define MENU_H

#include "../lib/std_types.h"

/* ===================== Public API ===================== */
void MENU_Init(void);
void MENU_Enter(void);
void MENU_Exit(void);
void MENU_Up(void);
void MENU_Down(void);
void MENU_Render(void);
u8 MENU_IsActive(void);
void MENU_SetCallback(void (*onExit)(void));

#endif /* MENU_H */
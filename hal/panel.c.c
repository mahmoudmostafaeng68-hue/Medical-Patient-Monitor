/*
 * panel.c - Front Panel Button Implementation
 */

#include "panel.h"
#include "../mcal/dio.h"
#include "../lib/bit_math.h"

/* ===================== Button Pin Mapping ===================== */
#define BTN_SILENCE_PORT  DIO_PORTC
#define BTN_SILENCE_PIN   DIO_PIN2
#define BTN_MENU_PORT     DIO_PORTC
#define BTN_MENU_PIN      DIO_PIN3
#define BTN_UP_PORT       DIO_PORTC
#define BTN_UP_PIN        DIO_PIN4
#define BTN_DOWN_PORT     DIO_PORTC
#define BTN_DOWN_PIN      DIO_PIN5
#define BTN_STANDBY_PORT  DIO_PORTC
#define BTN_STANDBY_PIN   DIO_PIN6
#define BTN_CODEBLUE_PORT DIO_PORTD
#define BTN_CODEBLUE_PIN  DIO_PIN2

/* ===================== Button State ===================== */
static u8 g_buttonStates[6] = {0};
static u8 g_buttonLastStates[6] = {0};
static void (*g_buttonCallbacks[6])(void) = { NULL };

static u8 read_button(u8 btn) {
    switch(btn) {
        case PANEL_BTN_SILENCE: return !DIO_GetPinValue(BTN_SILENCE_PORT, BTN_SILENCE_PIN);
        case PANEL_BTN_MENU:    return !DIO_GetPinValue(BTN_MENU_PORT, BTN_MENU_PIN);
        case PANEL_BTN_UP:      return !DIO_GetPinValue(BTN_UP_PORT, BTN_UP_PIN);
        case PANEL_BTN_DOWN:    return !DIO_GetPinValue(BTN_DOWN_PORT, BTN_DOWN_PIN);
        case PANEL_BTN_STANDBY: return !DIO_GetPinValue(BTN_STANDBY_PORT, BTN_STANDBY_PIN);
        case PANEL_BTN_CODEBLUE:return !DIO_GetPinValue(BTN_CODEBLUE_PORT, BTN_CODEBLUE_PIN);
        default: return 0;
    }
}

void Panel_Init(void) {
    /* Set all button pins as inputs with pull-ups */
    DIO_EnablePullUp(BTN_SILENCE_PORT, BTN_SILENCE_PIN);
    DIO_EnablePullUp(BTN_MENU_PORT, BTN_MENU_PIN);
    DIO_EnablePullUp(BTN_UP_PORT, BTN_UP_PIN);
    DIO_EnablePullUp(BTN_DOWN_PORT, BTN_DOWN_PIN);
    DIO_EnablePullUp(BTN_STANDBY_PORT, BTN_STANDBY_PIN);
    DIO_EnablePullUp(BTN_CODEBLUE_PORT, BTN_CODEBLUE_PIN);
    /* Initialize states */
    for (u8 i = 0; i < 6; i++) {
        g_buttonStates[i] = 0;
        g_buttonLastStates[i] = 0;
    }
}

void Panel_Update(void) {
    for (u8 i = 0; i < 6; i++) {
        g_buttonLastStates[i] = g_buttonStates[i];
        g_buttonStates[i] = read_button(i);
        /* Edge detection: if button just pressed and callback exists */
        if (g_buttonStates[i] && !g_buttonLastStates[i]) {
            if (g_buttonCallbacks[i]) g_buttonCallbacks[i]();
        }
    }
}

u8 Panel_GetButtonState(u8 button) {
    if (button > 5) return 0;
    return g_buttonStates[button];
}

u8 Panel_GetButtonEvent(u8 button) {
    if (button > 5) return 0;
    return (g_buttonStates[button] && !g_buttonLastStates[button]);
}

void Panel_SetCallback(u8 button, void (*callback)(void)) {
    if (button > 5) return;
    g_buttonCallbacks[button] = callback;
}
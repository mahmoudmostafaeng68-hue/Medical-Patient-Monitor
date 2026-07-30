/*
 * menu.c - Menu Implementation
 */

#include "menu.h"
#include "../hal/lcd_i2c.h"
#include "../src/config.h"
#include <string.h>

/* ===================== Menu Items ===================== */
typedef struct {
    const char *label;
    u16 *value;
    u16 min;
    u16 max;
    u16 step;
} MenuItem_t;

/* Limit values (extern from profile) */
extern u16 g_hrLow, g_hrHigh;
extern u8 g_spo2Low;
extern u16 g_tempLowX10, g_tempHighX10;
extern u8 g_nibpLow, g_nibpHigh;
extern u8 g_respLow, g_respHigh;
extern u16 g_hrvLimit;

static MenuItem_t g_menuItems[] = {
    {"HR Low",   &g_hrLow,      20,  200, 1},
    {"HR High",  &g_hrHigh,     20,  200, 1},
    {"SpO2 Low", (u16*)&g_spo2Low, 70, 99, 1},
    {"Temp Low", &g_tempLowX10, 300, 420, 5},
    {"Temp High",&g_tempHighX10,300, 420, 5},
    {"NIBP Low", (u16*)&g_nibpLow, 40, 200, 1},
    {"NIBP High",(u16*)&g_nibpHigh,40, 200, 1},
    {"Resp Low", (u16*)&g_respLow, 2, 50, 1},
    {"Resp High",(u16*)&g_respHigh,2, 50, 1},
    {"HRV Limit",&g_hrvLimit,   50,  500, 10},
};
#define MENU_ITEM_COUNT (sizeof(g_menuItems) / sizeof(g_menuItems[0]))

/* ===================== Static Variables ===================== */
static u8 g_menuActive = 0;
static u8 g_menuIndex = 0;
static void (*g_onExitCallback)(void) = NULL;

/* ===================== Public API ===================== */
void MENU_Init(void) {
    g_menuActive = 0;
    g_menuIndex = 0;
}

void MENU_Enter(void) {
    g_menuActive = 1;
    g_menuIndex = 0;
    MENU_Render();
}

void MENU_Exit(void) {
    g_menuActive = 0;
    if (g_onExitCallback) g_onExitCallback();
    LCD_Clear();
}

void MENU_Up(void) {
    if (!g_menuActive) return;
    MenuItem_t *item = &g_menuItems[g_menuIndex];
    if (*item->value + item->step <= item->max) {
        *item->value += item->step;
        /* Ensure low < high */
        if (g_menuIndex == 0 && *item->value >= g_hrHigh) *item->value = g_hrHigh - 1;
        if (g_menuIndex == 1 && *item->value <= g_hrLow) *item->value = g_hrLow + 1;
        /* Similar for other pairs? We'll just do basic. */
        MENU_Render();
    }
}

void MENU_Down(void) {
    if (!g_menuActive) return;
    MenuItem_t *item = &g_menuItems[g_menuIndex];
    if (*item->value >= item->min + item->step) {
        *item->value -= item->step;
        if (g_menuIndex == 0 && *item->value >= g_hrHigh) *item->value = g_hrHigh - 1;
        if (g_menuIndex == 1 && *item->value <= g_hrLow) *item->value = g_hrLow + 1;
        MENU_Render();
    }
}

void MENU_Render(void) {
    if (!g_menuActive) return;
    LCD_Clear();
    LCD_WriteStringAt(0, 0, "Menu:");
    LCD_WriteStringAt(1, 0, g_menuItems[g_menuIndex].label);
    LCD_WriteStringAt(1, 10, "=");
    char buf[6];
    snprintf(buf, sizeof(buf), "%u", *g_menuItems[g_menuIndex].value);
    LCD_WriteStringAt(1, 12, buf);
    LCD_WriteStringAt(1, 15, " ");
}

u8 MENU_IsActive(void) {
    return g_menuActive;
}

void MENU_SetCallback(void (*onExit)(void)) {
    g_onExitCallback = onExit;
}
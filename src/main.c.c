/*
 * main.c - Medical Patient Monitor Main Application
 */

#include "../src/config.h"
#include "../lib/std_types.h"
#include "../lib/bit_math.h"
#include "../src/alarm_mgr.h"
#include "../src/annunciator.h"
#include "../src/vitals.h"
#include "../src/hr_capture.h"
#include "../src/trends.h"
#include "../src/menu.h"
#include "../src/monitor_fsm.h"
#include "../src/console.h"
#include "../hal/lcd_i2c.h"
#include "../hal/eeprom_spi.h"
#include "../hal/panel.h"
#include "../mcal/dio.h"
#include "../mcal/adc.h"
#include "../mcal/timer.h"
#include "../mcal/icu.h"
#include "../mcal/exti.h"
#include "../mcal/usart.h"

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

/* ===================== Global Variables ===================== */
static volatile u32 g_systemTick = 0;
static volatile u8 g_tickFlag = 0;

/* Limit variables (used by menu and vitals) */
u16 g_hrLow = 50, g_hrHigh = 120;
u8 g_spo2Low = 90;
u16 g_tempLowX10 = 350, g_tempHighX10 = 380;
u8 g_nibpLow = 90, g_nibpHigh = 160;
u8 g_respLow = 8, g_respHigh = 30;
u16 g_hrvLimit = 200;

/* ===================== Timer0 ISR - 10ms Tick ===================== */
ISR(TIMER0_COMP_vect) {
    g_systemTick++;
    g_tickFlag = 1;
    ANN_Tick();
}

/* ===================== Main ===================== */
int main(void) {
    /* ---- 1. MCAL Initialization ---- */
    DIO_SetPinDirection(DIO_PORTB, DIO_PIN0, DIO_OUTPUT); /* High LED */
    DIO_SetPinDirection(DIO_PORTB, DIO_PIN1, DIO_OUTPUT); /* Med LED */
    DIO_SetPinDirection(DIO_PORTB, DIO_PIN2, DIO_OUTPUT); /* Low LED */
    DIO_SetPinDirection(DIO_PORTB, DIO_PIN3, DIO_OUTPUT); /* Beat LED */
    DIO_SetPinDirection(DIO_PORTD, DIO_PIN4, DIO_OUTPUT); /* Nurse call */
    DIO_SetPinDirection(DIO_PORTD, DIO_PIN7, DIO_OUTPUT); /* Buzzer */
    DIO_EnablePullUp(DIO_PORTC, DIO_PIN2);
    DIO_EnablePullUp(DIO_PORTC, DIO_PIN3);
    DIO_EnablePullUp(DIO_PORTC, DIO_PIN4);
    DIO_EnablePullUp(DIO_PORTC, DIO_PIN5);
    DIO_EnablePullUp(DIO_PORTC, DIO_PIN6);
    DIO_EnablePullUp(DIO_PORTD, DIO_PIN2);
    DIO_EnablePullUp(DIO_PORTD, DIO_PIN3);
    DIO_EnablePullUp(DIO_PORTD, DIO_PIN5);

    ADC_Init();
    TIM0_InitCTC(TIMER0_OCR);
    TIM0_SetCallback(ANN_Tick);
    ICU_Init();

    /* External interrupts for Code Blue and Lead Off */
    EXTI_Init();
    EXTI_Enable(EXTI_INT0, EXTI_MODE_FALLING);
    EXTI_SetCallback(EXTI_INT0, VIT_SetCodeBlue);
    EXTI_Enable(EXTI_INT1, EXTI_MODE_ANY);
    EXTI_SetCallback(EXTI_INT1, (void (*)(void))VIT_SetLeadOff);

    USART_Init(UART_BAUD);

    /* ---- 2. HAL Initialization ---- */
    LCD_Init();
    EEPROM_Init();
    Panel_Init();

    /* ---- 3. Application Initialization ---- */
    VIT_Init();
    HRC_Init();
    ALM_Init();
    ANN_Init();
    TRD_Init();
    MENU_Init();
    FSM_Init();
    CON_Init();

    /* ---- 4. Self Test ---- */
    ANN_SelfTest();
    _delay_ms(3000);
    ANN_SelfTestOff();

    /* ---- 5. Load Profile (placeholder) ---- */
    /* In real implementation, we'd load from EEPROM */

    /* ---- 6. Enable Interrupts ---- */
    sei();

    /* ---- 7. Main Super-Loop ---- */
    u32 lastTick = 0;
    u8 taskCounter = 0;

    while (1) {
        if (g_tickFlag) {
            g_tickFlag = 0;
            taskCounter++;

            /* T-1: Panel (10ms) */
            Panel_Update();

            /* T-2: FSM (10ms) */
            FSM_Update();

            /* T-4: Console (20ms) */
            if (taskCounter % 2 == 0) {
                CON_Parse();
            }

            /* T-6: Alarm evaluation (100ms) */
            if (taskCounter % 10 == 0) {
                const Vitals_t *v = VIT_GetCurrent();
                ALM_Evaluate(v);
                ANN_SetPriority(ALM_GetHighestPriority());
            }

            /* T-7: LCD (250ms) - handled in FSM */

            /* T-8: Fast vitals (500ms) */
            if (taskCounter % 50 == 0) {
                VIT_UpdateFast();
            }

            /* T-9: Slow vitals (1s) */
            if (taskCounter % 100 == 0) {
                VIT_UpdateSlow();
            }

            /* T-10: Telemetry (2s) */
            if (taskCounter % 200 == 0) {
                CON_SendFrame();
            }

            /* T-11: Trend sample (10s) */
            if (taskCounter % 1000 == 0) {
                TRD_Sample(VIT_GetCurrent());
            }

            /* T-12: EEPROM history (10min) */
            if (taskCounter % 60000 == 0) {
                TRD_FlushToEEPROM();
            }
        }
    }

    return 0;
}
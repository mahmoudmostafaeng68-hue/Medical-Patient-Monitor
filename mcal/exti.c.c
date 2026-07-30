/*
 * exti.c - External Interrupt Implementation
 */

#include "exti.h"
#include "../lib/bit_math.h"
#include <avr/io.h>
#include <avr/interrupt.h>

/* ===================== Callback Table ===================== */
static void (*g_exti_callback[3])(void) = { NULL, NULL, NULL };

/* ===================== Public API ===================== */
void EXTI_Init(void) {
    /* Disable all external interrupts initially */
    GICR &= ~((1 << INT0) | (1 << INT1) | (1 << INT2));
    /* Clear any pending flags */
    GIFR = (1 << INTF0) | (1 << INTF1) | (1 << INTF2);
}

void EXTI_Enable(u8 interrupt, u8 mode) {
    if (interrupt == EXTI_INT0) {
        /* Configure ISC00, ISC01 */
        CLR_BIT(MCUCR, ISC00);
        CLR_BIT(MCUCR, ISC01);
        switch(mode) {
            case EXTI_MODE_LOW:    break; /* already cleared */
            case EXTI_MODE_FALLING: CLR_BIT(MCUCR, ISC00); SET_BIT(MCUCR, ISC01); break;
            case EXTI_MODE_RISING:  SET_BIT(MCUCR, ISC00); CLR_BIT(MCUCR, ISC01); break;
            case EXTI_MODE_ANY:     SET_BIT(MCUCR, ISC00); SET_BIT(MCUCR, ISC01); break;
            default: return;
        }
        SET_BIT(GICR, INT0);
    }
    else if (interrupt == EXTI_INT1) {
        CLR_BIT(MCUCR, ISC10);
        CLR_BIT(MCUCR, ISC11);
        switch(mode) {
            case EXTI_MODE_LOW:    break;
            case EXTI_MODE_FALLING: CLR_BIT(MCUCR, ISC10); SET_BIT(MCUCR, ISC11); break;
            case EXTI_MODE_RISING:  SET_BIT(MCUCR, ISC10); CLR_BIT(MCUCR, ISC11); break;
            case EXTI_MODE_ANY:     SET_BIT(MCUCR, ISC10); SET_BIT(MCUCR, ISC11); break;
            default: return;
        }
        SET_BIT(GICR, INT1);
    }
    else if (interrupt == EXTI_INT2) {
        /* INT2 is edge-triggered; mode is selected by ISC2 bit in MCUCSR */
        if (mode == EXTI_MODE_RISING)
            SET_BIT(MCUCSR, ISC2);
        else if (mode == EXTI_MODE_FALLING)
            CLR_BIT(MCUCSR, ISC2);
        else
            return; /* only rising/falling supported for INT2 */
        SET_BIT(GICR, INT2);
    }
}

void EXTI_Disable(u8 interrupt) {
    if (interrupt == EXTI_INT0) CLR_BIT(GICR, INT0);
    else if (interrupt == EXTI_INT1) CLR_BIT(GICR, INT1);
    else if (interrupt == EXTI_INT2) CLR_BIT(GICR, INT2);
}

void EXTI_SetCallback(u8 interrupt, void (*callback)(void)) {
    if (interrupt <= EXTI_INT2)
        g_exti_callback[interrupt] = callback;
}

/* ===================== ISRs ===================== */
ISR(INT0_vect) {
    if (g_exti_callback[EXTI_INT0]) g_exti_callback[EXTI_INT0]();
}

ISR(INT1_vect) {
    if (g_exti_callback[EXTI_INT1]) g_exti_callback[EXTI_INT1]();
}

ISR(INT2_vect) {
    if (g_exti_callback[EXTI_INT2]) g_exti_callback[EXTI_INT2]();
}
/*
 * adc.c - ADC Implementation
 */

#include "adc.h"
#include "../lib/bit_math.h"
#include <avr/io.h>

static u16 g_adcValues[8] = {0};

void ADC_Init(void) {
    /* AVCC reference, right-adjusted result */
    ADMUX = (1 << REFS0);
    /* Enable ADC, prescaler 64 -> 125 kHz @ 8MHz (50-200 kHz recommended) */
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1);
}

u16 ADC_ReadChannel(u8 channel) {
    if (channel > 7) return 0;
    /* Select channel */
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);
    /* Start conversion */
    SET_BIT(ADCSRA, ADSC);
    /* Wait for completion */
    while (GET_BIT(ADCSRA, ADIF) == 0);
    /* Read result */
    u16 result = ADC;
    g_adcValues[channel] = result;
    return result;
}

u16 ADC_GetLastValue(u8 channel) {
    if (channel > 7) return 0;
    return g_adcValues[channel];
}

void ADC_StartConversion(u8 channel) {
    if (channel > 7) return;
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F);
    SET_BIT(ADCSRA, ADSC);
}

u8 ADC_IsConversionComplete(void) {
    return GET_BIT(ADCSRA, ADIF);
}

u16 ADC_GetResult(void) {
    return ADC;
}
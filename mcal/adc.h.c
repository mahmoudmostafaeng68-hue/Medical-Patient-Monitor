/*
 * adc.h - Analog-to-Digital Converter Driver
 */

#ifndef ADC_H
#define ADC_H

#include "../lib/std_types.h"

/* ===================== Channel Definitions ===================== */
#define ADC_CH0     0
#define ADC_CH1     1
#define ADC_CH2     2
#define ADC_CH3     3
#define ADC_CH4     4
#define ADC_CH5     5
#define ADC_CH6     6
#define ADC_CH7     7

/* ===================== Public API ===================== */
void ADC_Init(void);
u16 ADC_ReadChannel(u8 channel);
u16 ADC_GetLastValue(u8 channel);
void ADC_StartConversion(u8 channel);
u8  ADC_IsConversionComplete(void);
u16 ADC_GetResult(void);

#endif /* ADC_H */
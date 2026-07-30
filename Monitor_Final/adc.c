#include "adc.h"

void ADC_Init(void) {
    ADMUX = (1<<REFS0); // استخدام جهد 5 فولت (AVCC)
    // تفعيل الـ ADC مع معامل قسمة 128
    ADCSRA = (1<<ADEN) | (1<<ADPS2) | (1<<ADPS1) | (1<<ADPS0); 
}

uint16_t ADC_Read(uint8_t channel) {
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F); // اختيار القناة (مثلاً A0)
    ADCSRA |= (1<<ADSC); // بدء التحويل
    while(ADCSRA & (1<<ADSC)); // الانتظار حتى الانتهاء
    return ADC;
}
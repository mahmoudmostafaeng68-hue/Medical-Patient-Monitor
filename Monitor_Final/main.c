#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>
#include "lcd.h"
#include "adc.h"

int main(void) {
    char buffer[10];
    
    // تهيئة الشاشة ومحول الإشارة
    LCD_Init();
    ADC_Init();
    
    // تهيئة الليدات (حسب رسمتك القديمة على بورت B)
    DDRB |= (1<<0) | (1<<1) | (1<<2); 

    LCD_SetCursor(0, 0);
    LCD_String("Patient Monitor");
    _delay_ms(2000);
    LCD_Clear();

    while(1) {
        // قراءة حساس النبض من المقاومة المتغيرة (A0)
        uint16_t adc_value = ADC_Read(0); 
        
        // تحويل قراءة الـ ADC لنسبة نبضات منطقية (من 40 لـ 190) للتجربة
        uint16_t heart_rate = (adc_value * 150) / 1023 + 40; 

        // عرض النبض على الشاشة
        LCD_SetCursor(0, 0);
        LCD_String("Heart Rate: ");
        itoa(heart_rate, buffer, 10);
        LCD_String(buffer);
        LCD_String(" bpm   ");

        // نظام الإنذار (تشغيل الليدات)
        PORTB &= ~((1<<0) | (1<<1) | (1<<2)); // إطفاء كل الليدات أولاً
        
        if(heart_rate > 120) {
            PORTB |= (1<<0); // نبض سريع (إضاءة ليد الخطر)
        } else if (heart_rate < 50) {
            PORTB |= (1<<2); // نبض بطيء (إضاءة ليد الخطر)
        } else {
            PORTB |= (1<<1); // نبض طبيعي (إضاءة ليد الأمان)
        }

        _delay_ms(500); // تحديث القراءة كل نصف ثانية
    }
    return 0;
}
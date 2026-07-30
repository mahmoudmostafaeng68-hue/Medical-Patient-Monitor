#include "lcd.h"

void LCD_Enable(void) {
    LCD_PORT |= (1 << EN);
    _delay_us(1);
    LCD_PORT &= ~(1 << EN);
    _delay_ms(2);
}

void LCD_Command(unsigned char cmd) {
    LCD_PORT = (LCD_PORT & 0x0F) | (cmd & 0xF0);
    LCD_PORT &= ~(1 << RS);
    LCD_Enable();
    LCD_PORT = (LCD_PORT & 0x0F) | (cmd << 4);
    LCD_Enable();
}

void LCD_Char(unsigned char data) {
    LCD_PORT = (LCD_PORT & 0x0F) | (data & 0xF0);
    LCD_PORT |= (1 << RS);
    LCD_Enable();
    LCD_PORT = (LCD_PORT & 0x0F) | (data << 4);
    LCD_Enable();
}

void LCD_String(char *str) {
    int i = 0;
    while(str[i] != '\0') {
        LCD_Char(str[i]);
        i++;
    }
}

void LCD_Clear(void){
    LCD_Command(0x01);
    _delay_ms(2);
}

void LCD_SetCursor(unsigned char row, unsigned char col){
    unsigned char pos[2] = {0x80, 0xC0};
    LCD_Command(pos[row] + col);
}

void LCD_Init(void) {
    LCD_DIR = 0xFF; // بورت D كله خرج
    _delay_ms(50);  // انتظار استقرار الجهد

    // التسلسل المعياري لإجبار الشاشة على الدخول في وضع 4-bit بأمان تام
    LCD_Command(0x33);
    _delay_us(4500);
    LCD_Command(0x32);
    _delay_us(4500);

    LCD_Command(0x28); // 4-bit mode, 2 lines, 5x7 font
    LCD_Command(0x0C); // Display ON, cursor OFF
    LCD_Command(0x06); // Increment cursor
    LCD_Clear();       // مسح الشاشة
}
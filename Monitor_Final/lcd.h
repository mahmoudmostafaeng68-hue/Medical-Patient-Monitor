#ifndef LCD_H
#define LCD_H

#define F_CPU 8000000UL // <--- ضروري جداً لضبط التأخيرات في ملف lcd.c

#include <avr/io.h>
#include <util/delay.h>

// توصيلات الشاشة على بورت D
#define LCD_PORT PORTD
#define LCD_DIR  DDRD
#define RS 0
#define EN 1

void LCD_Init(void);
void LCD_Command(unsigned char cmd);
void LCD_Char(unsigned char data);
void LCD_String(char *str);
void LCD_Clear(void);
void LCD_SetCursor(unsigned char row, unsigned char col);

#endif
/*
 * lcd_i2c.h - LCD Driver via I2C (PCF8574)
 */

#ifndef LCD_I2C_H
#define LCD_I2C_H

#include "../lib/std_types.h"

/* ===================== Public API ===================== */
void LCD_Init(void);
void LCD_Cmd(u8 cmd);
void LCD_Data(u8 data);
void LCD_WriteString(const char *str);
void LCD_WriteStringAt(u8 row, u8 col, const char *str);
void LCD_Clear(void);
void LCD_SetCursor(u8 row, u8 col);
void LCD_WriteChar(u8 c);
void LCD_WriteNum(u16 num);
void LCD_WriteNumWithLeadingZeros(u16 num, u8 digits);

#endif /* LCD_I2C_H */
/*
 * lcd_i2c.c - LCD I2C Implementation (4-bit mode via PCF8574)
 */

#include "lcd_i2c.h"
#include "../mcal/i2c.h"
#include "../lib/bit_math.h"
#include "../lib/bit_math.h"
#include <util/delay.h>

/* LCD I2C address (PCF8574 typical 0x27 or 0x3F) */
#define LCD_I2C_ADDR  0x27

/* PCF8574 bit assignments for LCD */
#define LCD_RS  0
#define LCD_RW  1
#define LCD_EN  2
#define LCD_BL  3  /* backlight, we'll keep on */
#define LCD_D4  4
#define LCD_D5  5
#define LCD_D6  6
#define LCD_D7  7

/* Private helper functions */
static void lcd_i2c_write_nibble(u8 data, u8 rs);
static void lcd_i2c_write_byte(u8 data, u8 rs);
static void lcd_i2c_pulse_enable(u8 data);

void LCD_Init(void) {
    I2C_Init(100000UL);
    _delay_ms(50);
    /* Initialization sequence in 4-bit mode */
    /* Step 1: Wait >15ms after VCC */
    _delay_ms(20);
    /* Step 2: Send 0x30 (function set 8-bit) three times */
    lcd_i2c_write_nibble(0x30, 0);
    _delay_ms(5);
    lcd_i2c_write_nibble(0x30, 0);
    _delay_us(150);
    lcd_i2c_write_nibble(0x30, 0);
    _delay_ms(5);
    /* Step 3: Set to 4-bit mode */
    lcd_i2c_write_nibble(0x20, 0); /* 0x20 = function set 4-bit */
    _delay_ms(5);
    /* Now send full commands */
    LCD_Cmd(0x28); /* 4-bit, 2 lines, 5x8 dots */
    LCD_Cmd(0x0C); /* Display ON, cursor OFF, blink OFF */
    LCD_Cmd(0x06); /* Entry mode: increment, no shift */
    LCD_Cmd(0x01); /* Clear display */
    _delay_ms(2);
}

void LCD_Cmd(u8 cmd) {
    lcd_i2c_write_byte(cmd, 0);
}

void LCD_Data(u8 data) {
    lcd_i2c_write_byte(data, 1);
}

void LCD_WriteString(const char *str) {
    while (*str) {
        LCD_Data(*str++);
    }
}

void LCD_WriteStringAt(u8 row, u8 col, const char *str) {
    LCD_SetCursor(row, col);
    LCD_WriteString(str);
}

void LCD_Clear(void) {
    LCD_Cmd(0x01);
    _delay_ms(2);
}

void LCD_SetCursor(u8 row, u8 col) {
    u8 address;
    if (row == 0) address = 0x80 + col;
    else address = 0xC0 + col;
    LCD_Cmd(address);
}

void LCD_WriteChar(u8 c) {
    LCD_Data(c);
}

void LCD_WriteNum(u16 num) {
    char buf[6];
    snprintf(buf, sizeof(buf), "%u", num);
    LCD_WriteString(buf);
}

void LCD_WriteNumWithLeadingZeros(u16 num, u8 digits) {
    char buf[10];
    snprintf(buf, sizeof(buf), "%0*u", digits, num);
    LCD_WriteString(buf);
}

/* ===================== Private Functions ===================== */
static void lcd_i2c_write_nibble(u8 data, u8 rs) {
    /* data: lower nibble contains bits for D4-D7 */
    u8 val = (data & 0x0F) << 4; /* shift to D4-D7 bits */
    val |= (1 << LCD_BL); /* backlight on */
    if (rs) val |= (1 << LCD_RS);
    /* Send data with EN low, then pulse EN */
    I2C_Start();
    I2C_WriteByte(LCD_I2C_ADDR << 1);
    I2C_WriteByte(val & 0xFF);  /* EN low */
    I2C_Stop();
    /* Pulse enable */
    val |= (1 << LCD_EN);
    I2C_Start();
    I2C_WriteByte(LCD_I2C_ADDR << 1);
    I2C_WriteByte(val & 0xFF);  /* EN high */
    I2C_Stop();
    _delay_us(1);
    val &= ~(1 << LCD_EN);
    I2C_Start();
    I2C_WriteByte(LCD_I2C_ADDR << 1);
    I2C_WriteByte(val & 0xFF);  /* EN low */
    I2C_Stop();
    _delay_us(100);
}

static void lcd_i2c_write_byte(u8 data, u8 rs) {
    lcd_i2c_write_nibble(data >> 4, rs);
    lcd_i2c_write_nibble(data & 0x0F, rs);
}
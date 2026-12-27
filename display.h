#ifndef DISPLAY_H
#define DISPLAY_H

#include <xc.h>
#include <stdint.h>

#define LCD_RS          LATDbits.LATD0
#define LCD_E           LATDbits.LATD1
#define LCD_D4          LATDbits.LATD2
#define LCD_D5          LATDbits.LATD3
#define LCD_D6          LATDbits.LATD4
#define LCD_D7          LATDbits.LATD5

#define SEG7_DIG1_LAT   LATFbits.LATF0
#define SEG7_DIG2_LAT   LATFbits.LATF1

void display_init(void);
void lcd_clear(void);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_print(const char *str);
void lcd_show_lines(const char *l1, const char *l2);
void seg7_set_value(uint8_t value);
void seg7_refresh_isr(void);

#endif

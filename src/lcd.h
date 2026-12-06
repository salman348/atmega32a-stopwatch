#ifndef LCD_H
#define LCD_H

/*
 * Simple HD44780 16x2 LCD driver, 4-bit mode.
 *
 *   RS -> PA0
 *   EN -> PA1
 *   D4 -> PA4
 *   D5 -> PA5
 *   D6 -> PA6
 *   D7 -> PA7
 *   RW -> GND
 */

void lcd_init(void);
void lcd_cmd(unsigned char cmd);
void lcd_char(char c);
void lcd_print(const char *s);
void lcd_goto(unsigned char row, unsigned char col);
void lcd_clear(void);

#endif

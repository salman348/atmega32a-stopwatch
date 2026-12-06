#define F_CPU 11059200UL

#include <avr/io.h>
#include <util/delay.h>
#include "lcd.h"

#define LCD_PORT PORTA
#define LCD_DDR  DDRA
#define RS PA0
#define EN PA1

static void lcd_pulse(void)
{
    LCD_PORT |=  (1 << EN);
    _delay_us(1);
    LCD_PORT &= ~(1 << EN);
    _delay_us(100);
}

static void lcd_nibble(unsigned char n)
{
    LCD_PORT = (LCD_PORT & 0x0F) | (n & 0xF0);  /* high 4 bits on PA4..PA7 */
    lcd_pulse();
}

static void lcd_send(unsigned char data, unsigned char is_char)
{
    if (is_char) LCD_PORT |=  (1 << RS);
    else         LCD_PORT &= ~(1 << RS);

    lcd_nibble(data);        /* high nibble */
    lcd_nibble(data << 4);   /* low nibble  */
}

void lcd_cmd(unsigned char cmd) { lcd_send(cmd, 0); _delay_ms(2); }
void lcd_char(char c)           { lcd_send(c, 1); }

void lcd_print(const char *s)
{
    while (*s)
        lcd_char(*s++);
}

void lcd_goto(unsigned char row, unsigned char col)
{
    lcd_cmd((row == 0 ? 0x80 : 0xC0) + col);
}

void lcd_clear(void) { lcd_cmd(0x01); }

void lcd_init(void)
{
    LCD_DDR = 0xF3;          /* PA0, PA1, PA4..PA7 as outputs */
    _delay_ms(50);

    LCD_PORT &= ~(1 << RS);
    lcd_nibble(0x30); _delay_ms(5);
    lcd_nibble(0x30); _delay_us(150);
    lcd_nibble(0x30);
    lcd_nibble(0x20);        /* switch to 4-bit mode */

    lcd_cmd(0x28);           /* 4-bit, 2 lines, 5x8 font */
    lcd_cmd(0x0C);           /* display on, cursor off   */
    lcd_cmd(0x06);           /* auto-increment cursor    */
    lcd_clear();
}

/*
 * ATmega32A Stopwatch
 * -------------------
 * Shows elapsed time as MM:SS.hh on a 16x2 LCD.
 *
 * Clock   : 11.0592 MHz crystal
 * Buttons : PD2 = Start/Stop, PD3 = Reset (to GND, internal pull-ups)
 * LEDs    : PB0 = Running, PB1 = Stopped
 * LCD     : 4-bit mode on PORTA (see lcd.h)
 *
 * Timer1 in CTC mode gives one interrupt every 10 ms:
 *   11 059 200 / 64 = 172 800 Hz  ->  172 800 * 0.01 = 1728 counts
 */

#define F_CPU 11059200UL

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "lcd.h"

volatile unsigned long hundredths = 0;   /* time in 1/100 s */
volatile unsigned char running   = 0;

ISR(TIMER1_COMPA_vect)
{
    if (running)
        hundredths++;
}

static void timer1_init(void)
{
    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS11) | (1 << CS10); /* CTC, prescaler 64 */
    OCR1A  = 1727;                                      /* 10 ms */
    TIMSK |= (1 << OCIE1A);
}

static void leds_update(void)
{
    if (running) {
        PORTB |=  (1 << PB0);
        PORTB &= ~(1 << PB1);
    } else {
        PORTB &= ~(1 << PB0);
        PORTB |=  (1 << PB1);
    }
}

static void show_time(unsigned long t)
{
    unsigned int min = t / 6000;
    unsigned int sec = (t / 100) % 60;
    unsigned int hun = t % 100;

    lcd_goto(1, 4);
    lcd_char('0' + (min / 10) % 10);
    lcd_char('0' + min % 10);
    lcd_char(':');
    lcd_char('0' + sec / 10);
    lcd_char('0' + sec % 10);
    lcd_char('.');
    lcd_char('0' + hun / 10);
    lcd_char('0' + hun % 10);
}

int main(void)
{
    /* LEDs as outputs */
    DDRB  |= (1 << PB0) | (1 << PB1);

    /* Buttons as inputs with pull-ups */
    DDRD  &= ~((1 << PD2) | (1 << PD3));
    PORTD |=  (1 << PD2) | (1 << PD3);

    lcd_init();
    lcd_goto(0, 3);
    lcd_print("STOPWATCH");

    timer1_init();
    leds_update();
    sei();

    while (1) {
        /* Start / Stop */
        if (!(PIND & (1 << PD2))) {
            _delay_ms(30);                       /* debounce */
            if (!(PIND & (1 << PD2))) {
                running = !running;
                leds_update();
                while (!(PIND & (1 << PD2)));    /* wait for release */
            }
        }

        /* Reset */
        if (!(PIND & (1 << PD3))) {
            _delay_ms(30);
            if (!(PIND & (1 << PD3))) {
                cli();
                running = 0;
                hundredths = 0;
                sei();
                leds_update();
                while (!(PIND & (1 << PD3)));
            }
        }

        /* Read the counter safely (it is 4 bytes, ISR may change it) */
        cli();
        unsigned long t = hundredths;
        sei();

        show_time(t);
        _delay_ms(20);
    }
}

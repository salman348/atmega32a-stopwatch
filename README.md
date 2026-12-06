# ATmega32A Stopwatch

A simple digital stopwatch built on the **ATmega32A** microcontroller.
It shows elapsed time as `MM:SS.hh` (minutes, seconds, hundredths) on a 16x2 LCD,
with Start/Stop and Reset buttons and two status LEDs.

## Features

- 10 ms resolution using Timer1 in CTC mode (interrupt-driven)
- Start/Stop and Reset push buttons with software debounce
- Green LED = running, Red LED = stopped
- Counts up to 99:59.99
- Small, readable C code with no external libraries

## Hardware

| Part | Qty |
|------|-----|
| ATmega32A | 1 |
| 11.0592 MHz crystal + 2 × 22 pF capacitors | 1 |
| 16x2 LCD (HD44780) | 1 |
| 10 kΩ potentiometer (LCD contrast) | 1 |
| Push buttons | 2 |
| LEDs (green, red) + 2 × 330 Ω resistors | 2 |
| 10 kΩ resistor (RESET pull-up) | 1 |
| 5 V supply | 1 |

## Wiring

| Signal | ATmega32A pin |
|--------|---------------|
| LCD RS | PA0 |
| LCD EN | PA1 |
| LCD D4–D7 | PA4–PA7 |
| LCD RW | GND |
| Start/Stop button | PD2 → GND |
| Reset button | PD3 → GND |
| Running LED | PB0 → 330 Ω → GND |
| Stopped LED | PB1 → 330 Ω → GND |
| Crystal | XTAL1 / XTAL2 |

The buttons use the chip's internal pull-up resistors, so no external resistors are needed.

## How the timing works

Timer1 runs in CTC mode with a prescaler of 64:

$$
f_{timer} = \frac{11\,059\,200}{64} = 172\,800 \text{ Hz}
$$

$$
OCR1A = 172\,800 \times 0.01 - 1 = 1727
$$

So the compare interrupt fires every **10 ms**, and each interrupt adds one hundredth of a second.

## Build and flash

You need `avr-gcc` and `avrdude` (or Microchip Studio).

```bash
make          # builds stopwatch.hex
make flash    # flashes with a USBasp programmer
```

**Fuses:** set the clock source to an external crystal (e.g. `lfuse = 0xFF`, `hfuse = 0xD9`).
Check the fuse values with a fuse calculator before writing them.

## Project structure

```
atmega32a-stopwatch/
├── src/
│   ├── main.c    # stopwatch logic, timer, buttons, LEDs
│   ├── lcd.c     # 4-bit HD44780 LCD driver
│   └── lcd.h
├── Makefile
├── LICENSE
└── README.md
```

## Author

Salman Ahmed Talaat Salah — Mechatronics Engineer

## License

MIT — see [LICENSE](LICENSE).

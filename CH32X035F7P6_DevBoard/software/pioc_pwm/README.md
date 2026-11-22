# PIOC Example: PWM LED Fading
The timer 0 of the PIOC generates an 8-bit PWM signal on IO0 (PC18) in pulse width modulator mode. The host sends a new duty cycle every 4ms via CTRL_WR (`PIOC_write()`), the PIOC program writes it into the timer. The LED on PC18 fades in and out, the LED on PB1 toggles at each change of direction.

Since the timer initial value register can only be written by the PIOC itself, this small program (14 instructions) is a good example of the command interface between host and PIOC.

## Wiring
| Pin | Connection |
|:-|:-|
| PC18 (PIOC IO0) | LED with series resistor (e.g. 470R) to GND |
| PB1 | LED of the development board (toggles at each change of direction) |

## PIOC Program (src/pwm.asm)
| Interface | Description |
|:-|:-|
| DATA_REG0 | Timer prescaler 0..7 (F_CPU/1024, /256, /64, /16, /8, /4, /2, /1), PWM frequency = timer clock / 256 |
| CTRL_WR | Duty cycle 0..255 (high time = duty/256) |

With the default prescaler 3 (F_CPU/16) the PWM frequency is 11.7kHz at 48MHz. After changing *pwm.asm*, run `make pioc` to create *pwm.h* again.

## Compiling and Uploading
Press and hold the BOOT button while connecting the board via USB, then run `make flash`. The debug interface (SWD) is disabled by the firmware since PC18 is used by the PIOC.

# PIOC Example: Blink with Interrupt
The PIOC toggles its pin IO0 (PC18) on its own. The host only sets the blink period in the data registers of the PIOC and starts the program. After each toggle, the PIOC writes the new pin state to CTRL_RD and requests an interrupt. The interrupt service routine (`PIOC_ISR`) reads the state and mirrors it to the LED on PB1. Every 4 seconds the host changes the period in the data registers, which the PIOC program reads again after each half period.

## Wiring
| Pin | Connection |
|:-|:-|
| PC18 (PIOC IO0) | LED with series resistor (e.g. 470R) to GND (optional) |
| PB1 | LED of the development board (shows the state reported by the PIOC) |

## PIOC Program (src/blink.asm)
| Interface | Description |
|:-|:-|
| DATA_REG0/1 | Half period in milliseconds (16-bit) |
| DATA_REG2/3 | Delay loop count for one millisecond: (F_CPU/1000 - 17) / 8 |
| CTRL_WR | Any value starts blinking |
| CTRL_RD + INT_REQ | New state of IO0 after each toggle (the PIOC clears INT_REQ when the host has read CTRL_RD) |

The delay loop takes exactly 8 clock cycles per run with a 16-bit counter, so the timing only depends on F_CPU. After changing *blink.asm*, run `make pioc` to create *blink.h* again.

## Compiling and Uploading
Press and hold the BOOT button while connecting the board via USB, then run `make flash`. The debug interface (SWD) is disabled by the firmware since PC18 is used by the PIOC.

# PIOC Example: UART Transmitter
The PIOC works as an additional UART transmitter (8N1) using the *uart_pioc* library. Once per second, the example sends a line with a counter with 115200 BAUD on IO1 (PC19). The LED on PB1 toggles with each line.

## Wiring
| Pin | Connection |
|:-|:-|
| PC19 (PIOC IO1) | RXD of a USB-to-serial converter (same voltage level as VDD) |
| GND | GND of the USB-to-serial converter |
| PB1 | LED of the development board |

Open a serial monitor with 115200 BAUD, e.g. `screen /dev/ttyUSB0 115200`.

## Library uart_pioc
The PIOC program generates the start, data and stop bits with a delay loop (bit time = multiple of 8 clock cycles, e.g. 416 instead of 416.67 cycles at 115200 BAUD and 48MHz). The host writes the bytes into CTRL_WR, which works as a one-byte buffer: the next byte can be written as soon as the PIOC has started sending the previous one. The functions have the same names as those of the UART library with the prefix `PUART_` (`PUART_init()`, `PUART_write()`, `PUART_writeBuffer()`, `PUART_ready()`, `PUART_completed()`, `PUART_setBAUD()` and the print functions, which are activated in *src/uart_pioc.h* with `PUART_PRINT`). The TX pin (IO0 or IO1) is set with `PUART_PIN`.

## Compiling and Uploading
Press and hold the BOOT button while connecting the board via USB, then run `make flash`. The debug interface (SWD) is disabled by the firmware since PC19 is used by the PIOC.

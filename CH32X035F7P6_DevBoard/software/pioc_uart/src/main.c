// ===================================================================================
// Project:   PIOC Example: UART Transmitter for CH32X035/X034/X033
// Version:   v1.0
// Year:      2026
// Author:    Stefan Wagner
// Github:    https://github.com/wagiminator
// EasyEDA:   https://easyeda.com/wagiminator
// License:   http://creativecommons.org/licenses/by-sa/3.0/
// ===================================================================================
//
// Description:
// ------------
// The PIOC works as an additional UART transmitter (uart_pioc library) on IO1
// (PC19) with 115200 BAUD (8N1). Once per second, a line with a counter is sent.
// The LED on PB1 toggles with each line.
//
// Wiring:
// -------
// PC19 (PIOC IO1) --- RXD of a USB-to-serial converter (3.3V or 5V levels as VDD)
// GND             --- GND of the USB-to-serial converter
//
// References:
// -----------
// - WCH Nanjing Qinheng Microelectronics: http://wch.cn
// - WCH PIOC manual and RISC8B instruction set (PIOC-EN.pdf, CHRISC8B-EN.pdf)
//
// Compilation Instructions:
// -------------------------
// - Make sure GCC toolchain (gcc-riscv64-unknown-elf, newlib) and Python3 with
//   chprog (via pip) are installed. In addition, Linux requires access rights to
//   the USB bootloader.
// - Press the BOOT button on the MCU board and keep it pressed while connecting it
//   via USB to your PC.
// - Run 'make flash'.
// - Open a serial monitor with 115200 BAUD (e.g. 'screen /dev/ttyUSB0 115200').
// - PC19 is SWCLK, the debug interface is disabled by the firmware. Upload new
//   firmware via the USB bootloader.


// ===================================================================================
// Libraries, Definitions and Macros
// ===================================================================================
#include <system.h>                               // system functions
#include <gpio.h>                                 // GPIO functions
#include <uart_pioc.h>                            // UART transmitter using PIOC

#define PIN_LED       PB1                         // LED pin

// ===================================================================================
// Main Function
// ===================================================================================
int main(void) {
  uint32_t counter = 0;

  // Setup
  PIN_output(PIN_LED);                            // set LED pin to output
  PUART_init();                                   // init UART on PIOC (PC19, 115200 BAUD)
  PUART_println("\nHello from the PIOC of the CH32X035!");

  // Loop
  while(1) {
    PUART_printf("Counter: %d, F_CPU: %d Hz\n", counter++, F_CPU);
    PIN_toggle(PIN_LED);
    DLY_ms(1000);
  }
}

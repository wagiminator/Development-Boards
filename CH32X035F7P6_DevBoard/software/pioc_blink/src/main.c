// ===================================================================================
// Project:   PIOC Example: Blink with Interrupt for CH32X035/X034/X033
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
// The PIOC toggles its pin IO0 (PC18) on its own, the blink period is given by the
// host via the data registers of the PIOC. After each toggle, the PIOC reports the
// new pin state to the host and requests an interrupt. The interrupt service routine
// mirrors the state to the LED on PB1. Every 4 seconds the host switches between a
// fast and a slow blink rate.
//
// Wiring:
// -------
// PC18 (PIOC IO0) --- 470R --- LED --- GND   (optional, the LED on PB1 shows the state)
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
// - The PIOC program (blink.asm) is already assembled (blink.h). After changing it,
//   run 'make pioc' to assemble it again (needs Python3).
// - PC18 is SWDIO, the debug interface is disabled by the firmware. Upload new
//   firmware via the USB bootloader.


// ===================================================================================
// Libraries, Definitions and Macros
// ===================================================================================
#include <system.h>                               // system functions
#include <gpio.h>                                 // GPIO functions
#include <pioc.h>                                 // PIOC functions
#include "blink.h"                                // PIOC program (from blink.asm)

#define PIN_LED       PB1                         // LED pin (mirrors PIOC IO0)
#define BLINK_FAST    100                         // fast blink: half period in ms
#define BLINK_SLOW    500                         // slow blink: half period in ms

volatile uint32_t toggles = 0;                    // number of toggles

// ===================================================================================
// PIOC Interrupt Service Routine
// ===================================================================================
PIOC_ISR {
  if(PIOC_available()) {                          // new state reported?
    PIN_write(PIN_LED, PIOC_read());              // read IO0 state, set LED
    toggles++;
  }
}

// ===================================================================================
// Main Function
// ===================================================================================
int main(void) {
  // Setup
  PIN_output(PIN_LED);                            // set LED pin to output
  PIOC_init(PIOC_IO0);                            // init PIOC, connect IO0 (PC18)
  PIOC_load(PIOC_BLINK, sizeof(PIOC_BLINK));      // load PIOC program
  PIOC_start();                                   // start PIOC program
  PIOC_setReg16(0, BLINK_SLOW);                   // half period in ms
  PIOC_setReg16(2, (F_CPU / 1000 - 17) / 8);      // delay count for 1ms
  PIOC_INT_enable();                              // enable PIOC interrupt
  PIOC_write(1);                                  // start blinking

  // Loop
  while(1) {
    DLY_ms(4000);
    PIOC_setReg16(0, BLINK_FAST);                 // fast blinking
    DLY_ms(4000);
    PIOC_setReg16(0, BLINK_SLOW);                 // slow blinking
  }
}

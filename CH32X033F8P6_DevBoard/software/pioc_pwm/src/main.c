// ===================================================================================
// Project:   PIOC Example: PWM LED Fading for CH32X035/X034/X033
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
// The timer of the PIOC generates an 8-bit PWM signal on IO0 (PC18). The host sends
// a new duty cycle to the PIOC every 4ms, so that the LED on PC18 fades in and out.
// The LED on PB1 toggles at each change of direction.
//
// Wiring:
// -------
// PC18 (PIOC IO0) --- 470R --- LED --- GND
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
// - The PIOC program (pwm.asm) is already assembled (pwm.h). After changing it,
//   run 'make pioc' to assemble it again (needs Python3).
// - PC18 is SWDIO, the debug interface is disabled by the firmware. Upload new
//   firmware via the USB bootloader.


// ===================================================================================
// Libraries, Definitions and Macros
// ===================================================================================
#include <system.h>                               // system functions
#include <gpio.h>                                 // GPIO functions
#include <pioc.h>                                 // PIOC functions
#include "pwm.h"                                  // PIOC program (from pwm.asm)

#define PIN_LED       PB1                         // LED pin (toggles at each direction change)
#define PWM_PRESC     3                           // timer clock F_CPU/16 -> 11.7kHz PWM @ 48MHz

// ===================================================================================
// Main Function
// ===================================================================================
int main(void) {
  uint8_t i;

  // Setup
  PIN_output(PIN_LED);                            // set LED pin to output
  PIOC_init(PIOC_IO0);                            // init PIOC, connect IO0 (PC18)
  PIOC_load(PIOC_PWM, sizeof(PIOC_PWM));          // load PIOC program
  PIOC_start();                                   // start PIOC program
  PIOC_setReg(0, PWM_PRESC);                      // set timer prescaler

  // Loop
  while(1) {
    for(i=0; i<255; i++) {                        // fade in
      PIOC_write(((uint16_t)i * i) >> 8);         // quadratic for linear perception
      DLY_ms(4);
    }
    PIN_toggle(PIN_LED);
    for(i=255; i; i--) {                          // fade out
      PIOC_write(((uint16_t)i * i) >> 8);
      DLY_ms(4);
    }
    PIN_toggle(PIN_LED);
  }
}

// ===================================================================================
// Project:   PIOC Example: NeoPixel Rainbow for CH32X035/X034/X033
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
// A rainbow animation on a NeoPixel (WS2812) string. The data is sent by the PIOC
// in the background (neo_pioc library), the host only copies the pixel buffer into
// the PIOC. In the meantime, the host counts how often it could do something else
// and shows this with the LED on PB1.
//
// Wiring:
// -------
// PC18 (PIOC IO0) --- DIN of the NeoPixel string (number of pixels: NEO_COUNT in neo_pioc.h)
// VDD/5V and GND  --- VDD and GND of the NeoPixel string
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
// - PC18 is SWDIO, the debug interface is disabled by the firmware. Upload new
//   firmware via the USB bootloader.


// ===================================================================================
// Libraries, Definitions and Macros
// ===================================================================================
#include <system.h>                               // system functions
#include <gpio.h>                                 // GPIO functions
#include <neo_pioc.h>                             // NeoPixel functions using PIOC

#define PIN_LED       PB1                         // LED pin

// ===================================================================================
// Main Function
// ===================================================================================
int main(void) {
  uint8_t i;
  uint8_t start = 0;
  uint32_t idle = 0;

  // Setup
  PIN_output(PIN_LED);                            // set LED pin to output
  NEO_init();                                     // init NeoPixels (PIOC)
  NEO_clearAll();                                 // switch off all pixels

  // Loop
  while(1) {
    for(i=0; i<NEO_COUNT; i++)                    // write rainbow to buffer
      NEO_writeHue(i, (start + i * 192 / NEO_COUNT) % 192, 0);
    NEO_update();                                 // start transfer (background)
    while(NEO_busy()) idle++;                     // the host is free meanwhile
    if(idle > 100000) {                           // toggle LED from time to time
      PIN_toggle(PIN_LED);
      idle = 0;
    }
    if(++start >= 192) start = 0;                 // next hue
    DLY_ms(20);
  }
}

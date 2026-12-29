// ===================================================================================
// Project:   Example for STC8H1K08
// Version:   v1.0
// Year:      2023
// Author:    Stefan Wagner
// Github:    https://github.com/wagiminator
// EasyEDA:   https://easyeda.com/wagiminator
// License:   http://creativecommons.org/licenses/by-sa/3.0/
// ===================================================================================
//
// Description:
// ------------
// Sends a message via UART once a second.
//
// Compilation Instructions:
// -------------------------
// - Make sure SDCC toolchain and Python3 with stc8isp (via pip) are installed. If
//   necessary, a driver for the USB-to-serial converter must be installed.
// - Connect the board via USB to your PC.
// - Run 'make flash' (set ISPPORT in the makefile, if necessary).
// - Perform a power cycle (press and release DOWNLOAD button) when prompted.

// ===================================================================================
// Libraries, Definitions and Macros
// ===================================================================================
#include "delay.h"                      // delay functions
#include "debug_serial.h"               // serial debug functions

// ===================================================================================
// Main Function
// ===================================================================================
void main() {
  // Setup
  P_SW2 |= 0x80;                        // enable access to extended registers (MUST!)
  DEBUG_init();                         // init DEBUG (TX: P31, BAUD: 115200, 8N1)

  // Loop
  while (1) {
    DEBUG_printf("Hello world!\n");     // send message via UART
    DLY_ms(1000);                       // wait a bit
  }
}

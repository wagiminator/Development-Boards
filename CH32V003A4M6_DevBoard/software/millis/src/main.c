// ===================================================================================
// Project:   Millis Demo for CH32V003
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
// Blink built-in LED using millis counter.
//
// References:
// -----------
// - CNLohr ch32v003fun: https://github.com/cnlohr/ch32v003fun
// - WCH Nanjing Qinheng Microelectronics: http://wch.cn
//
// Compilation Instructions:
// -------------------------
// - Make sure GCC toolchain (gcc-riscv64-unknown-elf, newlib) and Python3 with rvprog
//   are installed. In addition, Linux requires access rights to WCH-LinkE programmer.
// - Connect the WCH-LinkE programmer to the MCU board.
// - Run 'make flash'.


// ===================================================================================
// Libraries, Definitions and Macros
// ===================================================================================
#include <config.h>                 // user configurations
#include <system.h>                 // system functions
#include <gpio.h>                   // GPIO functions
#include <millis.h>                 // GPIO functions

// ===================================================================================
// Main Function
// ===================================================================================
int main(void) {
  // Setup
  uint32_t nexttime = 0;            // next time variable
  PIN_output(PIN_LED);              // set LED pin as output
  MIL_init();                       // init millis counter
  
  // Loop
  while(1) {
    PIN_toggle(PIN_LED);            // toggle LED on/off
    while((int32_t)(MIL_read() - nexttime) < 0); // wait for next time
    nexttime += 100;                // increase next time by 100 milliseconds
  }
}

// ===================================================================================
// Software I2C Master Functions for CH32V203                                 * v1.1 *
// ===================================================================================
//
// Simple I2C bitbanging. ACK bit of the slave is ignored. Clock stretching by the 
// slave is not allowed. External pull-up resistors (4k7 - 10k) are mandatory!
//
// Functions available:
// --------------------
// I2C_init()               I2C init function
// I2C_start(addr)          I2C start transmission, address must contain R/W bit
// I2C_restart(addr)        I2C restart transmission, address must contain R/W bit
// I2C_stop()               I2C stop transmission
// I2C_write(data)          I2C transmit one data byte to the slave
// I2C_read(ack)            I2C receive one data byte (set ack=0 for last byte)
//
// I2C_sendBuffer(addr,buf,len) Send buffer (*buf) with length (len) to device (addr)
// I2C_getBuffer(addr,buf,len)  Receive buffer (*buf) with length (len) from device (addr)
// I2C_writeBuffer(buf,len)     Write buffer (*buf) with length (len) via I2C and stop
// I2C_readBuffer(buf,len)      Read buffer (*buf) with length (len) via I2C and stop
//
// Define SDA/SCL pin and clock rate below!
//
// Further information:     https://github.com/wagiminator/ATtiny13-TinyOLEDdemo
// 2023 by Stefan Wagner:   https://github.com/wagiminator

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "system.h"
#include "gpio.h"

#if defined(__has_include)
  #if __has_include("config.h")
    #include "config.h"           // may define PIN_SDA/PIN_SCL
  #endif
#endif

// I2C parameters
#ifndef PIN_SDA
#define PIN_SDA       PA6         // pin connected to serial data of the I2C bus
#define PIN_SCL       PA5         // pin connected to serial clock of the I2C bus
#endif
#ifndef I2C_CLKRATE
#define I2C_CLKRATE   400000      // I2C bus clock rate in Hz
#endif

// I2C Functions
void I2C_init(void);              // I2C init function
void I2C_start(uint8_t addr);     // I2C start transmission
void I2C_restart(uint8_t addr);   // I2C restart transmission
void I2C_stop(void);              // I2C stop transmission
void I2C_write(uint8_t data);     // I2C transmit one data byte to the slave
uint8_t I2C_read(uint8_t ack);    // I2C receive one data byte from the slave

void I2C_writeBuffer(const uint8_t* buf, uint16_t len);
void I2C_readBuffer(uint8_t* buf, uint16_t len);

#define I2C_sendBuffer(addr,buf,len)  (I2C_start(addr), I2C_writeBuffer(buf,len))
#define I2C_getBuffer(addr,buf,len)   (I2C_start(addr), I2C_readBuffer(buf,len))

#ifdef __cplusplus
};
#endif

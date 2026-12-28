# STC8H1K08-36I-TSSOP20 Development Board
Development board for the STC8H1K08 ultra-cheap 8-bit 8051 core microcontroller with integrated USB-to-serial adapter which can also be used to upload firmware utilizing the factory built-in serial bootloader.

![STC8H1K08_DevBoard_pic1.jpg](https://raw.githubusercontent.com/wagiminator/Development-Boards/main/STC8H1K08_DevBoard/documentation/STC8H1K08_DevBoard_pic1.jpg)

# Pinout
![STC8H1K08_DevBoard_pinout.png](https://raw.githubusercontent.com/wagiminator/Development-Boards/main/STC8H1K08_DevBoard/documentation/STC8H1K08_DevBoard_pinout.png)

# The STC8H1K08 Family of 8-bit 8051 Microcontrollers
## Overview
The STC8H1K08 series is a cost-effective family of 8-bit microcontrollers with an ultra-high speed 8051 core that is compatible with the MCS51 instruction set. These microcontrollers offer an average instruction speed that is approximately 12 times faster than the traditional 8051, with most instructions requiring only one clock cycle for execution. They support clock frequencies of up to 36MHz, operate within a voltage range of 1.9V to 5.5V, and come equipped with standard peripherals such as a 10-bit ADC, analog comparator, multiple timers, PWM, UART, SPI, and I2C. Additionally, these microcontrollers feature a built-in bootloader, allowing firmware to be uploaded directly via UART without the need for an extra programming device.

## Features
- Ultra-high-speed 8051 core with single clock per machine cycle (1T)
- Fully compatible instruction set with the traditional 8051
- Maximum 36MHz system main frequency
- Up to 17KB of Flash for user code (CODE)
- 128 bytes internal direct access SRAM (DATA)
- 128 bytes internal indirect access SRAM (IDATA)
- 1024 bytes internal extended SRAM (XDATA)
- 4KB EEPROM, can be erased more than 100,000 times
- Operating voltage: 1.9V - 5.5V
- Internal high-precision RC clock (IRC), adjustable to a max of 36MHz, error ±0.3%
- Internal 32KHz low-speed oscillator (LSI) with a large error
- External 4MHz - 33MHz oscillator or external clock (HSE)
- Enhanced dual 16-bit data pointer with auto-increment/auto-decrement and auto-switch
- Power-on reset, programmable low-voltage detector
- 17 interrupt sources and 4 interrupt priority levels
- Multiple low-power modes: Idle, Stop
- Up to 17 GPIOs (P1.0 - P1.7, P3.0 - P3.7, P5.4)
- 4 modes for all GPIOs: quasi-bidirectional, push-pull output, open-drain, high-impedance input
- 8 channels enhanced 16-bit PWM, complementary output with dead time, external pulse width measurement
- 3x 16-bit timers with multiple operating modes
- 1x watchdog timer
- 2x UART interface, max baud rate F_CPU/4
- 1x SPI interface, master and slave mode
- 1x I2C interface, master and slave mode
- 1x 10-bit ADC, 9 channels + internal 1.19V reference voltage, 500ksps
- 1x set of comparators
- Factory-built-in UART bootloader

# Programming and Debugging
## Factory Built-in UART Bootloader
The MCU has an embedded bootloader with UART interface, which can be used to upload firmware using the CH340E USB-to-serial converter integrated into the board. If necessary, a driver for the [CH340](https://www.wch-ic.com/downloads/CH341SER_ZIP.html) must be installed.

To upload firmware through the USB port, press and release the DOWNLOAD button when prompted by the ISP software. This button interrupts the power supply to the MCU (power cycle), forcing it to enter bootloader mode.

### Uploading Firmware with stc8isp
The open-source platform-independent Python tool [stc8isp](https://pypi.org/project/stc8isp/) from the [MCU Flash Tools](https://github.com/wagiminator/MCU-Flash-Tools) is used by the makefiles of the example software. In order for this tool to work, [Python3](https://www.python.org/downloads/) with [pip](https://pip.pypa.io/en/stable/getting-started/) must be installed on your system. On Linux (Debian-based), all of this can be done with the following commands:

```
sudo apt install python3 python3-pip
pip install stc8isp
```

Usage example:

```
stc8isp -p /dev/ttyUSB0 -t 24000000 -f firmware.bin
```

The `-p` option sets the serial port of the USB-to-serial converter (e.g. COM3 on Windows), the `-t` option trims the internal oscillator to the given frequency.

Alternatively, you can use the [STC ISP Programmer web app](https://wagiminator.github.io/apps/stcisp/) directly in your web browser (Chrome, Edge or Opera on a desktop computer) without installing any software.

If you prefer a program with a graphical user interface, use the native app [STC ISP Programmer](https://github.com/wagiminator/MCU-Flash-Tools/tree/main/native_apps/STCISP) for Linux, Windows and macOS. It needs neither Python nor a web browser.

### Alternative Software Tools
- [STC-ISP](https://www.stcmicro.com/rjxz.html) - official closed-source tool by STC (Windows only)
- [stcgal](https://github.com/grigorig/stcgal)

# Software Development Tools
## Open-Source SDCC Toolchain
For compiling install the [SDCC](https://sdcc.sourceforge.net/) compiler. On Linux (Debian-based), this can be done with the following command:

```
sudo apt install build-essential sdcc
```

The [example software](#example-software) is based on the [MCU Templates](https://github.com/wagiminator/MCU-Templates/tree/main/STC8H1K08), a lightweight starting point for bare-metal firmware development in C without any IDE. Each example folder contains a makefile. Go into the folder of an example and use one of the following commands:

```
make all       compile and build firmware
make flash     compile and upload firmware to the MCU
make clean     remove all build files
make help      show all options
```

## Arduino IDE Support
An unofficial Arduino core for STC8 microcontrollers can be found [here](https://github.com/chayanforyou/Arduino-STC8).

# Example Software
The following examples are included. They use the [MCU Templates](https://github.com/wagiminator/MCU-Templates) and their libraries. By default, the firmware is uploaded with `make flash` via the UART bootloader (stc8isp). The serial interface (UART1) is connected to the integrated USB-to-serial converter.

Some of the older examples (e.g. adc_vdd, blink, debug) are not yet based on the current MCU Templates. They contain their own copy of the flash tool in the *tools* folder, which is called via `python3` by the makefile. They can also be uploaded with the pip version of the tool.

| Example | Description |
|:-|:-|
| [adc_vdd](https://github.com/wagiminator/Development-Boards/tree/main/STC8H1K08_DevBoard/software/adc_vdd) | Samples supply voltage (VDD) using analog to serial converter (ADC) and internal reference voltage (VREF). Sends it once a second via UART. |
| [blink](https://github.com/wagiminator/Development-Boards/tree/main/STC8H1K08_DevBoard/software/blink) | Blink example. |
| [debug](https://github.com/wagiminator/Development-Boards/tree/main/STC8H1K08_DevBoard/software/debug) | Sends a message via UART once a second. |
| [debug_soft](https://github.com/wagiminator/Development-Boards/tree/main/STC8H1K08_DevBoard/software/debug_soft) | Sends a message via software-serial once a second. |
| [eeprom](https://github.com/wagiminator/Development-Boards/tree/main/STC8H1K08_DevBoard/software/eeprom) | Transfers content of EEPROM via UART. |
| [i2c_oled](https://github.com/wagiminator/Development-Boards/tree/main/STC8H1K08_DevBoard/software/i2c_oled) | Displays text sent via UART on an SSD1306 128x64 pixels OLED. |
| [neopixel](https://github.com/wagiminator/Development-Boards/tree/main/STC8H1K08_DevBoard/software/neopixel) | Shows a colorful animation on a string of NeoPixels (WS2812). The number of pixels can be changed in config.h. Connect pin P1.0 to DIN of the pixels string (via a ~330 ohms resistor). |
| [oled_txt](https://github.com/wagiminator/Development-Boards/tree/main/STC8H1K08_DevBoard/software/oled_txt) | SSD1306 128x64 pixels I2C OLED text demo (text sizes, segment digits and bitmaps). Connect the OLED to P3.3 (SDA) and P3.2 (SCL). |
| [pwm_fade](https://github.com/wagiminator/Development-Boards/tree/main/STC8H1K08_DevBoard/software/pwm_fade) | Fades built-in LED using PWM. |
| [reset](https://github.com/wagiminator/Development-Boards/tree/main/STC8H1K08_DevBoard/software/reset) | Blinks built-in LED using continuous software resets. |
| [serial](https://github.com/wagiminator/Development-Boards/tree/main/STC8H1K08_DevBoard/software/serial) | Echoes data sent via UART. |
| [serial_int](https://github.com/wagiminator/Development-Boards/tree/main/STC8H1K08_DevBoard/software/serial_int) | Echoes data sent via UART. Uses interrupts for RX. |
| [sleep](https://github.com/wagiminator/Development-Boards/tree/main/STC8H1K08_DevBoard/software/sleep) | Blinks built-in LED using deep sleep and wake-up timer. |
| [spi_max7219](https://github.com/wagiminator/Development-Boards/tree/main/STC8H1K08_DevBoard/software/spi_max7219) | Prints numbers on a MAX7219 8-digit 7-segment display using hardware-SPI. |
| [watchdog](https://github.com/wagiminator/Development-Boards/tree/main/STC8H1K08_DevBoard/software/watchdog) | Blinks built-in LED using continuous watchdog resets. |

# References, Links and Notes
- [EasyEDA Design Files](https://oshwlab.com/wagiminator)
- [STC Product Page](https://stcmicro.com/stc/stc8h1k08.html)
- [STC-ISP Software](https://www.stcmicro.com/rjxz.html)
- [MCU Templates](https://github.com/wagiminator/MCU-Templates)
- [MCU Flash Tools](https://github.com/wagiminator/MCU-Flash-Tools)
- [STC ISP Programmer Web App](https://wagiminator.github.io/apps/stcisp/)
- [STC ISP Programmer Native App](https://github.com/wagiminator/MCU-Flash-Tools/tree/main/native_apps/STCISP)
- [Arduino Support](https://github.com/chayanforyou/Arduino-STC8)

![STC8H1K08_DevBoard_pic2.jpg](https://raw.githubusercontent.com/wagiminator/Development-Boards/main/STC8H1K08_DevBoard/documentation/STC8H1K08_DevBoard_pic2.jpg)
![STC8H1K08_DevBoard_pic3.jpg](https://raw.githubusercontent.com/wagiminator/Development-Boards/main/STC8H1K08_DevBoard/documentation/STC8H1K08_DevBoard_pic3.jpg)

# License

![license.png](https://i.creativecommons.org/l/by-sa/3.0/88x31.png)

This work is licensed under Creative Commons Attribution-ShareAlike 3.0 Unported License.
(http://creativecommons.org/licenses/by-sa/3.0/)

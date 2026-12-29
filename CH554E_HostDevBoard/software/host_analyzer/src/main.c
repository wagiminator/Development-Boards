// ===================================================================================
// Project:   USB Host Analyzer Demo for CH554E
// Version:   v1.1
// Year:      2023
// Author:    Stefan Wagner
// Github:    https://github.com/wagiminator
// EasyEDA:   https://easyeda.com/wagiminator
// License:   http://creativecommons.org/licenses/by-sa/3.0/
// ===================================================================================
//
// Description:
// ------------
// Transfers information on connected USB devices via the serial interface: device,
// configuration, hub and HID report descriptors as well as the data sent by mice,
// keyboards, other HID devices and Android phones (AOA mode). USB hubs (one level) are
// supported. If the print key pin (see below) is pulled low, test data are sent to a
// connected printer.
//
// References:
// -----------
// - Based on the example USBHostHUB_KM.C (V2.0, 2018/07/24) by WCH Nanjing Qinheng
//   Microelectronics: http://wch.cn
//
// Compilation Instructions:
// -------------------------
// - Make sure SDCC toolchain and Python3 with chprog (via pip) are installed. In
//   addition, Linux requires access rights to the USB bootloader.
// - Press the BOOT button on the board and keep it pressed while connecting the
//   USB-A female connector (USB host port) to your PC using a USB-A male-to-male
//   cable.
// - Run 'make flash' immediatly afterwards.
//
// Operating Instructions:
// -----------------------
// - Connect the USB-A male connector of the board to your PC and open a serial
//   monitor (115200 BAUD, 8N1) with the serial port of the CH340N.
// - Connect a USB device to the USB-A female connector (USB host port).


// ===================================================================================
// Libraries, Definitions and Macros
// ===================================================================================
#include "system.h"                 // system functions
#include "delay.h"                  // delay functions
#include "gpio.h"                   // GPIO functions
#include "debug_serial.h"           // serial debug functions
#include "usb_host.h"               // USB host functions
#include <string.h>                 // for memset, memcpy

#define PIN_PRINT P10               // print key pin (active low)

// ===================================================================================
// Main Function
// ===================================================================================
void main(void) {
  // Variables
  uint8_t s, k, len, endp;
  uint16_t loc;

  // Setup
  CLK_config();                                           // configure system clock
  DLY_ms(50);                                             // wait a bit
  DEBUG_init();                                           // init DEBUG (TXD1: P17, BAUD: 115200)
  PIN_input_PU(PIN_PRINT);                                // set print key pin to input with pullup
  HOST_log("Start @ChipID=", CHIP_ID);
  InitUSB_Host();                                         // init USB host
  FoundNewDev = 0;
  DEBUG_println("Wait Device In");

  // Loop
  while(1) {
    s = ERR_SUCCESS;
    if(UIF_DETECT) {                                      // handle if there is a USB host detection interrupt
      UIF_DETECT = 0;                                     // clear interrupt flag
      s = AnalyzeRootHub();                               // analyze ROOT-HUB status
      if (s == ERR_USB_CONNECT) FoundNewDev = 1;
    }
    if(FoundNewDev) {                                     // there is a new USB device plugged in...
      FoundNewDev = 0;
      //DLY_ms(200);                                      // wait to eliminate (un)plugging jitter
      s = EnumAllRootDevice();                            // enumerate USB devices of all ROOT-HUB ports
      if(s != ERR_SUCCESS) {
        HOST_log("EnumAllRootDev err = ", s);
      }
    }

    // If CH554 is connected to a HUB, first enumerate all secondary USB devices
    // behind the external HUB under the ROOT-HUB port
    s = EnumAllHubPort();
    if(s != ERR_SUCCESS) {                                // maybe the HUB is disconnected
      HOST_log("EnumAllHubPort err = ", s);
    }

    // Operating a mouse
    loc = SearchTypeDevice(DEV_TYPE_MOUSE);               // search for port number of specified type of device on each port of ROOT-HUB and external HUB
    if(loc != 0xFFFF) {                                   // found a mouse (how to deal with two mice?)
      loc = (uint8_t)loc;                                 // CH554 has only one USB, only the lower eight bits are required
      SelectHubPort(loc);                                 // select to operate designated ROOT-HUB port, set current USB speed and USB address of operated device
      endp = loc ? DevOnHubPort[loc-1].GpVar[0] : ThisUsbDev.GpVar[0];  // address of interrupt endpoint, bit 7 is used for synchronization flag bit
      if(endp & USB_ENDP_ADDR_MASK) {                     // endpoint valid
        s = USBHostTransact(USB_PID_IN << 4 | endp & 0x7F, endp & 0x80 ? bUH_R_TOG | bUH_T_TOG : 0, 0); // CH554 transmit transaction, get data, NAK does not retry
        if(s == ERR_SUCCESS) {
          endp ^= 0x80;                                   // flip sync flag
          if(loc) DevOnHubPort[loc-1].GpVar[0] = endp;    // save synchronization flag
          else ThisUsbDev.GpVar[0] = endp;
          len = USB_RX_LEN;                               // received data length
          if(len) {
            DEBUG_print("Mouse @"); DEBUG_printB(loc); DEBUG_print(" data: ");
            HOST_dump(RxBuffer, len);
          }
        }
        else if(s != (USB_PID_NAK | ERR_USB_TRANSFER)) {
          HOST_log("Mouse error ", s);      // may be disconnected
        }
      }
      else {
        DEBUG_println("Mouse has no interrupt endpoint");
      }
      SetUsbSpeed(1);                                     // default is full speed
    }

    // Operating a keyboard
    loc = SearchTypeDevice(DEV_TYPE_KEYBOARD);            // search for port number of specified type of device on each port of ROOT-HUB and external HUB
    if(loc != 0xFFFF) {                                   // found a keyboard (how to deal with two keyboards?)
      loc = (uint8_t)loc;                                 // CH554 has only one USB, only the lower eight bits are required
      SelectHubPort(loc);                                 // select to operate designated ROOT-HUB port, set current USB speed and USB address of operated device
      endp = loc ? DevOnHubPort[loc-1].GpVar[0] : ThisUsbDev.GpVar[0];  // address of interrupt endpoint, bit 7 is used for synchronization flag bit
      if(endp & USB_ENDP_ADDR_MASK) {                     // endpoint valid
        s = USBHostTransact(USB_PID_IN << 4 | endp & 0x7F, endp & 0x80 ? bUH_R_TOG | bUH_T_TOG : 0, 0);// CH554 transmit transaction, get data, NAK does not retry
        if(s == ERR_SUCCESS) {
          endp ^= 0x80;                                   // flip sync flag
          if(loc) DevOnHubPort[loc-1].GpVar[0] = endp;    // save synchronization flag
          else ThisUsbDev.GpVar[0] = endp;
          len = USB_RX_LEN;                               // received data length
          if(len) {
            SETorOFFNumLock(RxBuffer);
            DEBUG_print("Keyboard @"); DEBUG_printB(loc); DEBUG_print(" data: ");
            HOST_dump(RxBuffer, len);
          }
        }
        else if(s != (USB_PID_NAK | ERR_USB_TRANSFER)) {
         HOST_log("Keyboard error ", s);    // may be disconnected
        }
      }
      else {
        DEBUG_println("Keyboard has no interrupt endpoint");
      }
      SetUsbSpeed(1);                                     // default is full speed
    }

    // Operating a USB printer
    if(!PIN_read(PIN_PRINT)) {                                       // print key pressed, start printing
      memset(TxBuffer, 0, MAX_PACKET_SIZE);
      TxBuffer[0]=0x1B; TxBuffer[1]=0x40; TxBuffer[2]=0x1D; TxBuffer[3]=0x55;
      TxBuffer[4]=0x42; TxBuffer[5]=0x02; TxBuffer[6]=0x18; TxBuffer[7]=0x1D;
      TxBuffer[8]=0x76; TxBuffer[9]=0x30; TxBuffer[10]=0x00;TxBuffer[11]=0x30;
      TxBuffer[12]=0x00;TxBuffer[13]=0x18;
      loc = SearchTypeDevice(USB_DEV_CLASS_PRINTER);      // search for port number of specified type of device on each port of ROOT-HUB and external HUB
      if(loc != 0xFFFF) {                                 // found a printer (how to deal with two printers?)
        loc = (uint8_t)loc;                               // CH554 has only one USB, only the lower eight bits are required
        HOST_log("Query Printer @", loc);
        SelectHubPort(loc);                               // select to operate designated ROOT-HUB port, set current USB speed and USB address of operated device
        endp = loc ? DevOnHubPort[loc-1].GpVar[0] : ThisUsbDev.GpVar[0];  // address of interrupt endpoint, bit 7 is used for synchronization flag bit
        DEBUG_print("Endpoint: "); DEBUG_printB(endp); DEBUG_print("  ");
        if(endp & USB_ENDP_ADDR_MASK) {                   // endpoint valid
          UH_TX_LEN = 64;                                 // default state of no data is IN
          s = USBHostTransact(USB_PID_OUT << 4 | endp & 0x7F, endp & 0x80 ? bUH_R_TOG | bUH_T_TOG : 0, 0xffff); // CH554 transmit transaction, get data, NAK does not retry
          if(s == ERR_SUCCESS) {
            endp ^= 0x80;                                 // flip sync flag
            memset(TxBuffer, 0, MAX_PACKET_SIZE);
            UH_TX_LEN = 64;                               // default state of no data is IN
            s = USBHostTransact(USB_PID_OUT << 4 | endp & 0x7F, endp & 0x80 ? bUH_R_TOG | bUH_T_TOG : 0, 0xffff); // CH554 transmit transaction, get data, NAK does not retry
          }
          else if(s != (USB_PID_NAK | ERR_USB_TRANSFER)) HOST_log("Printer error ", s); // may be disconnected
        }
      }
    }

    // Operating a HID Composite Device
    loc = SearchTypeDevice(USB_DEV_CLASS_HID);            // search for port number of specified type of device on each port of ROOT-HUB and external HUB
    if(loc != 0xFFFF) {                                   // found it
      loc = (uint8_t)loc;                                 // CH554 has only one USB, only the lower eight bits are required
      for(k=0; k!=4; k++) {
        // Is the endpoint valid?
        endp = loc ? DevOnHubPort[loc-1].GpVar[k] : ThisUsbDev.GpVar[k];  // address of interrupt endpoint, bit 7 is used for synchronization flag bit
        if((endp & USB_ENDP_ADDR_MASK) == 0) break;
        SelectHubPort(loc);                               // select to operate designated ROOT-HUB port, set current USB speed and USB address of operated device
        s = USBHostTransact(USB_PID_IN << 4 | endp & 0x7F, endp & 0x80 ? bUH_R_TOG | bUH_T_TOG : 0, 0); // CH554 transmit transaction, get data, NAK does not retry
        if(s == ERR_SUCCESS) {
          endp ^= 0x80;                                   // flip sync flag
          if(loc) DevOnHubPort[loc-1].GpVar[k] = endp;    // save synchronization flag
          else ThisUsbDev.GpVar[k] = endp;
          len = USB_RX_LEN;                               // received data length
          if(len) {
            HOST_log("Endpoint: ", endp);
            DEBUG_print("HID device @"); DEBUG_printH(loc); DEBUG_print(" data: ");
            HOST_dump(RxBuffer, len);
          }
        }
        else if(s != (USB_PID_NAK | ERR_USB_TRANSFER)) {
          HOST_log("HID device error ", s);                  // may be disconnected
        }
      }
      SetUsbSpeed(1);                                     // default is full speed
    }

    // Operating manufacturer's device, possibly a mobile phone, it will try to start in AOA mode first
    loc = SearchTypeDevice(DEF_AOA_DEVICE);               // find AOA
    if(loc != 0xFFFF) {                                   // found it
      loc = (uint8_t)loc;                                 // usb_host.c only supports Android operation under ROOTHUB, no need to analyze loc
      endp = ThisUsbDev.GpVar[0];                         // prepare to send IN packets to upload endpoint
      if((endp & USB_ENDP_ADDR_MASK) != 0) {              // endpoint valid
        SelectHubPort(0);                                 // select to operate designated ROOT-HUB port, set current USB speed and USB address of operated device
        s = USBHostTransact(USB_PID_IN << 4 | endp & 0x7F, endp & 0x80 ? bUH_R_TOG | bUH_T_TOG : 0, 0); // CH554 transmit transaction, get data, NAK does not retry
        if(s == ERR_SUCCESS) {
          endp ^= 0x80;                                   // flip sync flag
          ThisUsbDev.GpVar[0] = endp;                     // save synchronization flag
          len = USB_RX_LEN;                               // received data length
          HOST_dump(RxBuffer, len);
          if(len) {
            memcpy(TxBuffer, RxBuffer, len);              // return
            endp = ThisUsbDev.GpVar[2];                   // downlink endpoint sends OUT packets
            UH_TX_LEN = len;
            s = USBHostTransact(USB_PID_OUT << 4 | endp & 0x7F, endp & 0x80 ? bUH_R_TOG | bUH_T_TOG : 0, 0xffff); // unlimited download retries
            if(s == ERR_SUCCESS) {
              endp ^= 0x80;                               // flip sync flag
              ThisUsbDev.GpVar[2] = endp;                 // save synchronization flag
              DEBUG_println("Send back");
            }
          }
        }
        else if(s != (USB_PID_NAK | ERR_USB_TRANSFER)) {
          HOST_log("Transmit error ", s);                   // may be disconnected
        }
      }
      SetUsbSpeed(1);                                     // default is full speed
    }
  }
}

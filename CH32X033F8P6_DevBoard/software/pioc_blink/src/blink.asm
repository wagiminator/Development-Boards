; ===================================================================================
; PIOC Program: Blink                                                        * v1.0 *
; ===================================================================================
;
; Toggles IO0 with an adjustable period and reports every change of the pin state
; to the host (CTRL_RD = new state, interrupt request).
;
; Host interface:
; ---------------
; DATA_REG0/1   half period in milliseconds (16-bit, 1..65535)
; DATA_REG2/3   delay loop count for one millisecond (16-bit): (F_CPU/1000 - 17) / 8
; CTRL_WR       any value starts blinking (parameters must be set before)
; CTRL_RD       new state of IO0 (0 or 1) after each toggle, INT_REQ is set (and
;               cleared by the PIOC as soon as the host has read CTRL_RD)
;
; The parameters are read again after each half period, i.e. they can be changed
; while the program is running.
;
; Assemble with: python3 pioc_asm.py blink.asm
;
; 2026 by Stefan Wagner:   https://github.com/wagiminator

INCLUDE         PIOC_INC.ASM

; Parameters (written by host)
HALF_L          EQU   SFR_DATA_REG0       ; half period in ms, low byte
HALF_H          EQU   SFR_DATA_REG1       ; half period in ms, high byte
MS_L            EQU   SFR_DATA_REG2       ; loop count for 1ms, low byte
MS_H            EQU   SFR_DATA_REG3       ; loop count for 1ms, high byte

; Internal variables
CNT_L           EQU   SFR_DATA_REG28      ; millisecond counter, low byte
CNT_H           EQU   SFR_DATA_REG29      ; millisecond counter, high byte
DLY_L           EQU   SFR_DATA_REG30      ; delay loop counter, low byte
DLY_H           EQU   SFR_DATA_REG31      ; delay loop counter, high byte

; Reset vector
                ORG   0x0000
                DW    0x0000              ; word 0 is never executed
                JMP   START               ; program starts at address 1

; -----------------------------------------------------------------------------------
; Main program
; -----------------------------------------------------------------------------------
START:          BC    SFR_PORT_IO,SB_PORT_OUT0    ; IO0 low
                BS    SFR_PORT_DIR,SB_PORT_DIR0   ; IO0 output
                WAITB WB_DATA_MW_SR_1             ; wait for start command
                MOV   SFR_CTRL_WR,A               ; read command (clears flag)

TOGGLE:         MOVL  (1<<SB_PORT_OUT0)
                XOR   SFR_PORT_IO,F               ; toggle IO0
                MOV   SFR_PORT_IO,A
                ANDL  (1<<SB_PORT_OUT0)           ; A = new state of IO0
                MOVA  SFR_CTRL_RD                 ; report state to host
                BS    SFR_SYS_CFG,SB_INT_REQ      ; request interrupt
                MOV   HALF_L,A                    ; get half period
                MOVA  CNT_L
                MOV   HALF_H,A
                MOVA  CNT_H

; One millisecond: 8 * MS + 17 clock cycles
MS_LOOP:        BTSS  SFR_SYS_CFG,SB_DATA_SW_MR   ; 2 (not read) or 1
                BC    SFR_SYS_CFG,SB_INT_REQ      ; 1 host has read -> clear request
                MOV   MS_L,A                      ; 1 load delay count
                MOVA  DLY_L                       ; 1
                MOV   MS_H,A                      ; 1
                MOVA  DLY_H                       ; 1
                CALL  DELAY                       ; 8 * MS + 3
                DEC   CNT_L                       ; 1 decrement 16-bit counter
                INC   CNT_L,A                     ; 1 Z=1 if borrow
                BTSC  SFR_STATUS_REG,SB_FLAG_Z    ; 2 (no borrow) or 1
                DEC   CNT_H                       ; 1 (borrow)
                MOV   CNT_L,A                     ; 1
                IOR   CNT_H,A                     ; 1
                JNZ   MS_LOOP                     ; 2 (taken)
                JMP   TOGGLE

; -----------------------------------------------------------------------------------
; Delay subroutine: 8 * DLY - 1 clock cycles (+4 for CALL/RET), DLY = 0 -> 65536
; -----------------------------------------------------------------------------------
DELAY:          DEC   DLY_L                       ; 1 decrement 16-bit counter
                INC   DLY_L,A                     ; 1 Z=1 if borrow
                BTSC  SFR_STATUS_REG,SB_FLAG_Z    ; 2 (no borrow) or 1
                DEC   DLY_H                       ; 1 (borrow)
                MOV   DLY_L,A                     ; 1
                IOR   DLY_H,A                     ; 1
                JNZ   DELAY                       ; 2 (taken) or 1
                RET                               ; 2

                END

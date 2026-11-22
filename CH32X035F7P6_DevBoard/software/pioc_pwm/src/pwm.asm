; ===================================================================================
; PIOC Program: PWM Output using Timer 0                                     * v1.0 *
; ===================================================================================
;
; Generates an 8-bit PWM signal on IO0 using the timer 0 of the PIOC in pulse width
; modulator mode. Each byte written by the host sets a new duty cycle.
;
; Host interface:
; ---------------
; DATA_REG0     timer clock prescaler (0..7): 0: F_CPU/1024, 1: /256, 2: /64,
;               3: /16, 4: /8, 5: /4, 6: /2, 7: /1; PWM frequency = timer clock / 256
; CTRL_WR       duty cycle (0..255): high time = duty / 256
;
; Assemble with: python3 pioc_asm.py pwm.asm
;
; 2026 by Stefan Wagner:   https://github.com/wagiminator

INCLUDE         PIOC_INC.ASM

; Parameters (written by host)
PRESC           EQU   SFR_DATA_REG0       ; timer clock prescaler (0..7)

; Timer control: timer enabled, output to IO0 enabled, PWM mode
TMR_CTRL        EQU   ((1<<SB_TMR0_ENABLE)|(1<<SB_TMR0_OUT_EN)|(1<<SB_TMR0_MODE))

; Reset vector
                ORG   0x0000
                DW    0x0000              ; word 0 is never executed
                JMP   START               ; program starts at address 1

; -----------------------------------------------------------------------------------
; Main program
; -----------------------------------------------------------------------------------
START:          BC    SFR_PORT_IO,SB_PORT_OUT0    ; IO0 low
                BS    SFR_PORT_DIR,SB_PORT_DIR0   ; IO0 output
                CLR   SFR_TIMER_CTRL              ; timer stopped

LOOP:           WAITB WB_DATA_MW_SR_1             ; wait for new duty cycle
                MOV   SFR_CTRL_WR,A               ; read duty cycle (clears flag)
                SUBL  0xFF                        ; A = 255 - duty
                MOVA  SFR_TMR0_INIT               ; output is high if count > INIT
                MOV   PRESC,A                     ; get prescaler
                ANDL  0x07
                IORL  TMR_CTRL                    ; timer settings
                MOVA  SFR_TIMER_CTRL              ; start timer
                JMP   LOOP

                END

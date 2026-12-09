#include <xc.h>
#include <stdbool.h>
#include "interrupts.h"
#include "serial.h"
#include "ADC.h"
#include "time_tracker.h"

void Interrupts_init(void) {
    INTCONbits.PEIE = 1;
    INTCONbits.GIE=1; 	
}

void __interrupt(high_priority) HighISR() {
    
    // CCP1 Timer Interrupt (Runs every 16.667ms)
    #if FAST_MODE == 1
        if (PIE7bits.CCP1IE && PIR7bits.CCP1IF) {
            // Clear interrupt flag
            PIR7bits.CCP1IF = 0; 
            time_advance(); // Updates model minutes
            LDR_flag = true;
        }
    #else
        if(PIR0bits.TMR0IF){ 
            // Clear interrupt flag
            PIR0bits.TMR0IF=0; 						
            TMR0H = 0x0B;
            TMR0L = 0xDC;
            LATEbits.LATE4 = !LATEbits.LATE4;
            time_advance();
        }
    #endif

    // Serial Interrupt
    if (PIR4bits.TX4IF && PIE4bits.TX4IE) {
        // Checks Tx Buffer
        if (isDataInTxBuf()) {
            TX4REG = getCharFromTxBuf();
        } else {
            // Clear interrupt flag
            PIE4bits.TX4IE = 0; 
        }
    }
}
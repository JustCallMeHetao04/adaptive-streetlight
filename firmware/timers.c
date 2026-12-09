#include <xc.h>
#include "timers.h"

#define CCP_FAST_DAY_COUNT 33333

// Timer0 Initialization for real time
void Init_RealDay_Timer(void) {
    T0CON1bits.T0CS=0b010;      // Fosc/4
    T0CON1bits.T0ASYNC=1;       // see datasheet errata - needed to ensure correct operation when Fosc/4 used as clock source
    T0CON1bits.T0CKPS=0b1000;   // 1:256
    T0CON0bits.T016BIT=1;       // 8-bit mode	
	
    // Initial values for 1s interrupts
    TMR0H=0x0B;
    TMR0L=0xDC;
    PIE0bits.TMR0IE = 1;
    T0CON0bits.T0EN=1;          // Start Timer0
}

// Timer3 Initialization for fast model time
void Init_FastDay_Timer(void) {
    T3CLKbits.CS = 0b0001;      // Source: Fosc/4 (System Clock)
    T3CONbits.CKPS = 0b11;      // Prescaler: 1:8
    T3CONbits.RD16 = 1;         // 16-bit Mode
    T3CONbits.ON = 1;           // Start Timer3

    // Link CCP1 to Timer3
    CCPTMRS0bits.C1TSEL = 0b01; 

    // Configure CCP1
    CCP1CONbits.EN = 1;       
    CCP1CONbits.FMT = 0;      
    CCP1CONbits.MODE = 0b1011; // Compare Mode + Special Event Trigger

    // Load Count for 16.667ms interrupts
    CCPR1H = (uint8_t)(CCP_FAST_DAY_COUNT >> 8);
    CCPR1L = (uint8_t)(CCP_FAST_DAY_COUNT & 0xFF);
    
    // Enable CCP Interrupts
    PIR7bits.CCP1IF = 0;      
    PIE7bits.CCP1IE = 1;      
}
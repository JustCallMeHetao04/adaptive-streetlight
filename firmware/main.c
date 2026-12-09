// CONFIG1L
#pragma config FEXTOSC = HS     
#pragma config RSTOSC = EXTOSC_4PLL
// CONFIG3L
#pragma config WDTE = OFF        

#include <xc.h>
#include <stdio.h>
#include "ADC.h"
#include "interrupts.h"
#include "LEDarray.h"
#include "timers.h"
#include "time_tracker.h"
#include "serial.h"
#include "LED.h"

#define _XTAL_FREQ 64000000 

void main(void) {
   
    // Hardware Initialisation
    #if FAST_MODE == 1
        // Initialize Timer3 for fast model time
        Init_FastDay_Timer();
    #else
        // Initialize Timer0 for real time
        Init_RealDay_Timer();
    #endif

    Interrupts_init();
    LEDarray_init();
    ADC_init();
    initUSART4();
    LED_init();   
    
    TRISEbits.TRISE4 = 0;   // Initializes GPIO Debug Pin RE4
    CPUDOZEbits.IDLEN = 1;  // Sets CPU to idle mode, prevents falling into deep sleep. Necessary to keep timers alive.
    
    TRISFbits.TRISF3=1; //set TRIS value for pin (input)
    ANSELFbits.ANSELF3=0; //turn off analogue input on pin 
    
    printf("System Initialised. Mode: %d\r\n", FAST_MODE);
    
    // Software Initialisation
    date_init();            // Sets initial dates
    
    printf("Waiting for Calibration (Press RF3)\r\n");
    LDR_calibration();

    while(1)
    {
       // Checks if wakeup_flag is false
        if (!wakeup_flag) 
        {
            // CPU becomes idle and this main loop ceases to run anymore)
            SLEEP();
        }
        // Only wakes up when wakeup_flag is true.
        // Main loop will automatically start running once the IRQ starts processing the timer overflow interrupt
        if (wakeup_flag)
        {
            // Sets wakeup_flag back to false. Will run through everything once
            wakeup_flag = false;
            // All heavy functions that can not be processed inside the IRQ
            LDR_check();
            DST_check_transition();
            LED_update(light_level);
            print_time();
        }
    }
}
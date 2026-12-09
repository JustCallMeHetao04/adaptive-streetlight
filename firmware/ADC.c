#include <xc.h>
#include <stdbool.h>
#include <stdio.h>
#include "ADC.h"
#include "LEDarray.h"
#include "time_tracker.h"

uint8_t light_level = 0;
uint8_t min_day_brightness = 0;

volatile bool LDR_flag = false;

void ADC_init(void) {
    TRISAbits.TRISA3=1; 
    ANSELAbits.ANSELA3=1; 
    ADREFbits.ADNREF = 0; 
    ADREFbits.ADPREF = 0b00; 
    ADPCH=0b11; 
    ADCON0bits.ADFM = 0; 
    ADCON0bits.ADCS = 1; 
    ADCON0bits.ADON = 1; 
}

uint8_t ADC_getval(void) {
    unsigned int tmpval;
    ADCON0bits.GO = 1; 
    while (ADCON0bits.GO); 
    tmpval = ADRESH; 
    tmpval = 255 - tmpval; 
    return tmpval; 
}

// Checks LDR values
void LDR_check(void) {
    if (LDR_flag) {
        LDR_flag = false;

        // Obtain light level from reading the ADC
        light_level = ADC_getval();
        LDR_sync_check(light_level);
    }
}

// Calibrates the LDR, finds daylight brightness
void LDR_calibration(void) {
    // Wait for button press (blocking)
    while (PORTFbits.RF3); 

    uint8_t samples[20];
    
    printf("Starting Calibration\r\n");

    // Collect Samples, 20 x 50ms for 1s total calibration time
    for (uint8_t i = 0; i < 20; i++) {
        samples[i] = (uint8_t)ADC_getval(); // Cast to silence warning
        __delay_ms(50);
    }

    // Bubble Sort
    // This groups identical values together (e.g., 10, 10, 12, 12, 12, 15...)
    for (uint8_t i = 0; i < 19; i++) {
        for (uint8_t j = 0; j < 19 - i; j++) {
            if (samples[j] > samples[j + 1]) {
                uint8_t temp = samples[j];
                samples[j] = samples[j + 1];
                samples[j + 1] = temp;
            }
        }
    }

    // 3. Find the Mode (Longest Run)
    uint8_t mode = samples[0];
    uint8_t max_streak = 0;
    uint8_t current_streak = 1;
    uint8_t current_val = samples[0];

    for (uint8_t i = 1; i < 20; i++) {
        if (samples[i] == current_val) {
            current_streak++; // The run continues
        } else {
            // The run ended. Was it the longest so far?
            if (current_streak > max_streak) {
                max_streak = current_streak;
                mode = current_val;
            }
            // Reset for the new value
            current_val = samples[i];
            current_streak = 1;
        }
    }
    
    // Check the final run in case the mode was at the very end
    if (current_streak > max_streak) {
        mode = current_val;
    }

    // Set the brightness threshold to 10 below the mode value
    min_day_brightness = mode - 10; 
    printf("Calibration Complete. Mode Value: %d\r\n", mode);
}
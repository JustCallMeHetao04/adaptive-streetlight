#include <xc.h>
#include <stdint.h>
#include <stdbool.h>
#include "LEDarray.h"

/************************************
/ LEDarray_init
/ Function used to initialise pins to drive the LEDarray
************************************/
void LEDarray_init(void)
{
    TRISGbits.TRISG0 = 0;
    TRISGbits.TRISG1 = 0;
    TRISAbits.TRISA2 = 0;
    TRISFbits.TRISF6 = 0;
    TRISAbits.TRISA4 = 0;
    TRISAbits.TRISA5 = 0;
    TRISFbits.TRISF0 = 0;
    TRISBbits.TRISB0 = 0;
    TRISBbits.TRISB1 = 0;
    
    	//set up TRIS registers for pins connected to LED array
	//set initial output LAT values (they may have random values when powered on)
}

/************************************
/ LEDarray_disp_bin
/ Function used to display a number on the LED array in binary
************************************/
void LEDarray_disp_bin(uint16_t number)
{
    LATGbits.LATG0 = (number >> 0) & 1; 
    LATGbits.LATG1 = (number >> 1) & 1; 
    LATAbits.LATA2 = (number >> 2) & 1; 
    LATFbits.LATF6 = (number >> 3) & 1;  
    LATAbits.LATA4 = (number >> 4) & 1;
    LATAbits.LATA5 = (number >> 5) & 1; 
    LATFbits.LATF0 = (number >> 6) & 1; 
    LATBbits.LATB0 = (number >> 7) & 1; 
    LATBbits.LATB1 = (number >> 8) & 1;
	//some code to turn on/off the pins connected to the LED array
	//if statements and bit masks can be used to determine if a particular pin should be on/off
	//see Readme.md for examples
}

/************************************
/ Function LEDarray_disp_dec
/ Used to display a number on the LEDs
/ where each LED is a value of 10
************************************/
void LEDarray_disp_dec(uint16_t number)
{
	uint16_t disp_val;
    uint8_t tens;
    tens = (uint8_t)(number / 10);
    disp_val = (1 << tens) - 1;
	
	//some code to manipulate the variable number into the correct
	//format and store in disp_val for display on the LED array

	LEDarray_disp_bin(disp_val); 	//display value on LED array
}


/************************************
/ LEDarray_disp_PPM
/ Function used to display a level on the LED array with peak hold
/ cur_val is the current level from the most recent sample, and max is the peak value for the last second
/ these input values need to calculated else where in your code
************************************/
void LEDarray_disp_PPM(uint8_t cur_val, uint8_t max)
{
	uint16_t disp_val;

    disp_val = (1 << (cur_val / 10)) - 1;
    disp_val = (1 << (max / 10)) | disp_val;
	
	// some code to format the variable cur_val and max, store in disp_val for display on the LED array
	// hint: one method is to manipulate the variables separately and then combine them using the bitwise OR operator

	LEDarray_disp_bin(disp_val);	//display value on LED array
}

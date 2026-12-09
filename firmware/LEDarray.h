#ifndef _LEDarray_H
#define _LEDarray_H

#include <xc.h>

#define _XTAL_FREQ 64000000

//function prototypes
void LEDarray_init(void);
void LEDarray_disp_bin(uint16_t number);
void LEDarray_disp_dec(uint16_t number);
void LEDarray_disp_PPM(uint8_t cur_val, uint8_t max);

void exercise_1_1(void);
void exercise_1_2(void);
void exercise_1_3(void);
void exercise_1_4(void);
void exercise_1_5(void);

#endif

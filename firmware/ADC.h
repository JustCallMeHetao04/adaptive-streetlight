#ifndef _ADC_H
#define _ADC_H

#include <xc.h>
#include <stdbool.h>

#define _XTAL_FREQ 64000000

extern uint8_t light_level;

extern uint8_t min_day_brightness;
#define max_night_brightness 10

extern volatile bool LDR_flag;

void ADC_init(void);
uint8_t ADC_getval(void);
void LDR_calibration(void);

void LDR_check(void);

#endif

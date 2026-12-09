#ifndef _timers_H
#define _timers_H

#include <xc.h>

#define _XTAL_FREQ 64000000

// --- GLOBAL INITIALIZATION FUNCTIONS ---
void Init_RealDay_Timer(void);
void Init_FastDay_Timer(void);

#endif

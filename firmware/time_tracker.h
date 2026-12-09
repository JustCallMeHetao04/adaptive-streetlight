#ifndef TIME_TRACKER_H
#define	TIME_TRACKER_H

#include <xc.h>
#include <stdint.h>
#include <stdbool.h>

// ----- CONFIGURATION -----
// 1 = Modelled Time (1 real sec = 1 clock hour)
// 0 = Actual Time (1 real sec = 1 clock sec)
#define FAST_MODE               1

// --- GLOBAL VARIABLES ---
extern volatile uint8_t hour;
extern volatile uint8_t minute;
extern volatile uint8_t second;
extern volatile uint16_t year;
extern volatile uint8_t month;
extern volatile uint8_t day;

extern volatile bool time_update_flag; 
extern volatile bool wakeup_flag;
extern volatile bool DST_check_flag;

// --- GLOBAL FUNCTIONS ---
void date_init(void);
void time_advance(void);
void LDR_sync_check(uint8_t current_light);
void DST_check_transition(void);
void print_time(void);

#endif
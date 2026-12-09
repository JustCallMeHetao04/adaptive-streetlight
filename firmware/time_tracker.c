#include <xc.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "time_tracker.h"
#include "ADC.h"
#include "LEDarray.h"
#include "interrupts.h"

// ----- CONFIGURATION MACROS -----
// --- START TIME ---
#define START_YEAR              2026
#define START_MONTH             3
#define START_DAY               28
#define START_HOUR              12
#define START_MINUTE            0
#define START_SECOND            0

// --- STATE MACHINE STATES ---
#define STATE_WAITING_ANY       0
#define STATE_EXPECTING_DAWN    1
#define STATE_EXPECTING_DUSK    2
#define STATE_POST_DAWN_WAIT    3
#define STATE_POST_DUSK_WAIT    4

// --- DAWN AND DUSK SETTING ---
#define MIN_DAWN_HOUR           5
#define MAX_DAWN_HOUR           8
#define MIN_DUSK_HOUR           16
#define MAX_DUSK_HOUR           22

// LDR thresholds for dusk and dawn detection
#define DUSK_THRESHOLD 40
#define DAWN_THRESHOLD 80

// ----- GLOBAL VARIABLES -----
volatile uint8_t hour;
volatile uint8_t minute;
volatile uint8_t second;
volatile uint8_t day;
volatile uint8_t month;
volatile uint16_t year;

static bool is_dst = false; 

volatile bool time_update_flag = false;
volatile bool wakeup_flag = false;
volatile bool DST_check_flag = false;

// ----- STATE MACHINE VARIABLES -----
// Initialize directly at definition
static uint8_t sync_state = STATE_WAITING_ANY; 
static uint16_t start_event_mins = 0; 

// Array storing the strings for the days of the week
const char *day_names[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
// Array storing the days in each month
const uint8_t days_per_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

// ----- HELPER FUNCTIONS -----
// Leap year calculator
// is_leap_year(2024) returns true, is_leap_year(2025) returns false)
static bool is_leap_year(uint16_t y) {
    return ((y % 4 == 0) && (y % 100 != 0)) || (y % 400 == 0);
}

//Changes max days of February from 28 to 29 depending on if its a leap year or not
// get_max_days(2, 2024) returns 29, get_max_days(2, 2025) returns 28)
static uint8_t get_max_days(uint8_t m, uint16_t y) {
    //Checks if its February of a leap year
    if (m == 2 && is_leap_year(y)) return 29;
    //Returns days per month as normal
    return days_per_month[m - 1];
}

// Calculates the days of week from day, month and year, returns index
// get_day_of_week (13, 2, 2026) returns 5
static uint8_t get_day_of_week(uint8_t d, uint8_t m, uint16_t y) {
    static int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    y -= m < 3;
    return (y + y/4 - y/100 + y/400 + t[m-1] + d) % 7;
}

// Checks whether DST should be applied for the day/hour
// DST_calc_state(28, 3, 2026, 15) returns false, DST_calc_state(29, 3, 2026, 3) returns true
static bool DST_calc_state(uint8_t d, uint8_t m, uint16_t y, uint8_t h) {
    // Any month from April to September will always be under DST
    if (m > 3 && m < 10) return true;
    // Any month from November to February will never be under DST
    if (m < 3 || m > 10) return false;
    // Checks day of the week of the last day
    uint8_t dow_last_day = get_day_of_week(31, m, y); //Both March and October has 31 days
    // Calculates the last Sunday of the month
    uint8_t last_sunday = 31 - dow_last_day;
    if (m == 3) {
        // DST starts from the last Sunday of March
        if (d > last_sunday) return true;
        if (d < last_sunday) return false;
        // On the last Sunday of March, DST kicks in from 1am
        return (h >= 1);
    }
    if (m == 10) {
        // DST ends on the last Sunday of October
        if (d < last_sunday) return true;
        if (d > last_sunday) return false;
        // On the last Sunday of October, DST stops at 1am
        return (h < 2);
    }
    // fails
    return false;
}

// Checks whether a DST transition has occurred and corrects hour
void DST_check_transition(void) {
    // Check if DST_check_flag has been set
    if (DST_check_flag) {
        // Set flag back to false
        DST_check_flag = false;
        // Only March and October are relevant
        if (month != 3 && month != 10) return;
        // Similar calculations as DST_calc_state
        uint8_t dow_last_day = get_day_of_week(31, month, year);
        uint8_t last_sunday_date = 31 - dow_last_day;
        if (day == last_sunday_date) {
            if (month == 3 && hour == 1 && !is_dst) {
                // Apply DST correction, switch is_dst flag to true
                hour = 2; is_dst = true;
                printf("[DST] Spring Forward! Clock jumped to 02:00\r\n");
            }
            else if (month == 10 && hour == 2 && is_dst) {
                // Apply DST correction, switch is_dst flag to false
                hour = 1; is_dst = false;
                printf("[DST] Fall Back! Clock jumped to 01:00\r\n");
            }
        }
    }
}

// Initialize starting date
void date_init(void) {
    // Initialize variables using Macros
    year = START_YEAR; month = START_MONTH; day = START_DAY; 
    hour = START_HOUR; minute = START_MINUTE; second = START_SECOND;
    
    // Initialize state machine using Macros
    sync_state = STATE_WAITING_ANY;
    
    // Checks whether the first day 
    is_dst = DST_calc_state(day, month, year, hour);
    printf("Time Init. DST Auto-Detected as: %d\r\n", is_dst);
}



// ----- MAIN TIME TRACKER -----

// Function for advancing time for each interrupt
void time_advance(void) {
    // Time advance in fast model time
    #if FAST_MODE == 1
        // Minute resolution
        minute++;
        if (minute >= 60) {
            minute = 0; hour++;
            // Check DST transition and print time every hour
            DST_check_flag = true; time_update_flag = true;
        }
    // Time advance in real time
    #else
        // Second resolution
        second++; 
        // Print time every second
        time_update_flag = true;
        if (second >= 60) {
            second = 0; minute++;
            if (minute >= 60) {
                minute = 0; hour++;
                // Check DST transition every hour
                DST_check_flag = true;
            }
        }
    #endif

    // Day wrapping, same in both modes
    if (hour >= 24) {
        hour = 0;
        if (++day > get_max_days(month, year)) {
            day = 1;
            if (++month > 12) { month = 1; year++; }
            // Check DST, safety net in case DST_check_transition loses track (Optional))
            is_dst = DST_calc_state(day, month, year, hour);
        }
    }
        
    // Wakes up the CPU
    wakeup_flag = true;
}



// ----- DRIFT PREVENTION -----

// Correction part for the drift prevention
static void perform_correction(int error, uint16_t current_mins) {
    // Additional sanity check (should never trigger)
    if (abs(error) > 180) {
        printf("[SYNC] Error too large (%d mins). Ignored.\r\n", error);
        return;
    }
    if (error == 0) return;
    // Calculates new timer value based on differences in minutes
    int new_time_val = current_mins - error;
    // Wraps new timer value by 1440 minutes (1 day) if its below 0 or above and equal 1440
    if (new_time_val < 0) new_time_val += 1440;
    if (new_time_val >= 1440) new_time_val -= 1440;

    // Obtain new hour and minute from new timer value
    hour = new_time_val / 60;
    minute = new_time_val % 60;
    // Reset second to 0 (Optional))
    second = 0;
    
    // --- Timer Reset --- (Optional))
    // Obtain current global interrupt status
    uint8_t gie_status = INTCONbits.GIE;
    // Clears global interrupt
    INTCONbits.GIE = 0;
    #if FAST_MODE == 1
        // Resets Timer3 for fast model time
        TMR3H = 0; TMR3L = 0;
    #else
        // Resets Timer0 for real time
        TMR0H = 0x0B; TMR0L = 0xDC;
    #endif
    // Restore previous global interrupt status
    INTCONbits.GIE = gie_status;

    // Prints new time
    time_update_flag = true;
    printf("[SYNC] Corrected to %02d:%02d:00 (Error was %d)\r\n", hour, minute, error);
}

// Main state machine handling for drift prevention
void LDR_sync_check(uint8_t current_light) {
    // Obtain current minutes
    uint16_t current_mins = (hour * 60) + minute;

    // State Machine
    switch (sync_state) {
        
        // --- IDLE STATE ---
        case STATE_WAITING_ANY:
            // Check current light level
            if (current_light < max_night_brightness && hour >= MIN_DUSK_HOUR && hour <= MAX_DUSK_HOUR) {
                // Dim enough to be dusk, switch to waiting for dawn
                sync_state = STATE_EXPECTING_DAWN;
                // Starts counting minutes
                start_event_mins = current_mins;
                printf("[SYNC] Dusk Detected (%02d:%02d). Waiting for Dawn.\r\n", hour, minute);
            }
            else if (current_light > min_day_brightness && hour >= MIN_DAWN_HOUR && hour <= MAX_DAWN_HOUR) {
                // Bright enough to be dawn, switch to waiting for dusk
                sync_state = STATE_EXPECTING_DUSK;
                // Starts counting minutes
                start_event_mins = current_mins;
                printf("[SYNC] Dawn Detected (%02d:%02d). Waiting for Dusk.\r\n", hour, minute);
            }
            break;

        // --- ACTIVE CYCLES ---
        case STATE_EXPECTING_DAWN:
            // Checks if dawn was ever detected, larger range to make it more robust
            if (hour >= MAX_DAWN_HOUR && hour < MIN_DUSK_HOUR) {
                // Dawn was missed, returns back to waiting
                sync_state = STATE_WAITING_ANY;
                printf("[SYNC] Timeout: Dawn missed. Resetting.\r\n");
            }
            // Dawn was detected
            else if (current_light > min_day_brightness && hour >= 5 && hour <= 8) {
                printf("[SYNC] Second Event: Dawn Detected at %02d:%02d\r\n", hour, minute);
                
                uint16_t night_duration;
                // Calculates total time of night
                if (current_mins >= start_event_mins) night_duration = current_mins - start_event_mins;
                // Wraps around by a day if necessary
                else night_duration = (1440 - start_event_mins) + current_mins;
                
                // Calculates measured midnight
                uint16_t measured_midnight = (start_event_mins + (night_duration / 2)) % 1440;
                // Target midnight is 1am during DST, and 12am when its not
                uint16_t target_midnight = (is_dst) ? 60 : 0; 

                // Calculates error with additional sanity checks
                int error = measured_midnight - target_midnight;
                if (error > 720) error -= 1440;
                if (error < -720) error += 1440;
                
                // Sends error off for correction
                perform_correction(error, current_mins);
                // Waits for next dusk
                sync_state = STATE_POST_DAWN_WAIT; 
            }
            break;

        // Largely the same as STATE_EXPECTING_DAWN
        case STATE_EXPECTING_DUSK:
            if (hour > MAX_DUSK_HOUR || hour < MIN_DAWN_HOUR) {
                sync_state = STATE_WAITING_ANY;
                printf("[SYNC] Timeout: Dusk missed. Resetting.\r\n");
            }
            else if (current_light < max_night_brightness && hour >= MIN_DUSK_HOUR && hour <= MAX_DUSK_HOUR) {
                printf("[SYNC] Second Event: Dusk Detected at %02d:%02d\r\n", hour, minute);
                
                uint16_t day_duration = current_mins - start_event_mins; 
                uint16_t measured_noon = start_event_mins + (day_duration / 2);
                uint16_t target_noon = (is_dst) ? 780 : 720; 

                int error = measured_noon - target_noon;
                
                perform_correction(error, current_mins);
                sync_state = STATE_POST_DUSK_WAIT;
            }
            break;

        // --- POST-CORRECTION BUFFERS ---
        case STATE_POST_DAWN_WAIT:
            // Waits until noon before it starts detecting for dawn/dusk again, such that it doesn't detect dawn immediately
            if (hour >= 12) {
                // Sets state machine back to waiting mode
                sync_state = STATE_WAITING_ANY;
                printf("[SYNC] Noon passed. Ready for next cycle (Dusk).\r\n");
            }
            break;

        // Largely same as STATE_POST_DAWN_WAIT
        case STATE_POST_DUSK_WAIT:
            if (hour == 0) {
                sync_state = STATE_WAITING_ANY;
                printf("[SYNC] Midnight passed. Ready for next cycle (Dawn).\r\n");
            }
            break;
    }
}

// Shows current time
void print_time(void) {
    // Check if time_update_flag has been set
    if (time_update_flag) {
        time_update_flag = false;
        #if FAST_MODE == 1
            if (minute != 0) return; 
        #endif
        // Display hour on LED
        LEDarray_disp_bin(hour);
        // Obtain day of week
        uint8_t dow = get_day_of_week(day, month, year);
        printf("%s %02d/%02d/%04d - %02d:%02d:%02d (DST:%d) [State:%d]\r\n", 
            day_names[dow], day, month, year, hour, minute, second, is_dst, sync_state);
    }
}
#include <xc.h>
#include <stdint.h>
#include <stdbool.h>
#include "LED.h"
#include "time_tracker.h"

#define LAMP_TRIS   TRISHbits.TRISH3
#define LAMP_LAT    LATHbits.LATH3

#define QUIET_START_HOUR  1u
#define QUIET_END_HOUR    5u

static inline bool in_quiet_hours(uint8_t h)
{
    return (h >= QUIET_START_HOUR) && (h < QUIET_END_HOUR);
}

#define LAMP_ON_THRESHOLD   40u    // darker than this -> turn ON
#define LAMP_OFF_THRESHOLD  80u   // brighter than this -> turn OFF

static bool lamp_is_on = false;

static inline void lamp_apply(bool on)
{
    LAMP_LAT = on ? 1 : 0;
    lamp_is_on = on;
}

void LED_init(void)
{
    LAMP_TRIS = 0;
    lamp_apply(false);   // start OFF
}

void LED_update(uint8_t light_level)
{
    /* Quiet hours */
    if (in_quiet_hours(hour)) {
        lamp_apply(false);
        return;
    }

    /* LDR */
    if (!lamp_is_on) {
        if (light_level < LAMP_ON_THRESHOLD) {
            lamp_apply(true);
        }
    } else {
        if (light_level > LAMP_OFF_THRESHOLD) {
            lamp_apply(false);
        }
    }
}

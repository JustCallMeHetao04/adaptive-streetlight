#include <stdio.h>
#include "LED.h"

struct demo_direction TRISHbits;
struct demo_latch LATHbits;
uint8_t hour;

int main(void)
{
    const struct {
        const char *time;
        uint8_t hour, light, expected;
    } samples[] = {
        {"17:00", 17, 90, 0}, {"18:00", 18, 35, 1}, {"18:05", 18, 60, 1},
        {"00:59", 0, 20, 1}, {"01:00", 1, 20, 0}, {"04:59", 4, 20, 0},
        {"05:00", 5, 20, 1}, {"06:00", 6, 80, 1}, {"06:05", 6, 81, 0}
    };
    LED_init();
    puts("Time   Light   Lamp");
    for (size_t i = 0; i < sizeof samples / sizeof samples[0]; ++i) {
        hour = samples[i].hour;
        LED_update(samples[i].light);
        printf("%s  %5u   %s\n", samples[i].time, (unsigned)samples[i].light,
               LATHbits.LATH3 ? "ON" : "OFF");
        if (LATHbits.LATH3 != samples[i].expected) return 1;
    }
    return 0;
}

#ifndef LED_H
#define LED_H

#include <xc.h>
#include <stdint.h>

void LED_init(void);

void LED_update(uint8_t light_level);

#endif

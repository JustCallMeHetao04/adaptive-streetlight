#ifndef DEMO_XC_H
#define DEMO_XC_H
/* Host substitutes for the two PIC register fields the lamp driver uses. */
struct demo_direction { unsigned TRISH3; };
struct demo_latch { unsigned LATH3; };
extern struct demo_direction TRISHbits;
extern struct demo_latch LATHbits;
#endif

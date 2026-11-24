#ifndef US_H
#define US_H

#include <stdio.h>
#include <avr/interrupt.h>

#define US_PORT PORTD
#define US_PIN PIND
#define US_OUT_PIN PD6
#define US_IN_PIN PD7  //PCINT23
#define US_to_cm 119

#define set(port, pin)    ((port) |= (1 << (pin)))
#define clear(port, pin)  ((port) &= ~(1 << (pin)))

typedef enum {
    US_idle,
    US_waiting,
    US_cooldown,
    US_timeout    
}US_status;

void US_init(void);
void US_process(void);
void US_getdistance(int *dis_cm);


#endif 
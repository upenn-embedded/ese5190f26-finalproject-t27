#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>

#define set(reg, bit)   ((reg) |= (1 << (bit)))
#define clear(reg, bit) ((reg) &= ~(1 << (bit)))

#define MIN_DUTY 90   /* lowest duty where the motors still start; tune by testing */

typedef enum { FORWARD, REVERSE, BRAKE } dir_t;

void motors_init(void)
{
    /* PWM and direction pins as outputs */
    DDRD |= (1 << PD2) | (1 << PD3) | (1 << PD4) | (1 << PD5) | (1 << PD6) | (1 << PD7);
    set(DDRC, PC1);

    /* Timer0: Fast PWM, non-inverting on OC0A and OC0B, prescaler 64 (~976 Hz) */
    TCCR0A = (1 << COM0A1) | (1 << COM0B1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS01) | (1 << CS00);
    OCR0A = 0;
    OCR0B = 0;

    set(PORTC, PC1);   /* STBY high: driver on */
}

static uint8_t limit(uint8_t speed)
{
    if (speed > 0 && speed < MIN_DUTY) return MIN_DUTY;
    return speed;
}

void motor_left(dir_t dir, uint8_t speed)
{
    switch (dir) {
        case FORWARD: set(PORTD, PD2);   clear(PORTD, PD3); break;
        case REVERSE: clear(PORTD, PD2); set(PORTD, PD3);   break;
        default:      set(PORTD, PD2);   set(PORTD, PD3);   speed = 0; break;
    }
    OCR0A = limit(speed);
}

void motor_right(dir_t dir, uint8_t speed)
{
    switch (dir) {
        case FORWARD: set(PORTD, PD4);   clear(PORTD, PD7); break;
        case REVERSE: clear(PORTD, PD4); set(PORTD, PD7);   break;
        default:      set(PORTD, PD4);   set(PORTD, PD7);   speed = 0; break;
    }
    OCR0B = limit(speed);
}

void rover_forward(uint8_t s) { motor_left(FORWARD, s); motor_right(FORWARD, s); }
void rover_reverse(uint8_t s) { motor_left(REVERSE, s); motor_right(REVERSE, s); }
void rover_left(uint8_t s)    { motor_left(REVERSE, s); motor_right(FORWARD, s); }
void rover_right(uint8_t s)   { motor_left(FORWARD, s); motor_right(REVERSE, s); }
void rover_stop(void)         { motor_left(BRAKE, 0);   motor_right(BRAKE, 0); }

int main(void)
{
    motors_init();

    while (1) {
        rover_forward(180); _delay_ms(2000);
        rover_stop();       _delay_ms(1000);
        rover_reverse(180); _delay_ms(2000);
        rover_stop();       _delay_ms(1000);
        rover_left(160);    _delay_ms(1000);
        rover_right(160);   _delay_ms(1000);
        rover_stop();       _delay_ms(2000);
    }
}

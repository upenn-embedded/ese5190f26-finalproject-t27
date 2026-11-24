#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>

// LEFT SIDE
// PD2 = AIN1 + BIN1
// PD3 = AIN2 + BIN2
// PD5 = PWMA + PWMB

// RIGHT SIDE
// PB0 = AIN1 + BIN1
// PB1 = AIN2 + BIN2
// PB2 = PWMA + PWMB

// BOTH DRIVERS
// PD4 = STBY

void motors_init(void)
{
    DDRD |= (1 << PD2);
    DDRD |= (1 << PD3);
    DDRD |= (1 << PD4);
    DDRD |= (1 << PD5);

    DDRB |= (1 << PB0);
    DDRB |= (1 << PB1);
    DDRB |= (1 << PB2);

    // Enable both motor drivers
    PORTD |= (1 << PD4);

    // Start stopped
    PORTD &= ~(1 << PD5);
    PORTB &= ~(1 << PB2);
}

void stop_all(void)
{
    PORTD &= ~(1 << PD5);
    PORTB &= ~(1 << PB2);
}

int main(void)
{
    motors_init();

    while (1)
    {
        // LEFT SIDE FORWARD
        PORTD |= (1 << PD5);

        PORTD &= ~(1 << PD2);
        PORTD |= (1 << PD3);

        _delay_ms(3000);

        stop_all();
        _delay_ms(2000);


        // LEFT SIDE BACKWARD
        PORTD |= (1 << PD5);

        PORTD |= (1 << PD2);
        PORTD &= ~(1 << PD3);

        _delay_ms(3000);

        stop_all();
        _delay_ms(2000);


        // RIGHT SIDE DIRECTION A
        PORTB |= (1 << PB2);

        PORTB |= (1 << PB0);
        PORTB &= ~(1 << PB1);

        _delay_ms(3000);

        stop_all();
        _delay_ms(2000);


        // RIGHT SIDE DIRECTION B
        PORTB |= (1 << PB2);

        PORTB &= ~(1 << PB0);
        PORTB |= (1 << PB1);

        _delay_ms(3000);

        stop_all();
        _delay_ms(3000);
    }
}

#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>

int main(void)
{
    // PD6 = OC0A PWM output
    DDRD |= (1 << PD6);

    // Fast PWM, non-inverting on OC0A
    TCCR0A =
        (1 << COM0A1) |
        (1 << WGM01) |
        (1 << WGM00);

    // Prescaler = 64
    TCCR0B =
        (1 << CS01) |
        (1 << CS00);

    while (1)
    {
        // 31%
        OCR0A = 80;
        _delay_ms(3000);

        // 63%
        OCR0A = 160;
        _delay_ms(3000);

        // 90%
        OCR0A = 230;
        _delay_ms(3000);
    }
}

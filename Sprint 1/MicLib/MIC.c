
#include "MIC.h"

static volatile uint16_t mic_min = 1023;
static volatile uint16_t mic_max = 0;
static volatile uint16_t mic_count = 0;

static volatile uint16_t mic_sample_amplitude = 0;
static volatile uint8_t mic_data_ready = 0;

static int mic_amplitude = 0;
static uint8_t mic_result_ready = 0;

void
MIC_init(void) {
    //---------------------------------------------
    // Configure ADC input
    //---------------------------------------------

    // Select ADC channel, AVCC reference
    ADMUX = (1 << REFS0) | MIC_ADC_CHANNEL;

    // Disable digital input on ADC0
    DIDR0 |= (1 << ADC0D);

    // Select lower ADC channels (ATmega2560)
    ADCSRB &= ~(1 << MUX5);

    //---------------------------------------------
    // Configure ADC
    //---------------------------------------------

    // Enable ADC, auto trigger, ADC interrupt
    // Prescaler 128
    ADCSRA = (1 << ADEN) | (1 << ADATE) | (1 << ADIE) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);

    // Free-running mode
    ADCSRB &= ~((1 << ADTS2) | (1 << ADTS1) | (1 << ADTS0));

    //---------------------------------------------
    // Initialize measurements
    //---------------------------------------------

    mic_min = 1023;
    mic_max = 0;
    mic_count = 0;

    mic_sample_amplitude = 0;
    mic_data_ready = 0;

    mic_amplitude = 0;
    mic_result_ready = 0;

    //---------------------------------------------
    // Start ADC conversions
    //---------------------------------------------

    ADCSRA |= (1 << ADSC);
}

void
MIC_process(void) {
    uint16_t amplitude;
    uint8_t ready = 0;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        if (mic_data_ready) {
            amplitude = mic_sample_amplitude;
            mic_data_ready = 0;
            ready = 1;
        }
    }

    if (ready) {
        mic_amplitude = amplitude;
        mic_result_ready = 1;
    }
}

void
MIC_getamplitude(int *amplitude) {
    if (mic_result_ready && amplitude != 0) {
        *amplitude = mic_amplitude;
        mic_result_ready = 0;
    }
}

//---------------------------------------------
// ADC conversion complete interrupt
//---------------------------------------------

ISR(ADC_vect) {
    uint16_t sample = ADC;

    // Track minimum and maximum
    if (sample < mic_min) {
        mic_min = sample;
    }

    if (sample > mic_max) {
        mic_max = sample;
    }

    mic_count++;

    //---------------------------------------------
    // Sampling window complete
    //---------------------------------------------

    if (mic_count >= MIC_SAMPLES) {
        mic_sample_amplitude = mic_max - mic_min;
        mic_data_ready = 1;

        // Reset for next window
        mic_min = 1023;
        mic_max = 0;
        mic_count = 0;
    }
}

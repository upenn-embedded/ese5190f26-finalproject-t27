#ifndef MIC_H
#define MIC_H

#include <avr/interrupt.h>
#include <avr/io.h>
#include <stdint.h>
#include <util/atomic.h>

#define MIC_ADC_CHANNEL 0
#define MIC_SAMPLES     256

void MIC_init(void);
void MIC_process(void);

// Returns 1 if a new measurement was retrieved.
uint8_t MIC_getamplitude(int *amplitude);

#endif

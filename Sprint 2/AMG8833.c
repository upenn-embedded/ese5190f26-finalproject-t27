//
//  Function: AMG8833 Main.C
//  Author: Mark Lee
//  Updated: 11/19/2026
//

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <stdio.h>
#include "uart.h"
#include "AMG8833/i2c.h"
#include "AMG8833/AMG8833.h"

float AMGThermo[64];

int main()
{
    DDRB |= (1 << PB5);
    PORTB |= ( 1<< PB5);
    
    AMG_Status amg_stat;
    float thermist = 0;
    int i;
    
    uart_init();
    i2c_init();
    amg_stat = AMG_init();
    
    if(amg_stat != AMG_OK)
    {
        printf("AMG8833 Initilization Failure");
    }
    
    while(1)
    {
        amg_stat = Get_AMG_Thermistor(&thermist); // Read thermistor register
        if(amg_stat == AMG_OK)
        {
            printf("AMG Data: %.2f\n\r", thermist);
        }
        else
        {
            printf("Error Code: %d\n\r", amg_stat);
        }
        //----------------------------------------
        
        amg_stat = Get_AMG_Thermo_Array(AMGThermo); // Read thermistor register
        if(amg_stat == AMG_OK)
        {

            printf("AMG Array Data Get\n\r");
            for(i=0;i<64;i++)
            {
                printf("%.2f ", AMGThermo[i]);
            }
            printf("\n\r");
            
        }
        else
        {
            printf("Error Code: %d\n\r", amg_stat);
        }
        delayms(100);
        PORTB ^= ( 1<< PB5);    
    }
    
    
    
    
    return 0;
}
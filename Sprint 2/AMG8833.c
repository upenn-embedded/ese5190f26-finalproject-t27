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

#pragma pack(push, 1)
typedef struct{
    uint8_t header[2];
    uint8_t typeid;
    uint8_t datalength;
    float data[64];
    uint8_t crc;
}AMG_UART_Data;
#pragma pack(pop)

void uart0_putchar(char c) {
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = c;
}

void uart0_put_struct(const void *data, uint16_t size)
{
    uint16_t i;
    
    const uint8_t *byte_ptr = (const uint8_t *)data;
    for(i=0; i<size; i++)
    {
        uart0_putchar(*(byte_ptr+i));
    }
    
}

uint8_t CRC_cal(const void *data, uint16_t size)
{
    uint16_t i;
    uint8_t crctmp = 0; //CRC initial value
    
    const uint8_t *byte_ptr = (const uint8_t *)data;
    for(i=0; i< (size-1); i++)
    {
        crctmp ^= *(byte_ptr+i);
    } 
    return crctmp;
}

int main()
{
    DDRB |= (1 << PB5);
    PORTB |= ( 1<< PB5);
    
    AMG_UART_Data amg_uart;
    AMG_Status amg_stat;
    
    float thermist = 0;
    int i;
   
    uart_init();
    i2c_init();
    amg_stat = AMG_init();
    amg_uart.header[0] = 0x7A;
    amg_uart.header[1] = 0xB8;
    amg_uart.typeid = 0x11;
    amg_uart.datalength = 64;   
        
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

        //    printf("AMG Array Data Get\n\r");
            for(i=0;i<64;i++)
            {
       //         printf("%.2f ", AMGThermo[i]);
                amg_uart.data[i] = AMGThermo[i];
            }
       //     printf("\n\r");
            
        }
        else
        {
            printf("Error Code: %d\n\r", amg_stat);
        }
        delayms(100);
        PORTB ^= ( 1<< PB5); 
        amg_uart.crc = CRC_cal(&amg_uart, sizeof(amg_uart));
    //    printf("STRUCT TEST:");
        uart0_put_struct(&amg_uart, sizeof(amg_uart));
     //   printf("END STRUCT");
    }
    
    
    
    
    return 0;
}
/* 
 * File:   newmain.c
 * Author: Yen-Chang Lee
 * Topic:  Test US function
 * Created on 11/11/2026
 */

#define F_CPU 16000000UL 
#include <xc.h>
#include <util/delay.h> 
#include "USlib\US.h"
#include "uart.h"

int main(void) {
    
    int USdis = 0;

    DDRD |= (1<< US_OUT_PIN);
    clear(PORTD, US_OUT_PIN);
    
    DDRD &= ~(1<< US_IN_PIN);
    
    uart_init();
    US_init();
    
    sei();
    
    
    while (1) {
        US_process();
        US_getdistance(&USdis);
        if(USdis)
        {
            printf("%dCM\n\r", USdis);
            USdis=0;
            _delay_ms(200);
        }
     //   _delay_ms(100);
    }
    return 0;
}
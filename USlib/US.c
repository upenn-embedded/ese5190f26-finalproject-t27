#include "US.h"


/*
 * Created: 11/11/2026
 * Author: Yen-Chang Lee
 * Function: For ultrasonic sensor US-100
*/

typedef enum US_status {
    US_idle,
    US_waiting,
    US_cooldown,
    US_timeout    
};

static volatile enum US_status sensor_stat = US_idle;
static volatile uint16_t sensor_start_time = 0;
static volatile uint16_t sensor_end_time =0;
static volatile uint16_t sensor_distance_cm =0;
static volatile uint8_t US_data_ready = 0;
static volatile uint8_t US_timeout_flag = 0;

void US_init(void)
{
//--------------------------------------------
// Clear trigger and ECHO pin
//--------------------------------------------

    clear(US_PORT, US_IN_PIN);
    clear(US_PORT, US_OUT_PIN);
//---------------------------------------------
//  Timer 4: for US sensor, mode 0
//---------------------------------------------
    TCCR4A &= ~(( 1<< WGM41) | (1<< WGM40));
    TCCR4B &= ~(( 1<< WGM43) | (1<< WGM42)); //set timer 4 operation mode 0: normal mode
    TIMSK4 |=  (1 << TOIE4); //enable timer1 overflow interrupt

//--------------------------------------------------------
// set PCINT interrupt, PCINT23 for US ECHO detect
//--------------------------------------------------------
    PCMSK2 |= (1<<PCINT23); 
    PCICR  |= (1<< PCIE2); //enable PCINT23 interrupt





}//end US_init


void US_process(void)
{
    int j;
    switch(sensor_stat)
    {
        case US_idle:
                sensor_start_time = 0;
                sensor_end_time = 0;

                TCNT4=0;
                
                set(US_PORT, US_OUT_PIN);
                for(j=0;j<=50;j++) //delay 10us
                {
                    __asm__ volatile ("nop");
                }    
                clear(US_PORT, US_OUT_PIN);   
                
                sensor_stat = US_waiting;     
                PCIFR |= (1 << PCIF2);
                TIFR4 |= (1 << TOV4);
                
                PCICR |= (1<< PCIE2); //enable PCINT23 interrupt
                TIMSK4 |= (1 << TOIE4); //enable timer4 overflow interrupt
                
                TCCR4B &= ~((1<< CS42) | (1<< CS40)); //set timer4 clock prescaler 8 and start timer
                TCCR4B |=  (1<< CS41);
            break;
        case US_waiting:
                if(US_data_ready)
                {
                    sensor_distance_cm = ( sensor_end_time - sensor_start_time) / US_to_cm ;
                    US_data_ready = 0;
                    sensor_stat = US_cooldown;
                }
                else if(US_timeout_flag)
                {
                    sensor_stat = US_timeout;
                }
                 
            break;
        case US_cooldown:
                if(US_timeout_flag)
                {
                    US_timeout_flag = 0;
                    sensor_stat = US_idle;
                }
            break;
        case US_timeout:
                if(US_timeout_flag)
                {
                    US_timeout_flag = 0;
                    sensor_distance_cm = 9999;
                    sensor_stat = US_idle;
                }
            break;




    }//end switch

}//end US_process



void US_getdistance(int *dis_cm)
{
    if(sensor_distance_cm)
    {
        *dis_cm = sensor_distance_cm;
        sensor_distance_cm = 0;
    } 

}//end US_getdistance


ISR(PCINT2_vect)
{  
    if(sensor_stat != US_waiting)
    {
        return;
    }
    
    if(US_PIN & (1 << US_IN_PIN ))
    {
        sensor_start_time = TCNT4;

    }
    else
    {
        if(sensor_start_time != 0 )
        {
            sensor_end_time = TCNT4;
            US_data_ready = 1;
            PCICR &= ~(1<< PCIE2); //diable PCINT23 interrupt
        }
    }

}//end ISR PCINT2_vect

ISR(TIMER4_OVF_vect)
{
    TCCR4B &= ~((1<< CS42) |(1<< CS41) |(1<< CS40)); //disable timer1 
    PCICR &= ~(1<< PCIE2); //diable PCINT23 interrupt
    TIMSK4 &= ~(1 << TOIE4); //disable timer4 overflow interrupt
    US_timeout_flag = 1;
}//end TIMER4_OVF_vect
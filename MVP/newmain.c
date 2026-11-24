//
//  Function: AMG8833 Main.C
//  Author: Mark Lee
//  Updated: 11/19/2026
//


#define F_CPU 16000000UL


#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <stdio.h>
#include "uart.h"
#include "AMG8833/i2c.h"
#include "AMG8833/AMG8833.h"
#include "US_lib/US.h"


#define MICIN_PIN PC0

//------------------define structure
#pragma pack(push, 1)
typedef struct{
    uint8_t header[2];
    uint8_t typeid;
    uint16_t typepacknum;
    uint32_t totalpacknum;
    uint16_t datalength;
    float data[64];
    uint8_t crc;
}AMG_UART_Data;

typedef struct{
    uint8_t header[2];
    uint8_t typeid;
    uint16_t typepacknum;
    uint32_t totalpacknum;
    uint16_t datalength;
    uint16_t data;
    uint8_t crc;
}Sono_Data;

typedef struct{
    uint8_t header[2];
    uint8_t typeid;
    uint16_t typepacknum;
    uint32_t totalpacknum;
    uint16_t datalength;
    uint8_t data[32];
    uint8_t crc;
}Mic_Data;
#pragma pack(pop)

//------------define variables


float AMGThermo[64];
volatile uint8_t mic_sample = 0;
volatile uint8_t new_sample_flag = 0;
volatile uint8_t micIndex=0;
volatile uint16_t micBuffIndex=0;
volatile uint8_t micToSendIndex = 0;
volatile uint8_t micBuffFullFlag = 0;

volatile int jackhead_x = 0;
volatile int jackhead_y = 0;

volatile uint8_t uart_jack_flag = 0;
volatile uint8_t uart_rxlen = 0;

volatile uint8_t uart_rx_buff[30];

volatile uint8_t AMG_get_flag = 0 ;

//--------------declare struct
Sono_Data sn_data;
AMG_UART_Data amg_uart;
AMG_Status amg_stat;
Mic_Data mic_data[2];  


//-----------------functions start here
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

void timer1_init(void) {
    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS11); // CTC mode for ADC autotrigger, N = 8  
    OCR1A = 180;  //sampling rate=11k
    OCR1B = 90;   
    TIMSK1 |= (1 << OCIE1B); 
}


//------------------------main function
int main()
{
    DDRB |= (1 << PB5);
    PORTB |= ( 1<< PB5);
    
    DDRD |= (1<< US_OUT_PIN);
    clear(PORTD, US_OUT_PIN);
    
    DDRD &= ~(1<< US_IN_PIN);
    
    DDRC &= ~(1 << MICIN_PIN); // PC0 as ADC input
    
    float thermist = 0;
    int i;
    int USdis = 0;
    uint8_t amg_index = 0;
    volatile uint8_t micsend = 0;


    uart_init();
    i2c_init();
    US_init();
    timer1_init();
    
 //-----------------ADC setting
    PRR0 &= ~(1 << PRADC);
    ADMUX = (1 << REFS0) | (1 << ADLAR);  // 8 bit ADC
    ADCSRA = (1 << ADPS2);                // Prescaler = 16 -> 1MHz ADC clock
    ADCSRA |= (1 << ADATE);               // Auto-trigger mode
    ADCSRB = (1 << ADTS2) | (1 << ADTS0); // Trigger source: Timer1 Compare Match B
    DIDR0 |= (1 << ADC0D);                // Disable digital input on PC0
    ADCSRA |= (1 << ADEN) | (1 << ADIE);  // Enable ADC 
    
    amg_stat = AMG_init();
    amg_uart.header[0] = 0x7A;
    amg_uart.header[1] = 0xB8;
    amg_uart.typeid = 0x11;
    amg_uart.datalength = 64*4; 
    
    sn_data.header[0] = 0x7A;
    sn_data.header[1] = 0xB8;
    sn_data.typeid = 0x22;
    sn_data.datalength = 1*2; 
    

    mic_data[0].header[0] = 0x7A;
    mic_data[0].header[1] = 0xB8;
    mic_data[0].typeid = 0x33;
    mic_data[0].datalength = 1*32; 
    
    mic_data[1].header[0] = 0x7A;
    mic_data[1].header[1] = 0xB8;
    mic_data[1].typeid = 0x33;
    mic_data[1].datalength = 1*32; 
    
    
        
    if(amg_stat != AMG_OK)
    {
        printf("AMG8833 Initilization Failure");
    }
    
    UCSR0B |= (1 << RXEN0) | (1 << RXCIE0);    // UART 0  interrrupt enable
    sei();
    
    while(1)
    {
        US_process();
        US_getdistance(&USdis);
        if(USdis)
        {
  //          printf("%dCM\n\r", USdis);
            sn_data.data = jackhead_x; //testing for jackhead!!!!!!!!!!!!!!!!!!!!!
            USdis=0;     
            sn_data.crc = CRC_cal(&sn_data, sizeof(sn_data));
            uart0_put_struct(&sn_data, sizeof(sn_data));
        }
/*       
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

*/      
     //   amg_index = 40;
        if(amg_index >= 70)
        {
            amg_stat = Get_AMG_Thermo_Array(AMGThermo); // Read thermistor register
            AMG_get_flag = 1;
            amg_index = 0 ;
        }
              
        if (micBuffFullFlag)
        {
            micsend = micToSendIndex;
            micBuffFullFlag = 0;
            mic_data[micsend].crc = CRC_cal(&mic_data[micsend], sizeof(Mic_Data));
            uart0_put_struct(&mic_data[micsend], sizeof(Mic_Data));
            amg_index++;
        }
        
        PORTB ^= ( 1<< PB5); 
        
        if(AMG_get_flag == 1)      
        {
            if(amg_stat == AMG_OK)           
       
            {    
        //    printf("AMG Array Data Get\n\r");
                for(i=0;i<64;i++)
                {
       //         printf("%.2f ", AMGThermo[i]);
                    amg_uart.data[i] = AMGThermo[i];
                }
       //     printf("\n\r");
                amg_uart.crc = CRC_cal(&amg_uart, sizeof(amg_uart)); 
                uart0_put_struct(&amg_uart, sizeof(amg_uart));
            
            }
            else
            {
                printf("Error Code: %d\n\r", amg_stat);
            }
            AMG_get_flag = 0;
        }

    //    printf("STRUCT TEST:");


     //   printf("END STRUCT");

        
    //    delayms(500);
    }
    
    
    
    
    return 0;
}


ISR(TIMER1_COMPB_vect) {

}

ISR(ADC_vect) {
    new_sample_flag = 1;
    mic_data[micIndex].data[micBuffIndex] = ADCH;
    micBuffIndex++;
    if(micBuffIndex==32)
    {
        micBuffIndex =0;
        micToSendIndex = micIndex;
        micIndex ^= 1;
        micBuffFullFlag = 1;
    }    
}

ISR(USART0_RX_vect)
{

    uint8_t uartTmp;
   
    uartTmp =UDR0;
    if(uart_rxlen == 0)
    {
      if(uartTmp == 0xCC)
     {
       uart_rx_buff[uart_rxlen] = uartTmp;
      }
     else
     {
      return;
     }
    }

    if(uart_rxlen ==1)
    {
      if(uartTmp == 0x01)
     {
       uart_rx_buff[uart_rxlen] = uartTmp;
      }
     else
     {
      uart_rxlen = 0;
      return;
     }
    }

   if(uart_rxlen>=2)
   {
        uart_rx_buff[uart_rxlen] = uartTmp;      
        if(uart_rxlen >= 20)
        {
            uart_rxlen = 0;
            return;
        }
   }
   if(uart_rxlen == 3)
   {
        jackhead_x = (int)(int8_t)uart_rx_buff[2];
        jackhead_y = (int)(int8_t)uart_rx_buff[3];
        uart_rxlen = 0;
        return;
   }
  uart_rxlen++;  
}

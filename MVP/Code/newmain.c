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
#include <stdlib.h>
#include "uart.h"
#include "AMG8833/i2c.h"
#include "AMG8833/AMG8833.h"
#include "US_lib/US.h"
#include "ST7735.h"
#include "LCD_GFX.h"


#define MICIN_PIN PC0

#define SCREEN_W 160
#define SCREEN_H 128

#define DETECT_HEAT  1
#define DETECT_SOUND 2
#define DETECT_BOTH  3
#define TooCloseDistance 10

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
volatile int move_speed = 0;
volatile uint8_t anteback = 0;
volatile int turn_speed =0;
volatile uint8_t rightleft = 0;

volatile uint8_t clearscr = 0;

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

void timer1_init(void)
{
    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS11); // CTC mode for ADC autotrigger, N = 8  
    OCR1A = 180;  //sampling rate=11k
    OCR1B = 90;   
    TIMSK1 |= (1 << OCIE1B); 
}

void timer0_init(void)
{
    //---------------------------------------------
//  PWM waveform generation: timer 0, mode 5, PCPWM for motor
//---------------------------------------------
    
    //for PCPWM mode 5 on timer 0
    TCCR0B |=  (1<< WGM02); //set timer 0 operation mode 5: Phase correct PWM TOP
    TCCR0A &= ~(1<< WGM01);
    TCCR0A |=  (1<< WGM00);
    
    TCCR0A |=  (1<< COM0B1); //set compare output mode 1 for OC0B-PD5
    TCCR0A &= ~(1<< COM0B0); 
              
    OCR0A = 150; 
    OCR0B = 0;
    
    TCCR0B &= ~ (1<< CS02); //start timer 0 and produce PWM waveform, N = 8
    TCCR0B |= (1<< CS01);
    TCCR0B &= ~(1<< CS00);
}

void timer2_init(void)
{
    //---------------------------------------------
//  PWM waveform generation: timer 2, mode 5, PCPWM for motor
//---------------------------------------------
    
    //for PCPWM mode 5 on timer 2
    TCCR2B |=  (1<< WGM22); //set timer 2 operation mode 5: Phase correct PWM TOP
    TCCR2A &= ~(1<< WGM21);
    TCCR2A |=  (1<< WGM20);
    
    TCCR2A |=  (1<< COM2B1); //set compare output mode 1 for OC2B-PD3
    TCCR2A &= ~(1<< COM2B0); 
              
    OCR2A = 150; 
    OCR2B = 0;
    
    TCCR2B &= ~ (1<< CS22); //start timer 2 and produce PWM waveform, N = 8
    TCCR2B |= (1<< CS21);
    TCCR2B &= ~(1<< CS20);
}


void DrawRover(uint8_t x, uint8_t y)
{
    LCD_drawBlock(x, y, x + 44, y + 17, WHITE);          // main body
    LCD_drawBlock(x + 17, y - 9, x + 27, y, GREEN);     // top sensor
    LCD_drawCircle(x + 8, y + 21, 6, WHITE);             // left wheel
    LCD_drawCircle(x + 36, y + 21, 6, WHITE);            // right wheel
    LCD_drawCircle(x + 8, y + 21, 2, BLACK);             // left wheel center
    LCD_drawCircle(x + 36, y + 21, 2, BLACK);            // right wheel center
}

// Draw a reusable colored bar at the top of a screen.
void DrawHeader(char *text, uint16_t color)
{
    LCD_drawBlock(0, 0, SCREEN_W - 1, 13, color);
    LCD_drawString(4, 3, text, BLACK, color);
}

// Boot / home screen.
void Screen_Boot(void)
{
    LCD_setScreen(BLACK);

    LCD_drawString(18, 10, "SEARCH AND", GREEN, BLACK);
    LCD_drawString(15, 22, "RESCUE ROVER", GREEN, BLACK);

    DrawRover(57, 55);

    // Startup checks.
    LCD_drawString(10, 92, "LCD: OK", WHITE, BLACK);
    LCD_drawString(10, 102, "WIFI: ...", WHITE, BLACK);
    LCD_drawString(10, 112, "SENSORS: ...", WHITE, BLACK);
}

// Update only the changing startup text instead of
// redrawing the entire screen.
void Screen_BootComplete(void)
{
    LCD_drawBlock(10, 102, 120, 125, BLACK);

    LCD_drawString(10, 102, "WIFI: OK", GREEN, BLACK);
    LCD_drawString(10, 112, "SENSORS: OK", GREEN, BLACK);
}

// Draw one square of the 8x8 heat map.
void DrawHeatCell(uint8_t row, uint8_t col, uint16_t color)
{
    uint8_t x = 78 + col * 8;
    uint8_t y = 33 + row * 8;

    LCD_drawBlock(x, y, x + 6, y + 6, color);
}

// Temporary heat map for testing the LCD.
// Later the colors can come from actual sensor readings.
void DrawHeatMap(void)
{
    for (uint8_t row = 0; row < 8; row++)
    {
        for (uint8_t col = 0; col < 8; col++)
        {
            uint16_t color = BLUE;

            // Center region is shown as hotter.
            if (row >= 3 && row <= 4 && col >= 3 && col <= 4)
                color = RED;

            else if (row >= 2 && row <= 5 && col >= 2 && col <= 5)
                color = YELLOW;

            DrawHeatCell(row, col, color);
        }
    }
}

// Main live-search screen.
void Screen_Searching(void)
{
    LCD_setScreen(BLACK);
    DrawHeader("SEARCHING", GREEN);

    LCD_drawString(5, 27, "STATUS:", WHITE, BLACK);
    LCD_drawString(5, 38, "MOVING", GREEN, BLACK);

    // Sensor values are placeholders until those parts are added.
    LCD_drawString(5, 60, "SOUND:", WHITE, BLACK);
    LCD_drawString(5, 71, "---", YELLOW, BLACK);

    LCD_drawString(5, 92, "HEAT:", WHITE, BLACK);
    LCD_drawString(5, 103, "---", YELLOW, BLACK);

    // Heat map displayed on right side.
    LCD_drawString(92, 20, "HEAT", WHITE, BLACK);
    DrawHeatMap();
}

// Obstacle-warning screen.
// No distance value is used yet.
void Screen_Obstacle(void)
{
    LCD_setScreen(BLACK);
    DrawHeader("WARNING", RED);

    LCD_drawString(43, 35, "OBSTACLE", RED, BLACK);
    LCD_drawString(48, 50, "STOPPED", RED, BLACK);

    LCD_drawString(25, 82, "WAITING FOR", WHITE, BLACK);
    LCD_drawString(48, 94, "CLEAR", WHITE, BLACK);
}

// Person-found alert.
// detectionType determines which sensor caused the alert.
void Screen_PersonFound(uint8_t detectionType)
{
    LCD_setScreen(BLACK);
    DrawHeader("ALERT", RED);

    LCD_drawString(35, 35, "PERSON FOUND", RED, BLACK);
    LCD_drawString(47, 57, "DETECTED:", WHITE, BLACK);

    if (detectionType == DETECT_HEAT)
    {
        LCD_drawString(63, 74, "HEAT", RED, BLACK);
    }

    else if (detectionType == DETECT_SOUND)
    {
        LCD_drawString(57, 74, "SOUND", YELLOW, BLACK);
    }

    else
    {
        LCD_drawString(62, 74, "BOTH", RED, BLACK);
    }

    LCD_drawString(26, 102, "ALERTING OPERATOR", WHITE, BLACK);
}

// Flash PERSON FOUND to make the alert stand out.
void FlashPersonFound(uint8_t detectionType)
{
    for (uint8_t i = 0; i < 4; i++)
    {
        Screen_PersonFound(detectionType);
        _delay_ms(250);

        // Erase only the alert text region.
        LCD_drawBlock(28, 29, 135, 49, BLACK);
        _delay_ms(250);
    }

    Screen_PersonFound(detectionType);
}

// Screen shown after operator confirms the alert.
void Screen_HelpComing(void)
{
    LCD_setScreen(BLACK);
    DrawHeader("RESCUE CONFIRMED", GREEN);

    LCD_drawString(43, 37, "STAY CALM", GREEN, BLACK);
    LCD_drawString(27, 58, "HELP IS ON THE", WHITE, BLACK);
    LCD_drawString(59, 72, "WAY", WHITE, BLACK);

    DrawRover(58, 95);
}

// Connection-loss safety screen.
void Screen_WifiLost(void)
{
    LCD_setScreen(BLACK);
    DrawHeader("CONNECTION LOST", RED);

    LCD_drawString(44, 39, "WI-FI LOST", RED, BLACK);
    LCD_drawString(30, 61, "ROVER STOPPED", WHITE, BLACK);
    LCD_drawString(25, 83, "WAITING TO", WHITE, BLACK);
    LCD_drawString(36, 95, "RECONNECT...", YELLOW, BLACK);
}

//------------------------main function
int main()
{

    //left motor 
    DDRC |= (1 << PC2);
    PORTC &= ~ ( 1<< PC2);
    
    DDRC |= (1 << PC3);
    PORTC &= ~ ( 1<< PC3);
    
    DDRD |= (1 << PD5); //left motor pwn
    PORTD &= ~ ( 1<< PD5);
    
    //right motor
    DDRC |= (1 << PC1);
    PORTC &= ~( 1<< PC1);
    
    DDRD |= (1 << PD2);
    PORTD &= ~ ( 1<< PD2);
    
    DDRD |= (1 << PD3);
    PORTD &= ~ ( 1<< PD3); // right motor pwm
    

    DDRD |= (1 << PD4);
    PORTD |= ( 1<< PD4); //for STBY
    
    DDRD |= (1<< US_OUT_PIN);
    clear(PORTD, US_OUT_PIN);
    
 //   DDRB |= ( 1<< PB5);
 //   PORTB &= ~( 1<< PB5);
    
    
    DDRD &= ~(1<< US_IN_PIN);
    DDRC &= ~(1 << MICIN_PIN); // PC0 as ADC input
    
 //   float thermist = 0;
    int i;
    int USdis = 0;
    int USdistmp = 0;
    uint8_t amg_index = 0;
    volatile uint8_t micsend = 0;


    uart_init();
    i2c_init();
    US_init();
    timer1_init();
    timer0_init();
    timer2_init();
    lcd_init();
    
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
    
    Screen_Boot();
    delayms(1500);
    Screen_BootComplete();
    delayms(1500);
    
    Screen_Searching();
    
    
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
        if(USdis !=0)
        {
   //         printf("%dCM\n\r", USdis);
            USdistmp = USdis;
            sn_data.data = USdis;  
            sn_data.crc = CRC_cal(&sn_data, sizeof(sn_data));
            uart0_put_struct(&sn_data, sizeof(sn_data));
            USdis=0;   
        }
        
        if(USdistmp <= TooCloseDistance)
        {
            Screen_Obstacle();
            clearscr = 1;
        }
        
        if((clearscr == 1) && (USdistmp > TooCloseDistance))
        {
            clearscr =0;
            Screen_Searching();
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
        
    //    PORTB ^= ( 1<< PB5); 
        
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
        move_speed = abs(jackhead_y);
        turn_speed = abs(jackhead_x)/3;
        if(jackhead_y >= 0)
        {
            // forward
            if(jackhead_x == 0)  
            {
                //no turn
                PORTC |= (1<< PC2); //left motor
                PORTC &= ~(1<<PC3); //forward
            
                PORTC &= ~(1<< PC1);  //right motor
                PORTD |= (1<< PD2); //forward
                OCR0B = move_speed; //left motor
                OCR2B = move_speed; //right motor
            }
            else if (jackhead_x >0)
            {
              //turn right
                PORTC |= (1<< PC2); //left motor
                PORTC &= ~(1<<PC3); //forward
            
                PORTC &= ~ (1<< PC1);  //right motor
                PORTD |= (1<< PD2); //forward
                OCR0B = move_speed + turn_speed; //left motor
                OCR2B = move_speed - turn_speed; //right motor
                
            }
            else if (jackhead_x <0)
            {
              //turn left
                PORTC |= (1<< PC2); //left motor
                PORTC &= ~(1<<PC3); //forward
            
                PORTC &= ~ (1<< PC1);  //right motor
                PORTD |= (1<< PD2); //forward
                OCR0B = move_speed - turn_speed; //left motor
                OCR2B = move_speed + turn_speed; //right motor
            }
        }
        else
        {
            //backward
            if(jackhead_x == 0)
            {
                //no turn
                PORTC &= ~(1<< PC2); //left motor
                PORTC |= (1<<PC3);  
            
                PORTC |= (1<< PC1);  //right motor
                PORTD &= ~ (1<< PD2); 
                OCR0B = move_speed; //left motor
                OCR2B = move_speed; //right motor
            }
            else if (jackhead_x >0)
            {
              //turn right
                PORTC &= ~(1<< PC2); //left motor
                PORTC |= (1<<PC3);  
            
                PORTC |= (1<< PC1);  //right motor
                PORTD &= ~ (1<< PD2);  
                OCR0B = move_speed + turn_speed; //left motor
                OCR2B = move_speed - turn_speed; //right motor
                
            }
            else if (jackhead_x <0)
            {
              //turn left
                PORTC &= ~(1<< PC2); //left motor
                PORTC |= (1<<PC3); //forward
            
                PORTC |= (1<< PC1);  //right motor
                PORTD &= ~ (1<< PD2); //forward
                OCR0B = move_speed - turn_speed; //left motor
                OCR2B = move_speed + turn_speed; //right motor
                
            }

        }
        
   /*     
        LCD_setScreen(rgb565(0,128,0));
        delayms(1000);
        
        LCD_clear();
        delayms(1000);
        LCD_drawBlock(0,0,159,127,rgb565(255,255,255));
        delayms(1000);
   //     LCD_drawLine(10,10,30,30,rgb565(255,255,0));
        delayms(1000);
        LCD_drawLine(40,40,90,50,rgb565(255,255,0));
        delayms(1000);
        LCD_drawLine(40,40,50,90,rgb565(0,128,0));
        delayms(1000);
        LCD_drawChar(60,60,0x40,rgb565(255,255,0),rgb565(0,128,0));
        delayms(1000);
        LCD_drawCircle(100,100,10,rgb565(0,128,0));
        delayms(10000);
        LCD_cleanCircle(100,100,10,rgb565(255,255,255));
        delayms(10000);
        
     */   
        
        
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
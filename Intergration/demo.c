/*
 * Search-and-rescue rover hardware demonstration
 *
 * ============================ CONNECTION GUIDE ============================
 *
 * ATmega328PB pin   Connect to
 * ----------------  --------------------------------------------------------
 * PD0 / RXD0        USB serial bridge TX
 * PD1 / TXD0        USB serial bridge RX
 *
 * PC0 / ADC0        MAX4466 microphone OUT
 *
 * PC4 / SDA0        AMG8833 SDA (with pull-up to the sensor's logic voltage)
 * PC5 / SCL0        AMG8833 SCL (with pull-up to the sensor's logic voltage)
 *
 * PD6               HC-SR04/US-100 TRIG
 * PD7 / PCINT23     HC-SR04/US-100 ECHO
 *
 * PB0               ST7735 D/C
 * PB1               ST7735 RESET
 * PB2               ST7735 CS
 * PB3 / MOSI0       ST7735 MOSI
 * PB5 / SCK0        ST7735 SCK
 * Supply            ST7735 LITE/backlight (do NOT connect LITE to PD6)
 *
 * PD2               Left motor driver IN1
 * PD4               Left motor driver IN2
 * PD3 / OC2B        Left motor driver PWM
 * PC1               Right motor driver IN1
 * PC2               Right motor driver IN2
 * PD5 / OC0B        Right motor driver PWM
 * PC3               TB6612FNG STBY
 *
 * Required source files:
 *   ../Sprint 2/uart.c
 *   ../Sprint 2/I2C_lib/i2c.c
 *   ../Sprint 2/AMG8833/AMG8833.c
 *   ../Sprint 1/US_lib/US.c
 *   ../Sprint 1/MicLib/MIC.c
 *   ../Sprint 1/LCD_lib/Source Files/ST7735.c
 *   ../Sprint 1/LCD_lib/Source Files/LCD_GFX.c
 */

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/interrupt.h>
#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h>

#include "../Sprint 1/MicLib/MIC.h"
#include "../Sprint 1/US_lib/US.h"

/* US.h and ST7735.h both provide generic set/clear macros. */
#undef set
#undef clear

#include "../Sprint 1/LCD_lib/Header Files/LCD_GFX.h"
#include "../Sprint 1/LCD_lib/Header Files/ST7735.h"
#include "../Sprint 2/AMG8833/AMG8833.h"
#include "../Sprint 2/I2C_lib/i2c.h"
#include "../Sprint 2/uart.h"

#define UART_9600_UBRR 103U

#define LEFT_IN1 PD2
#define LEFT_IN2 PD4
#define LEFT_PWM PD3

#define RIGHT_IN1 PC1
#define RIGHT_IN2 PC2
#define RIGHT_PWM PD5

#define MOTOR_STBY      PC3
#define MOTOR_DEMO_DUTY 160U
#define MOTOR_STEP_MS   1500U

#define STAGE_PAUSE_MS    2500U
#define SENSOR_TIMEOUT_MS 1000U

static float thermal_pixels[64];

static void
uart_puts(const char *text) {
    while (*text != '\0') {
        UART_send((unsigned char) *text);
        text++;
    }
}

static void
uart_newline(void) {
    uart_puts("\r\n");
}

static void
uart_print_u32(uint32_t value) {
    char digits[10];
    uint8_t count = 0;

    if (value == 0) {
        UART_send('0');
        return;
    }

    while (value > 0 && count < sizeof(digits)) {
        digits[count++] = (char) ('0' + (value % 10U));
        value /= 10U;
    }

    while (count > 0) {
        UART_send((unsigned char) digits[--count]);
    }
}

static void
uart_print_i32(int32_t value) {
    if (value < 0) {
        UART_send('-');
        uart_print_u32((uint32_t) (-(value + 1)) + 1U);
    } else {
        uart_print_u32((uint32_t) value);
    }
}

static void
uart_print_fixed_2(float value) {
    int32_t scaled;
    uint32_t magnitude;
    uint32_t fractional;

    if (value < 0.0f) {
        scaled = (int32_t) (value * 100.0f - 0.5f);
    } else {
        scaled = (int32_t) (value * 100.0f + 0.5f);
    }

    if (scaled < 0) {
        UART_send('-');
        magnitude = (uint32_t) (-(scaled + 1)) + 1U;
    } else {
        magnitude = (uint32_t) scaled;
    }

    uart_print_u32(magnitude / 100U);
    UART_send('.');

    fractional = magnitude % 100U;
    UART_send((unsigned char) ('0' + fractional / 10U));
    UART_send((unsigned char) ('0' + fractional % 10U));
}

static void
format_u16(char *buffer, uint16_t value) {
    char reverse[5];
    uint8_t count = 0;
    uint8_t index = 0;

    if (value == 0) {
        buffer[index++] = '0';
    } else {
        while (value > 0 && count < sizeof(reverse)) {
            reverse[count++] = (char) ('0' + value % 10U);
            value /= 10U;
        }
        while (count > 0) {
            buffer[index++] = reverse[--count];
        }
    }
    buffer[index] = '\0';
}

static void
lcd_show_stage(const char *title, const char *detail) {
    LCD_setScreen(BLACK);
    LCD_drawBlock(0, 0, 159, 14, GREEN);
    LCD_drawString(4, 3, title, BLACK, GREEN);
    LCD_drawString(6, 35, detail, WHITE, BLACK);
}

static void
service_sensors(void) {
    US_process();
    MIC_process();
}

static void
demo_wait_ms(uint16_t duration_ms) {
    while (duration_ms > 0) {
        service_sensors();
        _delay_ms(1);
        duration_ms--;
    }
}

static void
print_connection_guide(void) {
    uart_puts("\r\n============================================================\r\n");
    uart_puts(" SEARCH-AND-RESCUE ROVER HARDWARE DEMO\r\n");
    uart_puts(" ATmega328PB at 16 MHz | UART0 9600 8N1\r\n");
    uart_puts("============================================================\r\n");
}

static void
motors_stop(void) {
    OCR2B = 0;
    OCR0B = 0;
}

static void
motors_set_direction(uint8_t left_forward, uint8_t right_forward) {
    if (left_forward) {
        PORTD |= (1 << LEFT_IN1);
        PORTD &= ~(1 << LEFT_IN2);
    } else {
        PORTD &= ~(1 << LEFT_IN1);
        PORTD |= (1 << LEFT_IN2);
    }

    if (right_forward) {
        PORTC |= (1 << RIGHT_IN1);
        PORTC &= ~(1 << RIGHT_IN2);
    } else {
        PORTC &= ~(1 << RIGHT_IN1);
        PORTC |= (1 << RIGHT_IN2);
    }
}

static void
motors_set_speed(uint8_t left_duty, uint8_t right_duty) {
    OCR2B = left_duty;
    OCR0B = right_duty;
}

static void
motors_init(void) {
    DDRD |= (1 << LEFT_IN1) | (1 << LEFT_IN2) | (1 << LEFT_PWM) | (1 << RIGHT_PWM);
    DDRC |= (1 << RIGHT_IN1) | (1 << RIGHT_IN2) | (1 << MOTOR_STBY);

    PORTC |= (1 << MOTOR_STBY);

    /*
     * Timer 2 channel B: left PWM on PD3, fast PWM, non-inverting, /64.
     * Timer 0 channel B: right PWM on PD5, fast PWM, non-inverting, /64.
     * Assigning TCCR0A here disables the LCD library's OC0A/PD6 backlight PWM.
     */
    TCCR2A = (1 << COM2B1) | (1 << WGM21) | (1 << WGM20);
    TCCR2B = (1 << CS22);

    TCCR0A = (1 << COM0B1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS01) | (1 << CS00);

    motors_set_direction(1, 1);
    motors_stop();
}

static void
run_motor_step(const char *terminal_message, const char *lcd_message, uint8_t left_forward, uint8_t right_forward, uint8_t left_duty, uint8_t right_duty) {
    uart_puts("About to move: ");
    uart_puts(terminal_message);
    uart_newline();
    lcd_show_stage("MOTOR TEST", lcd_message);

    motors_set_direction(left_forward, right_forward);
    motors_set_speed(left_duty, right_duty);
    demo_wait_ms(MOTOR_STEP_MS);
    motors_stop();

    uart_puts("Motors stopped.\r\n");
    demo_wait_ms(500);
}

static void
demo_motors(void) {
    uart_puts("\r\n[MOTORS] Beginning movement test. Keep the rover lifted or the path clear.\r\n");

    run_motor_step("forward", "FORWARD", 1, 1, MOTOR_DEMO_DUTY, MOTOR_DEMO_DUTY);
    run_motor_step("reverse", "REVERSE", 0, 0, MOTOR_DEMO_DUTY, MOTOR_DEMO_DUTY);
    run_motor_step("turn left", "TURN LEFT", 0, 1, MOTOR_DEMO_DUTY, MOTOR_DEMO_DUTY);
    run_motor_step("turn right", "TURN RIGHT", 1, 0, MOTOR_DEMO_DUTY, MOTOR_DEMO_DUTY);

    motors_stop();
    uart_puts("[MOTORS] Movement test complete.\r\n");
}

static void
demo_thermal(void) {
    AMG_Status status;
    float thermistor;
    float minimum;
    float maximum;
    float total = 0.0f;
    uint8_t row;
    uint8_t column;

    uart_puts("\r\n[THERMAL] About to read the AMG8833 thermistor and 8x8 array.\r\n");
    lcd_show_stage("THERMAL SENSOR", "READING 8x8 ARRAY");

    status = Get_AMG_Thermistor(&thermistor);
    if (status != AMG_OK) {
        uart_puts("[THERMAL] Thermistor read failed. Status=");
        uart_print_u32((uint32_t) status);
        uart_newline();
    } else {
        uart_puts("Thermistor: ");
        uart_print_fixed_2(thermistor);
        uart_puts(" C\r\n");
    }

    status = Get_AMG_Thermo_Array(thermal_pixels);
    if (status != AMG_OK) {
        uart_puts("[THERMAL] Array read failed. Status=");
        uart_print_u32((uint32_t) status);
        uart_newline();
        return;
    }

    minimum = thermal_pixels[0];
    maximum = thermal_pixels[0];
    for (uint8_t i = 0; i < 64; i++) {
        if (thermal_pixels[i] < minimum) {
            minimum = thermal_pixels[i];
        }
        if (thermal_pixels[i] > maximum) {
            maximum = thermal_pixels[i];
        }
        total += thermal_pixels[i];
    }

    uart_puts("Array minimum: ");
    uart_print_fixed_2(minimum);
    uart_puts(" C | maximum: ");
    uart_print_fixed_2(maximum);
    uart_puts(" C | average: ");
    uart_print_fixed_2(total / 64.0f);
    uart_puts(" C\r\n");
    uart_puts("8x8 thermal array (C):\r\n");

    for (row = 0; row < 8; row++) {
        for (column = 0; column < 8; column++) {
            uart_print_fixed_2(thermal_pixels[row * 8U + column]);
            if (column != 7) {
                UART_send('\t');
            }
        }
        uart_newline();
    }
}

static uint8_t
read_ultrasonic(int *distance_cm) {
    uint16_t elapsed = 0;

    while (elapsed < SENSOR_TIMEOUT_MS) {
        service_sensors();
        US_getdistance(distance_cm);
        if (*distance_cm != 0) {
            return 1;
        }
        _delay_ms(1);
        elapsed++;
    }
    return 0;
}

static void
demo_ultrasonic(void) {
    int distance_cm = 0;
    char distance_text[6];

    uart_puts("\r\n[ULTRASONIC] About to trigger the ultrasonic sensor.\r\n");
    lcd_show_stage("ULTRASONIC", "MEASURING DISTANCE");

    if (!read_ultrasonic(&distance_cm)) {
        uart_puts("[ULTRASONIC] No completed measurement before timeout.\r\n");
        lcd_show_stage("ULTRASONIC", "READ TIMEOUT");
        return;
    }

    if (distance_cm == 9999) {
        uart_puts("[ULTRASONIC] Echo timeout; no obstacle was measured.\r\n");
        lcd_show_stage("ULTRASONIC", "NO ECHO");
        return;
    }

    uart_puts("Distance: ");
    uart_print_i32(distance_cm);
    uart_puts(" cm\r\n");

    format_u16(distance_text, (uint16_t) distance_cm);
    lcd_show_stage("ULTRASONIC", "DISTANCE (CM):");
    LCD_drawString(6, 53, distance_text, YELLOW, BLACK);
}

static uint8_t
read_microphone(int *amplitude) {
    uint16_t elapsed = 0;

    while (elapsed < SENSOR_TIMEOUT_MS) {
        service_sensors();
        if (MIC_getamplitude(amplitude)) {
            return 1;
        }
        _delay_ms(1);
        elapsed++;
    }
    return 0;
}

static void
demo_microphone(void) {
    int amplitude = 0;
    char amplitude_text[6];

    uart_puts("\r\n[MICROPHONE] About to measure 256 ADC samples.\r\n");
    lcd_show_stage("MICROPHONE", "LISTENING...");

    if (!read_microphone(&amplitude)) {
        uart_puts("[MICROPHONE] No completed ADC window before timeout.\r\n");
        lcd_show_stage("MICROPHONE", "READ TIMEOUT");
        return;
    }

    uart_puts("Peak-to-peak amplitude: ");
    uart_print_i32(amplitude);
    uart_puts(" ADC counts (0-1023 scale)\r\n");

    format_u16(amplitude_text, (uint16_t) amplitude);
    lcd_show_stage("MICROPHONE", "P-P ADC COUNTS:");
    LCD_drawString(6, 53, amplitude_text, YELLOW, BLACK);
}

static void
demo_lcd(void) {
    uart_puts("\r\n[LCD] About to show the LCD color and text test.\r\n");

    LCD_setScreen(RED);
    demo_wait_ms(350);
    LCD_setScreen(GREEN);
    demo_wait_ms(350);
    LCD_setScreen(BLUE);
    demo_wait_ms(350);

    lcd_show_stage("LCD TEST", "RED GREEN BLUE: OK");
    LCD_drawString(6, 55, "TEXT: OK", YELLOW, BLACK);
    uart_puts("[LCD] Color and text test complete.\r\n");
}

int
main(void) {
    AMG_Status thermal_init_status;

    UART_init(UART_9600_UBRR);
    print_connection_guide();

    uart_puts("[INIT] About to initialize the LCD.\r\n");
    lcd_init();
    lcd_show_stage("ROVER DEMO", "INITIALIZING...");

    uart_puts("[INIT] About to initialize motor PWM. Motors remain stopped.\r\n");
    motors_init();

    uart_puts("[INIT] About to initialize the ultrasonic sensor.\r\n");
    DDRD |= (1 << US_OUT_PIN);
    PORTD &= ~(1 << US_OUT_PIN);
    DDRD &= ~(1 << US_IN_PIN);
    US_init();

    uart_puts("[INIT] About to initialize the microphone ADC.\r\n");
    MIC_init();

    uart_puts("[INIT] About to initialize I2C and the AMG8833.\r\n");
    i2c_init();
    thermal_init_status = AMG_init();
    if (thermal_init_status == AMG_OK) {
        uart_puts("[INIT] AMG8833 initialized successfully.\r\n");
    } else {
        uart_puts("[INIT] AMG8833 initialization failed. Status=");
        uart_print_u32((uint32_t) thermal_init_status);
        uart_newline();
    }

    sei();
    uart_puts("[INIT] Initialization complete. Starting repeating demo loop.\r\n");

    while (1) {
        uart_puts("\r\n==================== NEW DEMO LOOP ====================\r\n");

        demo_thermal();
        demo_wait_ms(STAGE_PAUSE_MS);

        demo_ultrasonic();
        demo_wait_ms(STAGE_PAUSE_MS);

        demo_microphone();
        demo_wait_ms(STAGE_PAUSE_MS);

        demo_motors();
        demo_wait_ms(STAGE_PAUSE_MS);

        demo_lcd();
        demo_wait_ms(STAGE_PAUSE_MS);

        uart_puts("==================== LOOP COMPLETE ====================\r\n");
    }

    return 0;
}

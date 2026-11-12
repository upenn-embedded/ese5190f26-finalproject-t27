#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>

#include "ST7735.h"
#include "LCD_GFX.h"

#define SCREEN_W 160
#define SCREEN_H 128

#define LCD_LITE PD6

#define DETECT_HEAT  1
#define DETECT_SOUND 2
#define DETECT_BOTH  3

// Draw a simple rover using blocks and wheels.
// No bitmap is needed, which saves memory.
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

// Initialize LCD and backlight.
void Initialize(void)
{
    // lcd_init() initializes the ST7735 display and SPI.
    lcd_init();

    // PD6 controls the LCD backlight.
    DDRD |= (1 << DDD6);
    PORTD |= (1 << LCD_LITE);

    LCD_setScreen(BLACK);
}

// For now, cycle through every LCD screen.
// The other parts aren't done yet.
int main(void)
{
    Initialize();

    while (1)
    {
        Screen_Boot();
        _delay_ms(1500);

        Screen_BootComplete();
        _delay_ms(1500);

        Screen_Searching();
        _delay_ms(3000);

        Screen_Obstacle();
        _delay_ms(2500);

        FlashPersonFound(DETECT_BOTH);
        _delay_ms(2000);

        Screen_HelpComing();
        _delay_ms(3000);

        Screen_WifiLost();
        _delay_ms(3000);
    }

    return 0;
}

/*
 * LCD_GFX.c
 *
 * Created: 9/20/2021 6:54:25 PM
 *  Author: You
 */ 

#include "LCD_GFX.h"
#include "ST7735.h"

/******************************************************************************
* Local Functions
******************************************************************************/



/******************************************************************************
* Global Functions
******************************************************************************/

/**************************************************************************//**
* @fn			uint16_t rgb565(uint8_t red, uint8_t green, uint8_t blue)
* @brief		Convert RGB888 value to RGB565 16-bit color data
* @note
*****************************************************************************/
uint16_t rgb565(uint8_t red, uint8_t green, uint8_t blue)
{
	return ((((31*(red+4))/255)<<11) | (((63*(green+2))/255)<<5) | ((31*(blue+4))/255));
}

/**************************************************************************//**
* @fn			void LCD_drawPixel(uint8_t x, uint8_t y, uint16_t color)
* @brief		Draw a single pixel of 16-bit rgb565 color to the x & y coordinate
* @note
*****************************************************************************/
void LCD_drawPixel(uint8_t x, uint8_t y, uint16_t color) {
	LCD_setAddr(x,y,x,y);
	SPI_ControllerTx_16bit(color);
}

/**************************************************************************//**
* @fn			void LCD_drawChar(uint8_t x, uint8_t y, uint16_t character, uint16_t fColor, uint16_t bColor)
* @brief		Draw a character starting at the point with foreground and background colors
* @note         size of char: 5x8
*****************************************************************************/
void LCD_drawChar(uint8_t x, uint8_t y, uint16_t character, uint16_t fColor, uint16_t bColor){
	uint16_t row = character - 0x20;		//Determine row of ASCII table starting at space
	int i, j;
	if ((LCD_WIDTH-x>7)&&(LCD_HEIGHT-y>7)){
		for(i=0;i<5;i++){
			uint8_t pixels = ASCII[row][i]; //Go through the list of pixels
			for(j=0;j<8;j++){
				if ((pixels>>j)&1==1){
					LCD_drawPixel(x+i,y+j,fColor);
				}
				else {
					LCD_drawPixel(x+i,y+j,bColor);
				}
			}
		}
	}
}


/******************************************************************************
* LAB 4 TO DO. COMPLETE THE FUNCTIONS BELOW.
* You are free to create and add any additional files, libraries, and/or
*  helper function. All code must be authentically yours.
******************************************************************************/

/**************************************************************************//**
* @fn			void LCD_drawCircle(uint8_t x0, uint8_t y0, uint8_t radius,uint16_t color)
* @brief		Draw a colored circle of set radius at coordinates
* @note
*****************************************************************************/
void LCD_drawCircle(uint8_t x0, uint8_t y0, uint8_t radius,uint16_t color)
{
	int dis,sqradius,iradius;
	int i,j;
//	LCD_drawPixel(x0 , y0 , rgb565(255,0,0));
//	LCD_drawPixel(x0+radius , y0 , rgb565(255,0,0)); 
//	LCD_drawPixel(x0-radius , y0 , rgb565(255,0,0));
	sqradius=radius*radius;
	for(i=0;i<=radius*2;i++)
	{
		iradius=(radius-i)*(radius-i);
		for(j=0;j<=radius*2;j++)
		{
			dis=iradius+(radius-j)*(radius-j);
			if(dis <= sqradius)
			{
				LCD_drawPixel(x0-radius+i, y0-radius+j , color);	
			}
		}
	}
}

/**************************************************************************//**
* @fn			void LCD_cleanCircle(uint8_t x0, uint8_t y0, uint8_t radius,uint16_t color)
* @brief		Draw a colored circle of set radius at coordinates
* @note
*****************************************************************************/
void LCD_cleanCircle(uint8_t x0, uint8_t y0, uint8_t radius,uint16_t color)
{

	int i,j;


	LCD_setAddr(x0-radius,y0-radius,x0+radius,y0+radius);
	j=(2*radius+1)*(2*radius+1);
	for(i=0;i<=j;i++)
	{
		SPI_ControllerTx_16bit(color);
	}
}


/**************************************************************************//**
* @fn			void LCD_drawLine(short x0,short y0,short x1,short y1,uint16_t c)
* @brief		Draw a line from and to a point with a color
* @note
*****************************************************************************/
void LCD_drawLine(short x0,short y0,short x1,short y1,uint16_t c)
{
	int i;
	int add;
	
	//	LCD_setAddr(x0,y0,x1,y1);
	if ((x1-x0) > (y1-y0))
	{
		for(i=0;i<=(x1-x0);i++)
		{
			add=(i*(y1-y0)+(x1-x0)/2)/(x1-x0); // round off
			LCD_drawPixel(x0 + i, y0 + add , c);
		}
	}
	else if ((x1 - x0) < (y1 - y0))
	{
		for(i=0;i<=(y1-y0);i++)
		{
			add = ((i*(x1-x0)+(y1-y0)/2)/(y1-y0)); //round off
			LCD_drawPixel(x0 + add, y0 + i , c);
		}
	}
	else if ((x1 - x0) == (y1 - y0))
	{
		for (i = 0; i <= (x1 - x0); i++)
		{
			LCD_drawPixel(x0 + i, y0 + i, c);
		}
	}
}



/**************************************************************************//**
* @fn			void LCD_drawBlock(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1,uint16_t color)
* @brief		Draw a colored block at coordinates
* @note
*****************************************************************************/
void LCD_drawBlock(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1, uint16_t color)
{
	int i, j;
	LCD_setAddr(x0,y0,x1,y1);
	for (i = x0; i <= x1; i++)
	{
		for (j = y0; j <= y1; j++)
		{
			SPI_ControllerTx_16bit(color);
		}
	}
}

/**************************************************************************//**
* @fn			void LCD_drawRectangle(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1,uint16_t color)
* @brief		Draw a colored frame at coordinates
* @note
*****************************************************************************/
void LCD_drawRectangle(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1,uint16_t color)
{
    int i,j;
	for (i = x0; i <= x1; i++)
	{
		LCD_drawPixel(i, y0, color);
		LCD_drawPixel(i, y1, color);
	}
	for (j = y0; j <= y1; j++)
	{
		LCD_drawPixel(x0, j, color);
		LCD_drawPixel(x1, j, color);
	}
	
}

/**************************************************************************//**
* @fn			void LCD_setScreen(uint16_t color)
* @brief		Draw the entire screen to a color
* @note
*****************************************************************************/
void LCD_setScreen(uint16_t color) 
{
    int i,j=0;
        
	LCD_setAddr(0,0,159,127);
    for(i=0;i<160;i++)
    {
        for(j=0;j<128;j++)
        {
            SPI_ControllerTx_16bit(color);
        }
    }
}

/**************************************************************************//**
* @fn			void LCD_drawString(uint8_t x, uint8_t y, char* str, uint16_t fg, uint16_t bg)
* @brief		Draw a string starting at the point with foreground and background colors
* @note
*****************************************************************************/
void LCD_drawString(uint8_t x, uint8_t y, char* str, uint16_t fg, uint16_t bg)
{
	int i=0;
	while(*(str+i*sizeof(char)) != '\0')
	{
		LCD_drawChar(x+i*5, y, *(str+i*sizeof(char)), fg, bg);
		i++;
	}
	
}

/**************************************************************************//**
* @fn			void LCD_clear()
* @brief		Clear the screen
* @note
*****************************************************************************/
void LCD_clear()
{
    int i,j=0;
        
	LCD_setAddr(0,0,159,127);
    for(i=0;i<160;i++)
    {
        for(j=0;j<128;j++)
        {
            SPI_ControllerTx_16bit(0);
        }
    }

}
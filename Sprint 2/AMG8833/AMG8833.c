//
//  Function: AMG8833 driver
//  Author: Mark Lee
//  Created: 11/19/2026
//

#include <stdint.h>
#include <util/delay.h>
#include "AMG8833.h"
#include "i2c.h"

uint8_t AMGData[128];
uint8_t AMGThermistor[2];


/*
typedef enum AMG_Status{
    AMG_WAIT = 0,
    AMG_OK,
    AMG_ERROR_INIT,
    AMG_ERROR_THERMIST,
    AMG_ERROR_THERMO_ARRAY
};
 * */
   
// AMG_Status amg_stat = AMG_WAIT;

static inline int CheckThermo(uint8_t *data)
{
    if((*data & 0x08) >> 3)
        return -1;
    return 1;
}

AMG_Status AMG_init()
{
    i2c_status_t stat;
    uint8_t AMGByte;

    stat = i2c_write_register(AMGADD, 0x00, 0x00); //set normal mode operation
    if(stat != I2C_OK)
    {
        return AMG_ERROR_INIT;
    }
    delayms(50);
    
    stat = i2c_write_register(AMGADD, 0x01, 0x3F); // Initial reset
    if(stat != I2C_OK)
    {
        return AMG_ERROR_INIT;
    }
    delayms(2);
    
    stat = i2c_write_register(AMGADD, 0x01, 0x30); // Flag reset
    if(stat != I2C_OK)
    {
        return AMG_ERROR_INIT;
    }
    delayms(2);
    
    stat = i2c_write_register(AMGADD, 0x02, 0x00); // Frame Rate setting: 10 FPS
    if(stat != I2C_OK)
    {
        return AMG_ERROR_INIT;
    }
    delayms(250); // delay 2 frame 
    
    stat = i2c_read_register(AMGADD, 0x04, &AMGByte); // Read status register
    if(stat != I2C_OK)
    {
        return AMG_ERROR_INIT;
    }
    else if (AMGByte == 0x00)
    {
        delayms(250); // delay 2 frame
        return AMG_OK;
    }

    return AMG_ERROR_INIT;
}

AMG_Status Get_AMG_Thermistor(float *data)
{
    i2c_status_t stat;
    int8_t thermis_complement = 1;

    stat = i2c_read_burst(AMGADD, 0x0E, AMGThermistor, 2); // Read thermistor register
        if(stat == I2C_OK)
        {
            if((thermis_complement=CheckThermo(AMGThermistor+1)) == -1)
            {
                AMGThermistor[1] &= 0x07;
            }
            
            *data = (AMGThermistor[0] + AMGThermistor[1]*256)*AMGThermistFactor*thermis_complement;

            return AMG_OK;
        }
        else
        {
            return AMG_ERROR_THERMIST;
        }
}

AMG_Status Get_AMG_Thermo_Array(float *data)
{
    i2c_status_t stat;
    int i;
    int therm, therm_h, therm_l;

    stat = i2c_read_burst(AMGADD, 0x80, AMGData, 128); // Read thermistor register
    if (stat == I2C_OK)
    {

        //   printf("AMG Array Data Get\n\r");
        for (i = 0; i < 64; i++)
        {
            therm_h = AMGData[2 * i + 1];
            therm_l = AMGData[2 * i];
            therm = ((therm_h << 12) + (therm_l << 4)) >> 4;
            data[i] = therm * AMGThermoFactor;
        }
        return AMG_OK;
    }
    else
    {
        return AMG_ERROR_THERMO_ARRAY;
    }
}

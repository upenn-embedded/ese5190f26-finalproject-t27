//
//  Function: I2C driver
//  Author: Mark Lee
//  Created: 11/18/2026
//

#include <stdint.h>
#include "i2c.h"

/*
typedef enum i2c_status_t {
    I2C_OK = 0,
    I2C_ERROR_START,
    I2C_ERROR_ADDR_NACK,
    I2C_ERROR_DATA_NACK,
    I2C_ERROR_ARBITRATION
};

typedef enum i2c_bus_status
{
    BUS_IDLE = 0,
    BUS_START,
    BUS_SLA,
    BUS_DATA,
    BUS_STOP
};
*/


void i2c_init()
{
    TWBR0 = 18; 
    TWSR0 = (1 << TWPS0); // set prescaler = 4 
    TWCR0 = (1 << TWEN);
}


i2c_status_t i2c_start()
{
    uint16_t timeout = I2C_TIMEOUT;

    TWCR0 = (1 << TWINT) | (1 << TWSTA) | (1<< TWEN);
    //bus_stat = BUS_START;
    while (!(TWCR0 & (1<<TWINT)))
    {
        timeout--;
        if (timeout == 0)
        {
            return I2C_ERROR_TIMEOUT;
        }
    }
    //TWCR0 = (1 << TWINT);
    if (((TWSR0 & 0xF8) != 0x08) && ((TWSR0 & 0xF8) != 0x10))
        return I2C_ERROR_START;
 //   TWCR0 &= ~(1 << TWSTA);

    return I2C_OK;
}

void i2c_stop(void)
{
    TWCR0 = (1<<TWINT) | (1<<TWEN) | (1<<TWSTO);
    while ((TWCR0 & (1<<TWSTO)));
}

i2c_status_t i2c_write(uint8_t data)
{
    uint16_t timeout = I2C_TIMEOUT;

    TWDR0 = data;
    TWCR0 = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR0 & (1<<TWINT)))
    {
        timeout--;
        if (timeout == 0)
        {
            return I2C_ERROR_TIMEOUT;
        }
    }
    //TWCR0 = (1 << TWINT);
    if (((TWSR0 & 0xF8) != 0x18) && ((TWSR0 & 0xF8) != 0x28) && ((TWSR0 & 0xF8) != 0x40))
        return I2C_ERROR_ADDR_NACK; // temporary~~~

    return I2C_OK;
}

i2c_status_t i2c_read_ack(uint8_t *data)
{
    uint16_t timeout = I2C_TIMEOUT;

    TWCR0 = (1 << TWINT )| (1 << TWEN) | (1 << TWEA);
    while (!(TWCR0 & (1<<TWINT)))
    {
        timeout--;
        if (timeout == 0)
        {
            return I2C_ERROR_TIMEOUT;
        }
    }
    if((TWSR0 & 0xF8) == 0x50)
    {
        *data = TWDR0;
    }
    else
    {
        return I2C_ERROR_DATA_NACK;
    }
    
    return I2C_OK;
}

i2c_status_t i2c_read_nack(uint8_t *data)
{
    uint16_t timeout = I2C_TIMEOUT;

    TWCR0 = (1 << TWINT )| (1 << TWEN);
    while (!(TWCR0 & (1<<TWINT)))
    {
        timeout--;
        if (timeout == 0)
        {
            return I2C_ERROR_TIMEOUT;
        }
    }
    if((TWSR0 & 0xF8) == 0x58)
    {
        *data = TWDR0;
    }
    else
    {
        return I2C_ERROR_DATA_NACK;
    }
    
    return I2C_OK;
}


i2c_status_t i2c_write_register(uint8_t address, uint8_t reg, uint8_t data)
{
    i2c_status_t stat;
    
    if(stat=i2c_start())
    {   
        i2c_stop();
        return stat;
    }
    if(stat=i2c_write((address << 1 | I2C_WRITE)))
    {   
        i2c_stop();
        return stat;
    }
    if(stat=i2c_write((reg)))
    {   
        i2c_stop();
        return stat;
    }
    if(stat=i2c_write((data)))
    {   
        i2c_stop();
        return stat;
    }
    i2c_stop();

    return I2C_OK;
}

i2c_status_t i2c_read_register(uint8_t address, uint8_t reg, uint8_t *data)
{
    i2c_status_t stat;
    if(stat=i2c_start())
    {   
        i2c_stop();
        return stat;
    }
    if(stat=i2c_write((address << 1 | I2C_WRITE)))
    {   
        i2c_stop();
        return stat;
    }
    if(stat=i2c_write((reg)))
    {   
        i2c_stop();
        return stat;
    }
    if(stat=i2c_start())
    {   
        i2c_stop();
        return stat;
    }
    if(stat=i2c_write((address << 1 | I2C_READ)))
    {   
        i2c_stop();
        return stat;
    }
    if(stat=i2c_read_nack(data))
    {   
        i2c_stop();
        return stat;
    }
    i2c_stop();

    return I2C_OK;

}

i2c_status_t i2c_write_burst(uint8_t address, uint8_t reg, uint8_t *data, uint8_t length)
{
  // I don't need this now
}

i2c_status_t i2c_read_burst(uint8_t address, uint8_t reg, uint8_t *data, uint8_t length)
{

    i2c_status_t stat;
    uint8_t i;

    if(stat=i2c_start())
    {   
        i2c_stop();
        return stat;
    }
    if(stat=i2c_write((address << 1 | I2C_WRITE)))
    {   
        i2c_stop();
        return stat;
    }
    if(stat=i2c_write((reg)))
    {   
        i2c_stop();
        return stat;
    }
    if(stat=i2c_start())
    {   
        i2c_stop();
        return stat;
    }
    if(stat=i2c_write((address << 1 | I2C_READ)))
    {   
        i2c_stop();
        return stat;
    }
    for(i=0;i<length-1;i++)
    {
        if(stat=i2c_read_ack(data+i))
        {
            i2c_stop();
            return stat;
        }
    }
    if(stat=i2c_read_nack(data+i))
    {
        i2c_stop();
        return stat;
    }

    i2c_stop();

    return I2C_OK;

}

/*
ISR(TWI_vect)
{
    switch(bus_stat)
    {
        case BUS_START:
            break;
        case BUS_SLA:
            break;
        case BUS_DATA:
            break;
        case BUS_STOP:
            break;
    }

    TWCR0 = (1 << TWINT);


}
*/
#ifndef AMG8833
#define AMG8833

#define delayms _delay_ms
#define AMGADD 0x69
#define AMGThermistFactor 0.0625
#define AMGThermoFactor 0.25

typedef enum 
{
    AMG_WAIT = 0,
    AMG_OK,
    AMG_ERROR_INIT,
    AMG_ERROR_THERMIST,
    AMG_ERROR_THERMO_ARRAY
}AMG_Status;

AMG_Status AMG_init();
AMG_Status Get_AMG_Thermistor(float *data);
AMG_Status Get_AMG_Thermo_Array(float *data);

#endif
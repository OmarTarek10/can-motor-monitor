#include "temp_sensor.h"


void TEMP_SENSOR_init(void)
{
  ADC_Config cfg = {
    TEMP_SENSOR_MODULE_NUM,
    TEMP_SENSOR_CHANNEL_NUM,
    TEMP_SENSOR_SAMPLES_SEQUENCER_TYPE
  };
  ADC_init(&cfg);
}


float32 TEMP_SENSOR_readTemp(void)
{
  uint16 adcReading;
  float32 temperature;
  adcReading = ADC_readChannel(TEMP_SENSOR_MODULE_NUM, TEMP_SENSOR_CHANNEL_NUM, TEMP_SENSOR_SAMPLES_SEQUENCER_TYPE);
  
  temperature = adcReading / TEMP_DIVISION_FACTOR;      /* 1.5 volts for 150 C.. 250 mV for 25 C */
  
  return temperature;
}

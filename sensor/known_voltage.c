#include "known_voltage.h"

void KNOWN_VOLTAGE_init(void)
{
  ADC_Config cfg = {
    KNOWN_VOLTAGE_MODULE_NUM,
    KNOWN_VOLTAGE_CHANNEL_NUM,
    KNOWN_VOLTAGE_SAMPLES_SEQUENCER_TYPE
  };
  ADC_init(&cfg);
}


float32 KNOWN_VOLTAGE_read(void)
{
  uint16 adcReading;
  float32 temperature;
  adcReading = ADC_readChannel(KNOWN_VOLTAGE_MODULE_NUM, KNOWN_VOLTAGE_CHANNEL_NUM, KNOWN_VOLTAGE_SAMPLES_SEQUENCER_TYPE);
  
  temperature = adcReading / KNOWN_VOLTAGE_DIVISION_FACTOR;      /* 1.5 volts for 150 C.. 250 mV for 25 C */
  
  return temperature;
}

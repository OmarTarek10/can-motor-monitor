#ifndef TEMP_SENSOR_H_
#define TEMP_SENSOR_H_

#include "Std_Types.h"
#include "adc.h"

#define TEMP_SENSOR_MODULE_NUM                  ADC0
#define TEMP_SENSOR_CHANNEL_NUM                 CHANNEL_0
#define TEMP_SENSOR_SAMPLES_SEQUENCER_TYPE      SS3

// #define TEMP_DIVISION_FACTOR                    12.412
#define TEMP_DIVISION_FACTOR                    81.92

void TEMP_SENSOR_init(void);
float32 TEMP_SENSOR_readTemp(void);

#endif
#ifndef KNOWN_VOLTAGE_H_
#define KNOWN_VOLTAGE_H_

#include "Std_Types.h"
#include "adc.h"

#define KNOWN_VOLTAGE_MODULE_NUM                        ADC1
#define KNOWN_VOLTAGE_CHANNEL_NUM                       CHANNEL_1
#define KNOWN_VOLTAGE_SAMPLES_SEQUENCER_TYPE            SS3

// #define KNOWN_VOLTAGE_DIVISION_FACTOR                12.412
#define KNOWN_VOLTAGE_DIVISION_FACTOR                   81.92

void KNOWN_VOLTAGE_init(void);
float32 KNOWN_VOLTAGE_read(void);

#endif
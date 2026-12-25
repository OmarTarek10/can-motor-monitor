#ifndef PC_H_
#define PC_H_

#include "Std_Types.h"

void PC_init(void);
void PC_sendString(const char* string);
uint8 PC_recByte(void);

#endif
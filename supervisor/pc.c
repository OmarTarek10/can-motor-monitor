#include "pc.h"
#include "uart.h"

void PC_init(void)
{
  UART_init(uartConfigs);
}

void PC_sendString(const char* string)
{
  uint8 curLen = 0;
  while(string[curLen] != '\0')
  {
    curLen++;
  }
  
  UART_sendBytes(uartConfigs, UART_USB_INDEX, (uint8*)string, curLen);
}


uint8 PC_recByte(void)
{
  return UART_recByte(uartConfigs, UART_USB_INDEX);
}

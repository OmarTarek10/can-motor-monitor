#include "uart_cfg.h"
#include "uart.h"

UART_ConfigType uartConfigs[UART_CONF_NUM] = 
{
  {
    .UART_channelNum=UART0_ID, 
    .UART_baudRate=9600, 
    .parity=UART_NO_PARITY, 
    .stopBits=UART_ONE_STOP, 
    .wordLen=UART_8_BIT_WLEN
  }
};

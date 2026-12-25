#include "uart.h"
#include "tivac_regs.h"
#include "common_macros.h"
#include <math.h>

#define FIRST_TWO_PINS  0x03
#define PORTA_ID        0
#define PORTB_ID        1
#define PORTC_ID        2
#define PORTD_ID        3
#define PORTE_ID        4
#define PORTF_ID        5

#define NUM_OF_PORTS    6

const static UART_RxTxPortPin rxTxPortPin[UART_NUM_OF_CHANNELS] = {
  {PORTA_ID, FIRST_TWO_PINS},
  {PORTB_ID, FIRST_TWO_PINS},
  {PORTD_ID, (FIRST_TWO_PINS << 6)},
  {PORTC_ID, (FIRST_TWO_PINS << 6)},
  {PORTC_ID, (FIRST_TWO_PINS << 4)},
  {PORTE_ID, (FIRST_TWO_PINS << 4)},
  {PORTD_ID, (FIRST_TWO_PINS << 4)},
  {PORTE_ID, FIRST_TWO_PINS},
};

const static UART_InitRegs initRegs[UART_NUM_OF_CHANNELS] = {
  {&UART0_CTL_R, &UART0_IBRD_R, &UART0_FBRD_R, &UART0_LCRH_R}, 
  {&UART1_CTL_R, &UART1_IBRD_R, &UART1_FBRD_R, &UART1_LCRH_R}, 
  {&UART2_CTL_R, &UART2_IBRD_R, &UART2_FBRD_R, &UART2_LCRH_R}, 
  {&UART3_CTL_R, &UART3_IBRD_R, &UART3_FBRD_R, &UART3_LCRH_R}, 
  {&UART4_CTL_R, &UART4_IBRD_R, &UART4_FBRD_R, &UART4_LCRH_R}, 
  {&UART5_CTL_R, &UART5_IBRD_R, &UART5_FBRD_R, &UART5_LCRH_R},
  {&UART6_CTL_R, &UART6_IBRD_R, &UART6_FBRD_R, &UART6_LCRH_R},
  {&UART7_CTL_R, &UART7_IBRD_R, &UART7_FBRD_R, &UART7_LCRH_R}
};

const static UART_SendRecRegs sendRecRegs[UART_NUM_OF_CHANNELS] = {
  {&UART0_FR_R, &UART0_DR_R},
  {&UART1_FR_R, &UART1_DR_R},
  {&UART2_FR_R, &UART2_DR_R},
  {&UART3_FR_R, &UART3_DR_R},
  {&UART4_FR_R, &UART4_DR_R},
  {&UART5_FR_R, &UART5_DR_R},
  {&UART6_FR_R, &UART6_DR_R},
  {&UART7_FR_R, &UART7_DR_R},
};

const static UART_AlternateInitRegs alternateInitRegs[NUM_OF_PORTS] = {
  {&GPIO_PORTA_AFSEL_R, &GPIO_PORTA_PCTL_R, &GPIO_PORTA_AMSEL_R, &GPIO_PORTA_DEN_R}, 
  {&GPIO_PORTB_AFSEL_R, &GPIO_PORTB_PCTL_R, &GPIO_PORTB_AMSEL_R, &GPIO_PORTB_DEN_R}, 
  {&GPIO_PORTC_AFSEL_R, &GPIO_PORTC_PCTL_R, &GPIO_PORTC_AMSEL_R, &GPIO_PORTC_DEN_R}, 
  {&GPIO_PORTD_AFSEL_R, &GPIO_PORTD_PCTL_R, &GPIO_PORTD_AMSEL_R, &GPIO_PORTD_DEN_R}, 
  {&GPIO_PORTE_AFSEL_R, &GPIO_PORTE_PCTL_R, &GPIO_PORTE_AMSEL_R, &GPIO_PORTE_DEN_R}, 
  {&GPIO_PORTF_AFSEL_R, &GPIO_PORTF_PCTL_R, &GPIO_PORTF_AMSEL_R, &GPIO_PORTF_DEN_R},
};


static void UART_alternateInit(uint8 GPIO_port, uint8 GPIO_pin)
{
  uint32 largeGpioPin = 0;
  uint8 GPIO_pinCopy = GPIO_pin;
  
  if(NUM_OF_PORTS <= GPIO_port)
  {
    return;
  }

  SET_BIT(SYSCTL_RCGCGPIO_R, GPIO_port);
  while(GET_BIT(SYSCTL_PRGPIO_R, GPIO_port) == 0);
  
  for(uint8 bitNum = 0; bitNum < 8; bitNum++)
  {
    largeGpioPin |= (((GPIO_pinCopy & 0x01) * 0x0F) << 28);
    GPIO_pinCopy = GPIO_pinCopy >> 1;
    if(bitNum >= 7)
    {
        
    }
    else
    {
      largeGpioPin = largeGpioPin >> 4;
    }
  }
  *(alternateInitRegs[GPIO_port].altFunReg) |= GPIO_pin;
  *(alternateInitRegs[GPIO_port].portCtrlReg) &= ~largeGpioPin;
  *(alternateInitRegs[GPIO_port].portCtrlReg) |= ((largeGpioPin / 0x0F) * 0x01);
  *(alternateInitRegs[GPIO_port].analogModeReg) &= ~GPIO_pin;
  *(alternateInitRegs[GPIO_port].digitalEnableReg) |= GPIO_pin;
}

void UART_init(UART_ConfigType* uartConfigs)
{
  uint8 curUartIdx;
  for(curUartIdx = 0; curUartIdx < UART_CONF_NUM; curUartIdx++)
  {
    uint8 gpioPort = rxTxPortPin[uartConfigs[curUartIdx].UART_channelNum].txRxPort;
    uint8 gpioPin = rxTxPortPin[uartConfigs[curUartIdx].UART_channelNum].txRxPin;
    float64 baudRateVal;
    uint32 iBaudRateVal;
    uint8 fBaudRateVal;
    uint32 lcrhVal;
    
    if(UART_NUM_OF_CHANNELS <= uartConfigs[curUartIdx].UART_channelNum)
    {
      return;
    }
    
    SET_BIT(SYSCTL_RCGCUART_R, uartConfigs[curUartIdx].UART_channelNum);
    UART_alternateInit(gpioPort, gpioPin);
    
    *(initRegs[uartConfigs[curUartIdx].UART_channelNum].cntrlReg) = 0x00;
    
    baudRateVal = CPU_FREQ / (16.0 * uartConfigs[curUartIdx].UART_baudRate);
    iBaudRateVal = (uint32)(baudRateVal);
    fBaudRateVal = (uint8)round(((baudRateVal - iBaudRateVal) * 64));
    
    *(initRegs[uartConfigs[curUartIdx].UART_channelNum].iBaudRateReg) = iBaudRateVal;
    *(initRegs[uartConfigs[curUartIdx].UART_channelNum].fBaudRateReg) = fBaudRateVal;
    
    lcrhVal = (uartConfigs[curUartIdx].parity) | (uartConfigs[curUartIdx].stopBits) | (uartConfigs[curUartIdx].wordLen) | (1 << 4);
    *(initRegs[uartConfigs[curUartIdx].UART_channelNum].lineControlReg) = lcrhVal;

    
    *(initRegs[uartConfigs[curUartIdx].UART_channelNum].cntrlReg) = UART_DEFAULT_CTL;    
  }
}

void UART_sendByte(UART_ConfigType* uartConfigs, uint8 confInd, uint8 byte)
{
  if(UART_CONF_NUM <= confInd)
  {
    return;
  }
  
  while(GET_BIT(*(sendRecRegs[confInd].flagReg), 5) != 0);
  *(sendRecRegs[uartConfigs[confInd].UART_channelNum].dataReg) = byte;
  
}

void UART_sendBytes(UART_ConfigType* uartConfigs, uint8 confInd, uint8* bytesPtr, uint8 bytesLen)
{
  uint8 byteNum;
  
  if(UART_CONF_NUM <= confInd)
  {
    return;
  }
  
  for(byteNum = 0; byteNum < bytesLen; byteNum++)
  {
    UART_sendByte(uartConfigs, confInd, bytesPtr[byteNum]);
  }
}

uint8 UART_recByte(UART_ConfigType* uartConfigs, uint8 confInd)
{
  uint8 data = 0x00;
  if(GET_BIT(*(sendRecRegs[confInd].flagReg), 4) == 0)
  {
    data = (uint8)(*(sendRecRegs[uartConfigs[confInd].UART_channelNum].dataReg));
  }
  
  return data;
}

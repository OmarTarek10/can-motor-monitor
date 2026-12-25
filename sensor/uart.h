#ifndef UART_H
#define UART_H

#include "std_types.h"
#include "uart_cfg.h"

#define CPU_FREQ                16000000

#define UART0_ID                0
#define UART1_ID                1
#define UART2_ID                2
#define UART3_ID                3
#define UART4_ID                4
#define UART5_ID                5
#define UART6_ID                6
#define UART7_ID                7

#define UART_NUM_OF_CHANNELS    8

#define UART_DEFAULT_LCRH       0x70
#define UART_DEFAULT_CTL        0x301

typedef enum{
  UART_NO_PARITY=0x00,  
  UART_EVEN_PARITY=0x06, 
  UART_ODD_PARITY=0x02
}UART_Parity;

typedef enum{
  UART_ONE_STOP=0x00, 
  UART_TWO_STOP=0x07
}UART_StopBits;

typedef enum{
  UART_5_BIT_WLEN=0x00,
  UART_6_BIT_WLEN=0x20,
  UART_7_BIT_WLEN=0x40,
  UART_8_BIT_WLEN=0x60
}UART_WordLength;

typedef enum{
  UART_RX_1_8_FULL=0x00,
  UART_RX_1_4_FULL=0x08,
  UART_RX_1_2_FULL=0x10,
  UART_RX_3_4_FULL=0x18,
  UART_RX_7_8_FULL=0x20,
}UART_FifoRxLevelSelect;

typedef struct{
  UART_Parity parity;
  UART_StopBits stopBits;
  UART_WordLength wordLen;
}UART_Config;

typedef struct{
  UART_FifoRxLevelSelect rxLevel;
}UART_InterruptConfig;

typedef struct{
  volatile uint32* cntrlReg;
  volatile uint32* iBaudRateReg;
  volatile uint32* fBaudRateReg;
  volatile uint32* lineControlReg;
}UART_InitRegs;

typedef struct{
  volatile uint32* flagReg;
  volatile uint32* dataReg;
}UART_SendRecRegs;

typedef struct{
  volatile uint32* altFunReg;
  volatile uint32* portCtrlReg;
  volatile uint32* analogModeReg;
  volatile uint32* digitalEnableReg;
}UART_AlternateInitRegs;

typedef struct{
  uint8 txRxPort;
  uint8 txRxPin;
}UART_RxTxPortPin;

typedef struct{
  uint8 UART_channelNum;
  uint32 UART_baudRate;
  UART_Parity parity;
  UART_StopBits stopBits;
  UART_WordLength wordLen;  
}UART_ConfigType;

extern UART_ConfigType uartConfigs[UART_CONF_NUM];

void UART_init(UART_ConfigType* uartConfigs);
void UART_sendByte(UART_ConfigType* uartConfigs, uint8 confInd, uint8 byte);
void UART_sendBytes(UART_ConfigType* uartConfigs, uint8 confInd, uint8* bytesPtr, uint8 bytesLen);
uint8 UART_recByte(UART_ConfigType* uartConfigs, uint8 confInd);

#endif
#ifndef _CAN_H_
#define _CAN_H_

#include "can_regs.h"
#include "tivac_regs.h"
#include "Std_Types.h"
#include "Common_Macros.h"
#include "can_conf.h"

#define CAN_500K_BIT_RATE       0

typedef enum {
  CAN0_ID=0x40040000,
  CAN1_ID=0x40041000 
}CAN_CanChannel;

typedef enum 
{
  CAN_BASIC=2,
  CAN_SILENT=3,
  CAN_LBACK=4
}CAN_CanMode ;

typedef enum {
  CAN_INT_ENABLE,
  CAN_INT_DISABLE
}CAN_Interrupt;

typedef enum {
  MSG_TX, 
  MSG_RX,
  MSG_TX_REMOTE,
  MSG_RX_REMOTE 
}CAN_MsgType;

typedef struct {
  CAN_CanChannel can;  
  CAN_CanMode mode;
  CAN_Interrupt interrupt;
  uint8 bitTiming;
}CAN_configType;

typedef enum {
  CAN_11_BIT, 
  CAN_29_BIT
}CAN_IdType;

typedef struct {
  CAN_CanChannel can; 
  uint32 msgID;  
  CAN_IdType IdLen;
  uint32 msgIDMask;
  CAN_MsgType canMsgType;
  uint8 msgObj;
  uint8* data;
  uint8 dataSize;
  CAN_Interrupt intRx;
  CAN_Interrupt intTx;
}CAN_msgType;

extern CAN_configType CAN_config;
extern uint8 receiveData[8];
extern uint8 sendData[8];
extern CAN_msgType recType;
extern CAN_msgType canMsgSend;

void CAN_init(const CAN_configType* Config_canInit);
void CAN_setMsgType(const CAN_msgType* msgType);
void CAN_receive(CAN_msgType* msgType);
void CAN_deInit(const CAN_configType * Config_canInit);
void CAN_interruptDisable (const CAN_configType * Config_canInit);

#endif 
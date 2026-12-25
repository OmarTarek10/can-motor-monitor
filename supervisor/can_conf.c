#include "can_conf.h"
#include "can.h"

uint8 receiveData[8] = {0};
uint8 sendData[8] = {0};

CAN_configType CAN_config = { 
  CAN_CHANNEL, 
  CAN_CONF_MODE, 
  CAN_CONF_INT,
  CAN_500K_BIT_RATE
};

CAN_msgType recType = {
    CAN0_ID,
    1,
    CAN_11_BIT, 
    1,
    MSG_RX, 
    1, 
    receiveData, 
    8, 
    CAN_INT_DISABLE,
    CAN_INT_DISABLE
};

CAN_msgType canMsgSend = {
    CAN0_ID, 
    2,
    CAN_11_BIT,
    2,
    MSG_TX,
    2,
    sendData, 
    8, 
    CAN_INT_DISABLE,
    CAN_INT_DISABLE
};
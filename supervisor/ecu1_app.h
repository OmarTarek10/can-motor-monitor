#ifndef ECU1_APP_H_
#define ECU1_APP_H_

#include "Std_Types.h"

#define APP_MIN_TEMP            10
#define APP_MAX_TEMP            25

#define APP_MIN_DIFF_TEMP_KNOWN 0.01

#define APP_MAX_HIGH_TEMP_TIME  3

#define APP_KEEP_ALIVE_CHECK_PERIOD             (100)
#define APP_KEEP_ALIVE_MAX_CHECK_PERIOD         (5000)

#define APP_CONNECTION_DEAD_MAX_PERIOD          (10)
#define APP_OVERHEAT_MAX_PERIOD                 (10)


#define APP_CAN_SEND_KEEP_ALIVE              0x01
#define APP_CAN_SEND_REMOTE                  0x02
#define APP_CAN_SEND_OVERHEAT                0x03        
#define APP_CAN_SEND_DTC_OVERHEAT            0x04
#define APP_CAN_SEND_FAULT_DTC               0x05
#define APP_CAN_SEND_OVERHEAT_DTC_REMOVER    0x06
#define APP_CAN_SEND_FAULT_DTC_REMOVER       0x07
#define APP_CAN_SEND_COMM_LOST_DTC_REMOVER   0x08


#define APP_REC_TEMPERATURE            0x01
#define APP_REC_KEEP_ALIVE             0x02
#define APP_REC_KNOWN_VOLTAGE          0x03        
#define APP_REC_SW1SW2                 0x04
#define APP_REC_SW2                    0x05
#define APP_REC_SW1                    0x06

typedef enum
{
    APP_CONNECTION_LOST, 
    APP_NORMAL, 
    APP_FAULT, 
    APP_OVERHEAT,
    APP_OVERHEAT_DTC,
    APP_FAULT_DTC,
    APP_CONNECTION_LOST_DTC,
    APP_DEAD,
    APP_UNKOWN
}APP_States;

typedef enum
{
    APP_NO_MSG,
    APP_KEEP_ALIVE_MSG,
    APP_TEMP_MSG,
    APP_ADC_HEALTH,
    APP_SW2SW1_MSG,
    APP_SW2_MSG,
    APP_SW1_MSG
}APP_LastMsg;

typedef enum
{
  APP_NO_SEND_MSG,
  APP_KEEP_ALIVE_SEND_MSG,
  APP_SEND_REMOTE,
  APP_SEND_OVERHEAT,
  APP_SEND_FAULT_DTC,
  APP_SEND_OVERHEAT_DTC,
  APP_SEND_COMM_LOST_DTC_REMOVER,
  APP_SEND_OVERHEAT_DTC_REMOVER,
  APP_SEND_FAULT_DTC_REMOVER
}APP_SendMsg;

void APP_init(void* ptr);
void APP_sendCan(void* ptr);
void APP_receiveCan(void* ptr);
void APP_checkTemperature(void* ptr);
void APP_dtcSaver(void* ptr);
void APP_localDtcChecker(void* ptr);
void APP_dtcRemover(void* ptr);
void APP_preformState(void* ptr);

#endif
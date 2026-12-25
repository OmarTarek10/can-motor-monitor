#ifndef ECU2_APP_H_
#define ECU2_APP_H_

#define APP_KEEP_ALIVE_CHECK_PERIOD             (100)
#define APP_KEEP_ALIVE_MAX_CHECK_PERIOD         (5000)

#define APP_CONNECTION_DEAD_MAX_PERIOD          (10)

#define APP_BETA                                (0.1)
#define APP_EXP_MOVING_AVG(PREV_READ, CUR_READ) (APP_BETA * PREV_READ + (1 - APP_BETA) * CUR_READ)

#define APP_REC_KEEP_ALIVE              0x01
#define APP_REC_REMOTE                  0x02
#define APP_REC_OVERHEAT                0x03        
#define APP_REC_DTC_OVERHEAT            0x04
#define APP_REC_FAULT_DTC               0x05
#define APP_REC_OVERHEAT_DTC_REMOVER    0x06
#define APP_REC_FAULT_DTC_REMOVER       0x07
#define APP_REC_COMM_LOST_DTC_REMOVER   0x08


#define APP_SEND_TEMPERATURE            0x01
#define APP_SEND_KEEP_ALIVE             0x02
#define APP_SEND_KNOWN_VOLTAGE          0x03        
#define APP_SEND_SW1SW2                 0x04
#define APP_SEND_SW2                    0x05
#define APP_SEND_SW1                    0x06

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
    APP_REMOTE_MSG,
    APP_OVERHEAT_MSG,
    APP_OVERHEAT_DTC_MSG,
    APP_FAULT_DTC_MSG,
    APP_OVERHEAT_DTC_REMOVER,
    APP_FAULT_DTC_REMOVER,
    APP_COMM_LOST_DTC_REMOVER,
}APP_LastMsg;

void APP_init(void* ptr);
void APP_updateTemperature(void* ptr);
void APP_receiveKeepAlive(void* ptr);
void APP_receiveRemoteFrame(void* ptr);
void APP_adcHealth(void* ptr);
void APP_preformState(void* ptr);
void APP_updateLastMsg(void* ptr);
void APP_dtcMsg(void* ptr);
void APP_dtcRemover(void* ptr);
void APP_dtcRemoverConfirm(void* ptr);

#endif
/******************************************************************/
/*Module Name: Integration.h                                      */
/*Author: Team 3                                                  */
/*Purpose: Project                                                */
/******************************************************************/
#ifndef INTEGRATION_H
#define INTEGRATION_H

#include "ecu1_app.h"

//Add functions prototypes
void APP_init(void* ptr);
void APP_sendCan(void* ptr);
void APP_receiveCan(void* ptr);
void APP_receiveKeepAlive(void* ptr);
void APP_checkTemperature(void* ptr);
void APP_dtcSaver(void* ptr);
void APP_localDtcChecker(void* ptr);
void APP_dtcRemover(void* ptr);
void APP_preformState(void* ptr);


#endif
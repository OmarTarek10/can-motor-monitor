/******************************************************************/
/*Module Name: Integration.h                                      */
/*Author: Team 3                                                  */
/*Purpose: Project                                                */
/******************************************************************/
#ifndef INTEGRATION_H
#define INTEGRATION_H

#include "ecu2_app.h"

//Add functions prototypes
void APP_updateTemperature(void* ptr);
void APP_receiveKeepAlive(void* ptr);
void APP_receiveRemoteFrame(void* ptr);
void APP_adcHealth(void* ptr);
void APP_preformState(void* ptr);
void APP_dtcRemover(void* ptr);
void APP_dtcRemoverConfirm(void* ptr);


#endif
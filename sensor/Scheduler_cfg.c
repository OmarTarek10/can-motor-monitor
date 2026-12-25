/******************************************************************/
/*Module Name: scheduler_cfg.c                                        */
/*Author: Team 3                                                  */
/*Purpose: Project                                                */
/******************************************************************/

#include "Scheduler_cfg.h"
#include "Integration.h"

Scheduler_Cfg_Type Scheduler_Cfg[NUMBER_OF_FUNCTIONS] = 
{
  {
    .func_ptr = APP_updateTemperature,
    .Period = 500,
  },
  {
    .func_ptr = APP_updateLastMsg,
    .Period = 100
  },
  {
    .func_ptr = APP_receiveKeepAlive,
    .Period = 100,
  },
  {
    .func_ptr = APP_receiveRemoteFrame,
    .Period = 100,
  },
  {
    .func_ptr = APP_adcHealth,
    .Period = 100
  },
  {
    .func_ptr = APP_dtcMsg,
    .Period = 100
  },
  {
    .func_ptr = APP_dtcRemover,
    .Period = 100
  },
  {
    .func_ptr = APP_dtcRemoverConfirm,
    .Period = 100
  },
  {
    .func_ptr = APP_preformState,
    .Period = 1000
  },
};
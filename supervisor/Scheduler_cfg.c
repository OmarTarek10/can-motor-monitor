/******************************************************************/
/*Module Name: scheduler_cfg.c                                    */
/*Author: Team 3                                                  */
/*Purpose: Project                                                */
/******************************************************************/

#include "Scheduler_cfg.h"
#include "Integration.h"

Scheduler_Cfg_Type Scheduler_Cfg[NUMBER_OF_FUNCTIONS] = 
{
  {
    .func_ptr = APP_receiveCan,
    .Period = 100,
  },
  {
    .func_ptr = APP_receiveKeepAlive,
    .Period = 100,
  },
  {
    .func_ptr = APP_checkTemperature,
    .Period = 100,
  },
  {
    .func_ptr = APP_dtcSaver,
    .Period = 100,
  },
  {
    .func_ptr = APP_localDtcChecker,
    .Period = 100,
  },
  {
    .func_ptr = APP_dtcRemover,
    .Period = 100,
  },
  {
    .func_ptr = APP_sendCan,
    .Period = 100,
  },
  {
    .func_ptr = APP_preformState,
    .Period = 1000
  },
};
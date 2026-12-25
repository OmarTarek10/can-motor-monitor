/******************************************************************/
/*Module Name: scheduler_cfg.h                                    */
/*Author: Team 3                                                  */
/*Purpose: Project                                                */
/******************************************************************/
#ifndef SCHEDULER_CFG_H_
#define SCHEDULER_CFG_H_


#include "Std_Types.h"

#define OS_CREATE_TASK_API               (STD_ON)                    

#define OS_TIME_MS                          (10)

#define NUMBER_OF_FUNCTIONS                 (9U)

#define MAX_NUMBER_OF_FUNCTIONS             (10U)

// BELONGS TO SYSTICK
#define MAX_TIME_MS                         (1000U)

typedef struct 
{
  void (*func_ptr)(void*);
  uint32 Period;
  
}Scheduler_Cfg_Type;


extern Scheduler_Cfg_Type Scheduler_Cfg[NUMBER_OF_FUNCTIONS];

#endif
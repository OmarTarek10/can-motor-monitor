/******************************************************************/
/*Module Name: scheduler.h                                        */
/*Author: Team 3                                                  */
/*Purpose: Project                                                */
/******************************************************************/
#ifndef SCHEDULER_H_
#define SCHEDULER_H_

#include "Std_Types.h"
#include "Scheduler_cfg.h"
void Scheduler_Init (void);
/******************************************************************/
/*Function Name: Sch_Create_Task                                  */
/*Inputs       : new_func_ptr: The task to be passed here         */
/*               New_Period : Task Periodicity                    */
/*Outputs      : E_NOT_OK: if task wasn't created                 */
/*             : E_OK: if no error occured                        */
/*Reentrancy   : Reentrant                                        */
/*Synchronous  : Synchronous                                      */
/*Description  : Creates task and sets it periodicity             */
/******************************************************************/

#if (OS_CREATE_TASK_API == STD_ON)
Std_ReturnType Sch_Create_Task ( void (*new_func_ptr)(void*) , uint32 New_Period);
#endif
/******************************************************************/
/*Function Name: Start_Sch                                        */
/*Inputs       : -                                                */
/*Outputs      : -                                                */
/*Reentrancy   : Reentrant                                        */
/*Synchronous  : Synchronous                                      */
/*Description  : Starts Scheduler                                 */
/******************************************************************/

void Start_Sch (void);

/******************************************************************/
/*Function Name: Sch_Ticks                                        */
/*Inputs       : -                                                */
/*Outputs      : -                                                */
/*Reentrancy   : Reentrant                                        */
/*Synchronous  : Synchronous                                      */
/*Description  : Callback Function to Increment Ticks                                 */
/******************************************************************/

void Sch_Ticks (void);

#endif

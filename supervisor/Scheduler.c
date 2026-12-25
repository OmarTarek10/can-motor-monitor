/******************************************************************/
/*Module Name: scheduler.c                                        */
/*Author: Team 3                                                  */
/*Purpose: Project                                                */
/******************************************************************/
#include "Scheduler.h"
#include "systic.h"
#include "Scheduler_cfg.h"

#define Enable_Interrupts()    __asm("CPSIE I")
#define Disable_Interrupts()   __asm("CPSID I") 
#define Wait_For_Interrupt()     __asm("WFI")


uint32 g_ticks = 0;

boolean Systick_Entered = FALSE;

uint8 Num_Of_Functions = 0;


Scheduler_Cfg_Type Functions [MAX_NUMBER_OF_FUNCTIONS];




void Scheduler_Init(void)
{
  for (;Num_Of_Functions < NUMBER_OF_FUNCTIONS; Num_Of_Functions++)
  {
    Functions[Num_Of_Functions].func_ptr = Scheduler_Cfg[Num_Of_Functions].func_ptr;
    Functions[Num_Of_Functions].Period = Scheduler_Cfg[Num_Of_Functions].Period;
  }
}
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
Std_ReturnType Sch_Create_Task ( void (*new_func_ptr)(void*) , uint32 New_Period)
{
  uint8 result = E_OK;
  if (Num_Of_Functions < MAX_NUMBER_OF_FUNCTIONS)
  {
    Functions[Num_Of_Functions].func_ptr = new_func_ptr;
    Functions[Num_Of_Functions].Period = New_Period;
    Num_Of_Functions++;
    
  }
  else
  {
    result = E_NOT_OK;
  }
  return result;
}
#endif
/******************************************************************/
/*Function Name: Start_Sch                                        */
/*Inputs       : -                                                */
/*Outputs      : -                                                */
/*Reentrancy   : Reentrant                                        */
/*Synchronous  : Synchronous                                      */
/*Description  : Starts Scheduler                                 */
/******************************************************************/
void Start_Sch (void)
{ 
  SYSTIC_setCallBack(Sch_Ticks);
  SYSTIC_init(OS_TIME_MS);
  Enable_Interrupts();
  for (;;)
  {
    if (Systick_Entered == TRUE)
    {
      for (int i = 0 ; i < Num_Of_Functions; i++)
      {  
        uint32 My_Func_Period = (uint32)((float32)Functions[i].Period / OS_TIME_MS);
        if ( (g_ticks % My_Func_Period == 0) && (g_ticks != 0) )
        {
          Functions[i].func_ptr(NULL_PTR);
        }
        else
        {
          
        }
        
      }
      
    }
    Systick_Entered = FALSE;
    Wait_For_Interrupt();
  }
}
/******************************************************************/
/*Function Name: Sch_Ticks                                        */
/*Inputs       : -                                                */
/*Outputs      : -                                                */
/*Reentrancy   : Reentrant                                        */
/*Synchronous  : Synchronous                                      */
/*Description  : Callback Function to Increment Ticks                                 */
/******************************************************************/

void Sch_Ticks (void)
{
  Systick_Entered = TRUE;
  g_ticks++;
}






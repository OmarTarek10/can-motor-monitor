/******************************************************************/
/*Module Name: systick.c                                          */
/*Author: Team 3                                                  */
/*Purpose: Project                                                */
/******************************************************************/
#include "systic.h"
#include "tivac_regs.h"

static void (*localPtrToFunc)(void) = NULL;

void SysTick_Handler(void)
{
  if(NULL != localPtrToFunc)
  {
    localPtrToFunc();
  }
}

/****************************************************************************/
/*Function Name: SYSTIC_delay_ms                                            */
/*Inputs       : delayTime: Delay time needed in milliseconds               */
/*Outputs      : -                                                          */
/*Reentrancy   : Reentrant                                                  */
/*Synchronous  : Synchronous                                                */
/*Description  : Delay for the provided time value in milliseconds          */
/****************************************************************************/

void SYSTIC_delay_ms(uint16 delayTime)
{
  uint8 reqNumOfIter, curIter;
  uint16 reloadVal;
  
  reloadVal = delayTime % SYSTIC_MAX_MS_TIME;
  
  if(reloadVal == 0)
  {
    reloadVal = SYSTIC_MAX_MS_TIME;
  }
  
  reqNumOfIter = delayTime / reloadVal;
  
  NVIC_ST_CTRL_R = SYSTIC_ENABLE_NO_INTERRUPT;
  NVIC_ST_RELOAD_R = reloadVal * SYSTIC_TIME_MS_SCALE_FACTOR;
  
  for(curIter = 0; curIter < reqNumOfIter; curIter++)
  {
    while((NVIC_ST_CTRL_R & 0x10000) == 0);
  }
  
  NVIC_ST_CTRL_R = 0;
  NVIC_ST_RELOAD_R = 0;
  NVIC_ST_CURRENT_R = 0;
}

/****************************************************************************/
/*Function Name: SYSTIC_delay_us                                            */
/*Inputs       : delayTime: Delay time needed in microseconds               */
/*Outputs      : -                                                          */
/*Reentrancy   : Reentrant                                                  */
/*Synchronous  : Synchronous                                                */
/*Description  : Delay for the provided time value in microseconds          */
/****************************************************************************/

void SYSTIC_delay_us(uint32 delayTime)
{
  uint8 reqNumOfIter, curIter;
  uint32 reloadVal;
  
  reloadVal = delayTime % SYSTIC_MAX_US_TIME;
  
  if(reloadVal == 0)
  {
    reloadVal = SYSTIC_MAX_US_TIME;
  }
  
  reqNumOfIter = delayTime / reloadVal;
  
  NVIC_ST_CTRL_R = SYSTIC_ENABLE_NO_INTERRUPT;
  NVIC_ST_RELOAD_R = reloadVal * SYSTIC_TIME_US_SCALE_FACTOR;
  
  for(curIter = 0; curIter < reqNumOfIter; curIter++)
  {
    while((NVIC_ST_CTRL_R & 0x10000) == 0);
  }
  
  NVIC_ST_CTRL_R = 0;
  NVIC_ST_RELOAD_R = 0;
  NVIC_ST_CURRENT_R = 0;  
}

/****************************************************************************/
/*Function Name: SYSTIC_init                                                */
/*Inputs       : delayTime: initial delay time needed by systick            */
/*Outputs      : -                                                          */
/*Reentrancy   : Reentrant                                                  */
/*Synchronous  : Synchronous                                                */
/*Description  : This initializes and starts the systick timer              */
/****************************************************************************/

void SYSTIC_init(uint16 msTime)
{
  NVIC_ST_CTRL_R = SYSTIC_ENABLE_WITH_INTERRUPT;
  NVIC_ST_RELOAD_R = msTime * SYSTIC_TIME_MS_SCALE_FACTOR;
}

/******************************************************************************************/
/*Function Name: SYSTIC_setCallBack                                                       */
/*Inputs       : ptrToFunc: Call back function to be used when systick interrupt is fired */
/*Outputs      : Recieved Data (byte)                                                     */
/*Reentrancy   : Reentrant                                                                */
/*Synchronous  : Synchronous                                                              */
/*Description  : This function Returns the received byte by UART                          */
/******************************************************************************************/

void SYSTIC_setCallBack(void (*ptrToFunc)(void))
{
  localPtrToFunc = ptrToFunc;
}
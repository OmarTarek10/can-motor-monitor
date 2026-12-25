/******************************************************************/
/*Module Name: systick.h                                          */
/*Author: Team 3                                                  */
/*Purpose: Project                                                */
/******************************************************************/
#ifndef SYSTIC_H
#define SYSTIC_H

#include "std_types.h"

#define CPU_FREQ                        16000000

#define SYSTIC_TIME_MS_SCALE_FACTOR     (CPU_FREQ/1000)
#define SYSTIC_TIME_US_SCALE_FACTOR     (CPU_FREQ/1000000)
#define SYSTIC_ENABLE_WITH_INTERRUPT    7
#define SYSTIC_ENABLE_NO_INTERRUPT      5
#define SYSTIC_MAX_MS_TIME              1000
#define SYSTIC_MAX_US_TIME              1000000

/****************************************************************************/
/*Function Name: SYSTIC_delay_ms                                            */
/*Inputs       : delayTime: Delay time needed in milliseconds               */
/*Outputs      : -                                                          */
/*Reentrancy   : Reentrant                                                  */
/*Synchronous  : Synchronous                                                */
/*Description  : Delay for the provided time value in milliseconds          */
/****************************************************************************/

void SYSTIC_delay_ms(uint16 delayTime);

/****************************************************************************/
/*Function Name: SYSTIC_delay_us                                            */
/*Inputs       : delayTime: Delay time needed in microseconds               */
/*Outputs      : -                                                          */
/*Reentrancy   : Reentrant                                                  */
/*Synchronous  : Synchronous                                                */
/*Description  : Delay for the provided time value in microseconds          */
/****************************************************************************/

void SYSTIC_delay_us(uint32 delayTime);

/****************************************************************************/
/*Function Name: SYSTIC_init                                                */
/*Inputs       : delayTime: initial delay time needed by systick            */
/*Outputs      : -                                                          */
/*Reentrancy   : Reentrant                                                  */
/*Synchronous  : Synchronous                                                */
/*Description  : This initializes and starts the systick timer              */
/****************************************************************************/

void SYSTIC_init(uint16 msTime);

/******************************************************************************************/
/*Function Name: SYSTIC_setCallBack                                                       */
/*Inputs       : ptrToFunc: Call back function to be used when systick interrupt is fired */
/*Outputs      : Recieved Data (byte)                                                     */
/*Reentrancy   : Reentrant                                                                */
/*Synchronous  : Synchronous                                                              */
/*Description  : This function Returns the received byte by UART                          */
/******************************************************************************************/

void SYSTIC_setCallBack(void (*ptrToFunc)(void));

#endif
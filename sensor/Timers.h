/******************************************************************************
*
* Module: Timers
*
* File Name: Timers.h
*
* Description:  Header file for TM4C123GH6PM Microcontroller - Timers Driver
*
* Author: Team 3
******************************************************************************/
#ifndef TIMERS_H
#define TIMERS_H
#include "Std_Types.h"


#define TIMER_CFG_0_ID                          (0U)
#define TIMER_CFG_1_ID                          (1U)
#define TIMER_CFG_2_ID                          (2U)
/*******************************************************************************
*                              Module Definitions                              *
*******************************************************************************/
#define TICKS_TIME_MS(time,prescaler) ((unsigned long long)(((16000.0/prescaler) * (time)) - 1))

#define INTERRUPT_SIZE          (12U)

#define TIMER_0_A_INT_NUM       (19U)
#define TIMER_0_B_INT_NUM       (20U)
#define TIMER_1_A_INT_NUM       (21U)
#define TIMER_1_B_INT_NUM       (22U)
#define TIMER_2_A_INT_NUM       (23U)
#define TIMER_2_B_INT_NUM       (24U)
#define TIMER_3_A_INT_NUM       (35U-32U)
#define TIMER_3_B_INT_NUM       (36U-32U)
#define TIMER_4_A_INT_NUM       (70U-64U)
#define TIMER_4_B_INT_NUM       (71U-64U)
#define TIMER_5_A_INT_NUM       (92U-64U)
#define TIMER_5_B_INT_NUM       (93U-64U)

#define MAX_TICKS_32    (4294967296UL)
#define MAX_TICKS_16    (65536UL)
/*******************************************************************************
*                              Module Data Types                              *
*******************************************************************************/



typedef enum 
{
  TIMER_0 , TIMER_1 , TIMER_2 , TIMER_3 , TIMER_4 , TIMER_5
    
}TimerNum_Type;
typedef enum 
{
  TIMER_A , TIMER_B
    
}TimerId_Type;

typedef enum 
{
  TIMER_32 , TIMER_16 = 0x04
    
}TimerWidth_Type;

typedef enum 
{
  ONE_SHOT_MODE = 0x01 , PERIODIC_MODE 
    
}TimerMode_Type;

typedef enum 
{
  POLLING_MODE , INTERRUPT_MODE 
    
}Timer_Int_Poll_Mode_Type;

typedef enum 
{
  COUNT_DOWN , COUNT_UP 
    
}Timer_Count_Dir_Type;

typedef uint32 TimerIntervalLoad_Type;
typedef uint8 TimerPrescaler_Type;
typedef uint8 IntPriority_Type;





typedef enum
{
  TIMER_0_A , TIMER_0_B , TIMER_1_A , TIMER_1_B , TIMER_2_A , TIMER_2_B ,
  TIMER_3_A , TIMER_3_B , TIMER_4_A , TIMER_4_B , TIMER_5_A , TIMER_5_B , 
}TimerIntIdx_Type;



/*******************************************************************************
*                      Function Prototypes                                    *
*******************************************************************************/


Std_ReturnType Timer_Init (uint8 TimerCfg_Idx);


void Timer_Polling (uint8 TimerCfg_Idx);

void Timer_DeInit (uint8 TimerCfg_Idx);

/*******************************************************************************
 *                      Private Functions Prototypes                          *
 *******************************************************************************/
void Timer_Set_ISR_CallBack (Ptr_2_Func Func_Ptr , TimerNum_Type TimerNum, TimerId_Type TimerId );


void Timer_Int_Priority_Set (TimerNum_Type TimerNum, TimerId_Type TimerId , IntPriority_Type IntPriority );

/*******************************************************************************
 *                      Interrupt Service Routines                          *
 *******************************************************************************/
void Timer0A_Handler (void);
void Timer0B_Handler (void);

void Timer1A_Handler (void);
void Timer1B_Handler (void);

void Timer2A_Handler (void);
void Timer2B_Handler (void);

void Timer3A_Handler (void);
void Timer3B_Handler (void);

void Timer4A_Handler (void);
void Timer4B_Handler (void);

void Timer5A_Handler (void);
void Timer5B_Handler (void);

#endif



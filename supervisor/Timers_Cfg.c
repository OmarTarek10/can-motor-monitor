/******************************************************************************
*
* Module: Timers
*
* File Name: Timers_Cfg.c
*
* Description:  Source file for TM4C123GH6PM Microcontroller - Timer Configurations
*
* Author: Team 3
******************************************************************************/

#include "Timers_Cfg.h"
#include "Timers_Clbks.h"

#define MAX_TIME_MS_16MHZCLK_32BITS                             (268435)/*ms*/
#define MAX_TIME_MS_16MHZCLK_16BITS_NO_PRESCALER                (4)/*ms*/

#define MAX_TIME_MS_16MHZCLK_16BITS_WITH_MAX_PRESCALER          (1044)/*ms*/

TimerCfg_Type TimerCfg_Instances[NUMBER_OF_TIMERS_CFGS_NEEDED] = 
{
  {
    .TimerNum = TIMER_0,
    .TimerId = TIMER_A,
    .TimerWidth = TIMER_16,
    .TimerMode = ONE_SHOT_MODE,
    .TimerIntPollMode = INTERRUPT_MODE,
    .TimerIntPriority = 7,
    .Timer_Count_Dir = COUNT_DOWN,
    .Time_ms = 40,
    .Timer_Callback = Button_1_Clbk 
  },
  {
    .TimerNum = TIMER_0,
    .TimerId = TIMER_B,
    .TimerWidth = TIMER_16,
    .TimerMode = ONE_SHOT_MODE,
    .TimerIntPollMode = INTERRUPT_MODE,
    .TimerIntPriority = 7,
    .Timer_Count_Dir = COUNT_DOWN,
    .Time_ms = 40,
    .Timer_Callback =  Button_2_Clbk
  },
  {
    .TimerNum = TIMER_1,
    .TimerId = TIMER_A,
    .TimerWidth = TIMER_32,
    .TimerMode = ONE_SHOT_MODE,
    .TimerIntPollMode = POLLING_MODE,
    .TimerIntPriority = 7,
    .Timer_Count_Dir = COUNT_DOWN,
    .Time_ms = 1000,
    .Timer_Callback = NULL_PTR 
  }
};

/******************************************************************************
*
* Module: Timers
*
* File Name: Timers_Cfg.h
*
* Description:  Header file for TM4C123GH6PM Microcontroller - Timer Configurations
*
* Author: Team 3
******************************************************************************/

#ifndef TIMERS_CFG_H
#define TIMERS_CFG_H

#include "Timers.h"

#define NUMBER_OF_TIMERS_CFGS_NEEDED            (3U)

#define TIMER_CFG_0_ID                          (0U)
#define TIMER_CFG_1_ID                          (1U)
#define TIMER_CFG_2_ID                          (2U)

typedef struct
{
  TimerNum_Type                 TimerNum;
  TimerId_Type                  TimerId; 
  TimerWidth_Type               TimerWidth;
  TimerMode_Type                TimerMode;
  Timer_Int_Poll_Mode_Type      TimerIntPollMode;
  IntPriority_Type              TimerIntPriority;
  Timer_Count_Dir_Type          Timer_Count_Dir;
  uint32                        Time_ms;
  Ptr_2_Func                    Timer_Callback;
  
}TimerCfg_Type;


extern TimerCfg_Type TimerCfg_Instances[NUMBER_OF_TIMERS_CFGS_NEEDED];
#endif
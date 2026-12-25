/******************************************************************************
*
* Module: Timers
*
* File Name: Timers.c
*
* Description:  Source file for TM4C123GH6PM Microcontroller - Timers Driver
*
* Author: Team 3
******************************************************************************/


#include "Timers.h"
#include "Timers_Cfg.h"
#include "Timers_Regs.h"
#include "tivac_regs.h"
#include "Common_Macros.h"


/*******************************************************************************
*                              Global Variables                                *
*******************************************************************************/
Ptr_2_Func CallBack_Ptr[INTERRUPT_SIZE] = {NULL_PTR};
/*******************************************************************************
*                              Function Definitions                            *
*******************************************************************************/




/************************************************************************************
* Service Name: Timer_Init
* Sync/Async: Synchronous
* Reentrancy: Non Reentrant
* Parameters (in):  TimerCfg_Idx - Index of the Configuration Struct
* Parameters (inout): None
* Parameters (out): None
* Return value:  Std_ReturnType - E_OK: success
E_NOT_OK: controller mode could not be changed
* Description:  Function to Initialize a Timer.
************************************************************************************/

Std_ReturnType Timer_Init (uint8 TimerCfg_Idx)
{
  
  TimerRegisters_Type* Timer_Ptr;
  uint32 Ticks = 0;
  uint16 Prescale = 1;
  
  switch (TimerCfg_Instances[TimerCfg_Idx].TimerNum)
  {
  case TIMER_0:
    Timer_Ptr = TIMER0_BASE ;
    SET_BIT(SYSCTL_RCGCTIMER_R,TimerCfg_Instances[TimerCfg_Idx].TimerNum) ;
    while ( BIT_IS_CLEAR(SYSCTL_RCGCTIMER_R,TimerCfg_Instances[TimerCfg_Idx].TimerNum) );
    break;
    
  case TIMER_1:
    Timer_Ptr = TIMER1_BASE;
    SET_BIT(SYSCTL_RCGCTIMER_R,TimerCfg_Instances[TimerCfg_Idx].TimerNum);
    
    while ( BIT_IS_CLEAR(SYSCTL_RCGCTIMER_R,TimerCfg_Instances[TimerCfg_Idx].TimerNum) );
    break;
    
  case TIMER_2:
    Timer_Ptr = TIMER2_BASE;
    SET_BIT(SYSCTL_RCGCTIMER_R,TimerCfg_Instances[TimerCfg_Idx].TimerNum);
    while ( BIT_IS_CLEAR(SYSCTL_RCGCTIMER_R,TimerCfg_Instances[TimerCfg_Idx].TimerNum) );
    
    break;
    
  case TIMER_3:
    Timer_Ptr = TIMER3_BASE;
    SET_BIT(SYSCTL_RCGCTIMER_R,TimerCfg_Instances[TimerCfg_Idx].TimerNum);
    while ( BIT_IS_CLEAR(SYSCTL_RCGCTIMER_R,TimerCfg_Instances[TimerCfg_Idx].TimerNum) );
    
    break;
    
  case TIMER_4:
    Timer_Ptr = TIMER4_BASE;
    SET_BIT(SYSCTL_RCGCTIMER_R,TimerCfg_Instances[TimerCfg_Idx].TimerNum);
    
    while ( BIT_IS_CLEAR(SYSCTL_RCGCTIMER_R,TimerCfg_Instances[TimerCfg_Idx].TimerNum) );
    break;
    
  case TIMER_5 :
    Timer_Ptr = TIMER5_BASE;
    SET_BIT(SYSCTL_RCGCTIMER_R,TimerCfg_Instances[TimerCfg_Idx].TimerNum);
    while ( BIT_IS_CLEAR(SYSCTL_RCGCTIMER_R,TimerCfg_Instances[TimerCfg_Idx].TimerNum) );
    
    break;
    
  default :
    return E_NOT_OK;
  }
  
  
  
  if ( TIMER_A == TimerCfg_Instances[TimerCfg_Idx].TimerId)
  {
    CLEAR_BIT(Timer_Ptr->GPTMCTL ,  TAEN);
    Timer_Ptr->GPTMCFG = TimerCfg_Instances[TimerCfg_Idx].TimerWidth;
    Timer_Ptr->GPTMTAMR = (Timer_Ptr->GPTMTAMR & TAMR_MASK) | (TimerCfg_Instances[TimerCfg_Idx].TimerMode);
    //Timer_Ptr->GPTMTAMR |=  (TimerCfg_Instances[TimerCfg_Idx].TimerIntPollMode << TAMIE);
    Timer_Ptr->GPTMTAMR |= (TimerCfg_Instances[TimerCfg_Idx].Timer_Count_Dir << TACDIR);
    SET_BIT(Timer_Ptr->GPTMCTL,TASTALL); // CHECK STALL
    
    if (TimerCfg_Instances[TimerCfg_Idx].TimerWidth == TIMER_32)
    {
      Prescale = 1;
      if ( TICKS_TIME_MS( TimerCfg_Instances[TimerCfg_Idx].Time_ms ,Prescale) >= (MAX_TICKS_32 -1))
      {
        Ticks = MAX_TICKS_32 - 1;
      }
      else
      {
        Ticks = TICKS_TIME_MS(TimerCfg_Instances[TimerCfg_Idx].Time_ms,Prescale);
      }
      
    }
    else if(TimerCfg_Instances[TimerCfg_Idx].TimerWidth == TIMER_16 &&TimerCfg_Instances[TimerCfg_Idx].Timer_Count_Dir == COUNT_UP)
    {
      Prescale = 1;
      if ( TICKS_TIME_MS(TimerCfg_Instances[TimerCfg_Idx].Time_ms,Prescale) >= (MAX_TICKS_16 - 1))
      {
        Ticks = MAX_TICKS_16 - 1;
      }
      else
      {
        Ticks = TICKS_TIME_MS(TimerCfg_Instances[TimerCfg_Idx].Time_ms,Prescale);
      }
    }
    else if(TimerCfg_Instances[TimerCfg_Idx].TimerWidth == TIMER_16 && TimerCfg_Instances[TimerCfg_Idx].Timer_Count_Dir == COUNT_DOWN)
    {
      Prescale = 1;
      if ( TICKS_TIME_MS(TimerCfg_Instances[TimerCfg_Idx].Time_ms,Prescale) >= (MAX_TICKS_16 - 1))
      {
        for(; Prescale <= 255; Prescale++)
        {
          if ( TICKS_TIME_MS(TimerCfg_Instances[TimerCfg_Idx].Time_ms,Prescale) >= (MAX_TICKS_16 - 1))
          {
            Ticks = MAX_TICKS_16 - 1;
          }
          else
          {
            Ticks = TICKS_TIME_MS(TimerCfg_Instances[TimerCfg_Idx].Time_ms,Prescale);
            break;
          }
        }
      }
      else
      {
        Ticks = TICKS_TIME_MS(TimerCfg_Instances[TimerCfg_Idx].Time_ms,Prescale);
      }
    }
    Timer_Ptr->GPTMTAILR =Ticks;
    Timer_Ptr->GPTMTAPR = Prescale;
    Timer_Ptr->GPTMIMR |= (TimerCfg_Instances[TimerCfg_Idx].TimerIntPollMode << TATOIM);
    if (INTERRUPT_MODE ==TimerCfg_Instances[TimerCfg_Idx].TimerIntPollMode)
    {
      Timer_Set_ISR_CallBack(TimerCfg_Instances[TimerCfg_Idx].Timer_Callback,TimerCfg_Instances[TimerCfg_Idx].TimerNum,TimerCfg_Instances[TimerCfg_Idx].TimerId);
      Timer_Int_Priority_Set(TimerCfg_Instances[TimerCfg_Idx].TimerNum,TimerCfg_Instances[TimerCfg_Idx].TimerId,TimerCfg_Instances[TimerCfg_Idx].TimerIntPriority);
    }
    SET_BIT(Timer_Ptr->GPTMCTL ,  TAEN);
  }
  else
  {
    CLEAR_BIT(Timer_Ptr->GPTMCTL ,  TBEN);
    Timer_Ptr->GPTMCFG = TimerCfg_Instances[TimerCfg_Idx].TimerWidth;
    Timer_Ptr->GPTMTBMR = (Timer_Ptr->GPTMTBMR & TBMR_MASK) | (TimerCfg_Instances[TimerCfg_Idx].TimerMode);
    //Timer_Ptr->GPTMTBMR |=  (TimerCfg_Instances[TimerCfg_Idx].TimerIntPollMode << TBMIE);
    Timer_Ptr->GPTMTBMR |= (TimerCfg_Instances[TimerCfg_Idx].Timer_Count_Dir << TBCDIR);
    SET_BIT(Timer_Ptr->GPTMCTL,TBSTALL); // CHECK STALL
    
    if(TimerCfg_Instances[TimerCfg_Idx].TimerWidth == TIMER_16 &&TimerCfg_Instances[TimerCfg_Idx].Timer_Count_Dir == COUNT_UP)
    {
      Prescale = 1;
      if ( TICKS_TIME_MS(TimerCfg_Instances[TimerCfg_Idx].Time_ms,Prescale) > MAX_TICKS_16)
      {
        Ticks = MAX_TICKS_16 - 1;
      }
      else
      {
        Ticks = TICKS_TIME_MS(TimerCfg_Instances[TimerCfg_Idx].Time_ms,Prescale);
      }
    }
    else if(TimerCfg_Instances[TimerCfg_Idx].TimerWidth == TIMER_16 && TimerCfg_Instances[TimerCfg_Idx].Timer_Count_Dir == COUNT_DOWN)
    {
      Prescale = 1;
      if ( TICKS_TIME_MS(TimerCfg_Instances[TimerCfg_Idx].Time_ms,Prescale) >= (MAX_TICKS_16 - 1))
      {
        for(; Prescale <= 255; Prescale++)
        {
          if ( TICKS_TIME_MS(TimerCfg_Instances[TimerCfg_Idx].Time_ms,Prescale) >= (MAX_TICKS_16 - 1))
          {
            Ticks = MAX_TICKS_16 - 1;
          }
          else
          {
            Ticks = TICKS_TIME_MS(TimerCfg_Instances[TimerCfg_Idx].Time_ms,Prescale);
            break;
          }
        }
      }
      else
      {
        Ticks = TICKS_TIME_MS(TimerCfg_Instances[TimerCfg_Idx].Time_ms,Prescale);
      }
    }
    Timer_Ptr->GPTMTBILR = Ticks;
    Timer_Ptr->GPTMTBPR = Prescale;
    Timer_Ptr->GPTMIMR |= (TimerCfg_Instances[TimerCfg_Idx].TimerIntPollMode << TBTOIM);
    if (INTERRUPT_MODE ==TimerCfg_Instances[TimerCfg_Idx].TimerIntPollMode)
    {
      Timer_Set_ISR_CallBack(TimerCfg_Instances[TimerCfg_Idx].Timer_Callback,TimerCfg_Instances[TimerCfg_Idx].TimerNum,TimerCfg_Instances[TimerCfg_Idx].TimerId);
      Timer_Int_Priority_Set(TimerCfg_Instances[TimerCfg_Idx].TimerNum,TimerCfg_Instances[TimerCfg_Idx].TimerId, TimerCfg_Instances[TimerCfg_Idx].TimerIntPriority);
    }
    SET_BIT(Timer_Ptr->GPTMCTL ,  TBEN);
  }
  return E_OK;
}

/************************************************************************************
* Service Name: Timer_Polling
* Sync/Async: Synchronous
* Reentrancy: Non Reentrant for the same timer
* Parameters (in): Func_Ptr - Pointer to the Function Called by the ISR
TimerNum - Number of the Timer
TimerId - Id of the Timer 
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description:  Function to Poll on a timer.
************************************************************************************/
void Timer_Polling (uint8 TimerCfg_Idx)
{
  TimerRegisters_Type* Timer_Ptr;
  switch (TimerCfg_Instances[TimerCfg_Idx].TimerNum)
  {
  case TIMER_0 :
    Timer_Ptr = TIMER0_BASE;
    if (TIMER_A == TimerCfg_Instances[TimerCfg_Idx].TimerId)
    {
      while ( BIT_IS_CLEAR(Timer_Ptr->GPTMRIS , TATORIS) );
      SET_BIT (Timer_Ptr->GPTMICR , TATOCINT) ; // Clear Interrupt
    }
    else
    {
      while ( BIT_IS_CLEAR(Timer_Ptr->GPTMRIS , TBTORIS) );
      SET_BIT (Timer_Ptr->GPTMICR , TBTOCINT) ; // Clear Interrupt
    }
    break;
    
  case TIMER_1 :
    Timer_Ptr = TIMER1_BASE;
    if (TIMER_A == TimerCfg_Instances[TimerCfg_Idx].TimerId)
    {
      while ( BIT_IS_CLEAR(Timer_Ptr->GPTMRIS , TATORIS) );
      SET_BIT (Timer_Ptr->GPTMICR , TATOCINT) ; // Clear Interrupt
    }
    else
    {
      while ( BIT_IS_CLEAR(Timer_Ptr->GPTMRIS , TBTORIS) );
      SET_BIT (Timer_Ptr->GPTMICR , TBTOCINT) ; // Clear Interrupt
    }
    break;
    
  case TIMER_2 :
    Timer_Ptr = TIMER2_BASE;
    if (TIMER_A == TimerCfg_Instances[TimerCfg_Idx].TimerId)
    {
      while ( BIT_IS_CLEAR(Timer_Ptr->GPTMRIS , TATORIS) );
      SET_BIT (Timer_Ptr->GPTMICR , TATOCINT) ; // Clear Interrupt
    }
    else
    {
      while ( BIT_IS_CLEAR(Timer_Ptr->GPTMRIS , TBTORIS) );
      SET_BIT (Timer_Ptr->GPTMICR , TBTOCINT) ; // Clear Interrupt
    }
    break;
    
  case TIMER_3 :
    Timer_Ptr = TIMER3_BASE;
    if (TIMER_A == TimerCfg_Instances[TimerCfg_Idx].TimerId)
    {
      while ( BIT_IS_CLEAR(Timer_Ptr->GPTMRIS , TATORIS) );
      SET_BIT (Timer_Ptr->GPTMICR , TATOCINT) ; // Clear Interrupt
    }
    else
    {
      while ( BIT_IS_CLEAR(Timer_Ptr->GPTMRIS , TBTORIS) );
      SET_BIT (Timer_Ptr->GPTMICR , TBTOCINT) ; // Clear Interrupt
    }
    break;
    
  case TIMER_4 :
    Timer_Ptr = TIMER4_BASE;
    if (TIMER_A == TimerCfg_Instances[TimerCfg_Idx].TimerId)
    {
      while ( BIT_IS_CLEAR(Timer_Ptr->GPTMRIS , TATORIS) );
      SET_BIT (Timer_Ptr->GPTMICR , TATOCINT) ; // Clear Interrupt
    }
    else
    {
      while ( BIT_IS_CLEAR(Timer_Ptr->GPTMRIS , TBTORIS) );
      SET_BIT (Timer_Ptr->GPTMICR , TBTOCINT) ; // Clear Interrupt
    }
    break;
    
  case TIMER_5 :
    Timer_Ptr = TIMER5_BASE;
    if (TIMER_A == TimerCfg_Instances[TimerCfg_Idx].TimerId)
    {
      while ( BIT_IS_CLEAR(Timer_Ptr->GPTMRIS , TATORIS) );
      SET_BIT (Timer_Ptr->GPTMICR , TATOCINT) ; // Clear Interrupt
    }
    else
    {
      while ( BIT_IS_CLEAR(Timer_Ptr->GPTMRIS , TBTORIS) );
      SET_BIT (Timer_Ptr->GPTMICR , TBTOCINT) ; // Clear Interrupt
    }
    break;
    
  default:
    ;
  }
}
/************************************************************************************
* Service Name: Timer_DeInit
* Sync/Async: Synchronous
* Reentrancy: Non Reentrant for the same timer
* Parameters (in): TimerNum - Number of the Timer
TimerId - Id of the Timer 
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description:  Function to DeInitialize teh Timer
************************************************************************************/
void Timer_DeInit (uint8 TimerCfg_Idx)
{
  TimerRegisters_Type* Timer_Ptr;
  
  switch ( TimerCfg_Instances[TimerCfg_Idx].TimerNum)
  {
  case TIMER_0:
    Timer_Ptr = TIMER0_BASE ;
    
    break;
    
  case TIMER_1:
    Timer_Ptr = TIMER1_BASE;
    break;
    
  case TIMER_2:
    Timer_Ptr = TIMER2_BASE;
    
    break;
    
  case TIMER_3:
    Timer_Ptr = TIMER3_BASE;
    break;
    
  case TIMER_4:
    Timer_Ptr = TIMER4_BASE;
    break;
    
  case TIMER_5 :
    Timer_Ptr = TIMER5_BASE;
    break;
    
  default:
    ;
    
  }
  
  
  
  if ( TIMER_A == TimerCfg_Instances[TimerCfg_Idx].TimerId)
  {
    //CLEAR_BIT(SYSCTL_RCGCTIMER_R,TimerNum);
    //while ( BIT_IS_SET(SYSCTL_RCGCTIMER_R,TimerNum) );
    CLEAR_BIT(Timer_Ptr->GPTMCTL ,  TAEN);
    
  }
  else
  {
    //CLEAR_BIT(SYSCTL_RCGCTIMER_R,TimerNum);
    //while ( BIT_IS_SET(SYSCTL_RCGCTIMER_R,TimerNum) );
    CLEAR_BIT(Timer_Ptr->GPTMCTL ,  TBEN);
    
    
  }
}

/*******************************************************************************
*                      Private Functions Definitions                          *
*******************************************************************************/
/************************************************************************************
* Service Name: Timer_Set_ISR_CallBack
* Sync/Async: Synchronous
* Reentrancy: Non Reentrant for the same timer
* Parameters (in): Func_Ptr - Pointer to the Function Called by the ISR
TimerNum - Number of the Timer
TimerId - Id of the Timer 
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description:  Function to Set the Callback function which will be called by the ISR.
************************************************************************************/
void Timer_Set_ISR_CallBack (Ptr_2_Func Func_Ptr , TimerNum_Type TimerNum, TimerId_Type TimerId )
{
  switch (TimerNum)
  {
    
  case TIMER_0 :
    if (TIMER_A == TimerId)
    {
      CallBack_Ptr[TIMER_0_A] = Func_Ptr;
    }
    else
    {
      CallBack_Ptr[TIMER_0_B] = Func_Ptr;
    }
    
    
    break;
    
  case TIMER_1 :
    if (TIMER_A == TimerId)
    {
      CallBack_Ptr[TIMER_1_A] = Func_Ptr;
    }
    else
    {
      CallBack_Ptr[TIMER_1_B] = Func_Ptr;
    }
    
    
    break;
    
  case TIMER_2 :
    if (TIMER_A == TimerId)
    {
      CallBack_Ptr[TIMER_2_A] = Func_Ptr;
    }
    else
    {
      CallBack_Ptr[TIMER_2_B] = Func_Ptr;
    }
    
    
    break;
    
  case TIMER_3 :
    if (TIMER_A == TimerId)
    {
      CallBack_Ptr[TIMER_3_A] = Func_Ptr;
    }
    else
    {
      CallBack_Ptr[TIMER_3_B] = Func_Ptr;
    }
    
    
    break;
    
  case TIMER_4 :
    if (TIMER_A == TimerId)
    {
      CallBack_Ptr[TIMER_4_A] = Func_Ptr;
    }
    else
    {
      CallBack_Ptr[TIMER_4_B] = Func_Ptr;
    }
    
    
    break;
    
  case TIMER_5 :
    if (TIMER_A == TimerId)
    {
      CallBack_Ptr[TIMER_5_A] = Func_Ptr;
    }
    else
    {
      CallBack_Ptr[TIMER_0_B] = Func_Ptr;
    }
    
    break;
    
  default:
    ;
  }
  
}
/************************************************************************************
* Service Name: Timer_Int_Priority_Set
* Sync/Async: Synchronous
* Reentrancy: Non Reentrant for the same timer
* Parameters (in): TimerNum - Number of the Timer
TimerId - Id of the Timer 
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description:  Function to Set the Priority and Enable the Timer Interrupt in the NVIC
************************************************************************************/
void Timer_Int_Priority_Set (TimerNum_Type TimerNum, TimerId_Type TimerId , IntPriority_Type IntPriority )
{
  switch (TimerNum)
  {
    
  case TIMER_0 :
    if (TIMER_A == TimerId)
    {
      SET_BIT(NVIC_EN0_R,TIMER_0_A_INT_NUM);
      NVIC_PRI4_R = (NVIC_PRI4_R & ~(0x07 << 29 )) | (IntPriority << 29); 
    }
    else
    {
      SET_BIT(NVIC_EN0_R,TIMER_0_B_INT_NUM);
      NVIC_PRI5_R = (NVIC_PRI5_R & ~(0x07 << 5 )) | (IntPriority << 5);
    }
    
    
    break;
    
  case TIMER_1 :
    if (TIMER_A == TimerId)
    {
      SET_BIT(NVIC_EN0_R,TIMER_1_A_INT_NUM);
      NVIC_PRI5_R = (NVIC_PRI5_R & ~(0x07 << 13 )) | (IntPriority << 13);
    }
    else
    {
      SET_BIT(NVIC_EN0_R,TIMER_1_B_INT_NUM);
      NVIC_PRI5_R = (NVIC_PRI5_R & ~(0x07 << 21 )) | (IntPriority << 21);
    }
    
    
    break;
    
  case TIMER_2 :
    if (TIMER_A == TimerId)
    {
      SET_BIT(NVIC_EN0_R,TIMER_2_A_INT_NUM);
      NVIC_PRI5_R = (NVIC_PRI5_R & ~(0x07 << 29 )) | (IntPriority << 29);
    }
    else
    {
      SET_BIT(NVIC_EN0_R,TIMER_2_B_INT_NUM);
      NVIC_PRI6_R =  (NVIC_PRI6_R & ~(0x07 << 5 )) | (IntPriority << 5);
    }
    
    
    break;
    
  case TIMER_3 :
    if (TIMER_A == TimerId)
    {
      SET_BIT(NVIC_EN1_R,TIMER_3_A_INT_NUM);
      NVIC_PRI8_R = (NVIC_PRI8_R & ~(0x07 << 29 )) | (IntPriority << 29);
    }
    else
    {
      SET_BIT(NVIC_EN1_R,TIMER_3_B_INT_NUM);
      NVIC_PRI9_R = (NVIC_PRI9_R & ~(0x07 << 5 )) | (IntPriority << 5);
    }
    
    
    break;
    
  case TIMER_4 :
    if (TIMER_A == TimerId)
    {
      SET_BIT(NVIC_EN2_R,TIMER_4_A_INT_NUM);
      NVIC_PRI17_R = (NVIC_PRI17_R & ~(0x07 << 13 )) | (IntPriority << 13);
    }
    else
    {
      SET_BIT(NVIC_EN2_R,TIMER_4_B_INT_NUM);
      NVIC_PRI17_R = (NVIC_PRI17_R & ~(0x07 << 21 )) | (IntPriority << 21);
    }
    
    
    break;
    
  case TIMER_5 :
    if (TIMER_A == TimerId)
    {
      SET_BIT(NVIC_EN2_R,TIMER_5_A_INT_NUM);
      NVIC_PRI23_R = (NVIC_PRI23_R & ~(0x07 << 5 )) | (IntPriority << 5);
    }
    else
    {
      SET_BIT(NVIC_EN2_R,TIMER_4_B_INT_NUM);
      NVIC_PRI23_R = (NVIC_PRI23_R & ~(0x07 << 13 )) | (IntPriority << 13);
    }
    
    break;
    
  default:
    ;
  }
  
}

/*******************************************************************************
*                      Innterrupt Service Routines                             *
*******************************************************************************/
/************************************************************************************
* Service Name: Timer(n)(m)_Handler
* Sync/Async: Synchronous
* Reentrancy: Non Reentrant
* Parameters (in):  None
* Parameters (inout): None
* Parameters (out): None
* Return value:  None
* Description:  Function to be Called Asynchronously when the Timer times out.
Calls thge Callback function already set.
************************************************************************************/



void Timer0A_Handler (void)
{
  if (NULL_PTR != CallBack_Ptr [TIMER_0_A])
  {
    
    CallBack_Ptr [TIMER_0_A]();
    
  }
  SET_BIT (TIMER0_ICR_R , TATOCINT) ; // Clear Interrupt
}

void Timer0B_Handler (void)
{
  if (NULL_PTR != CallBack_Ptr [TIMER_0_B])
  {
    
    CallBack_Ptr [TIMER_0_B]();
    
  }
  SET_BIT (TIMER0_ICR_R , TBTOCINT) ; // Clear Interrupt
}

void Timer1A_Handler (void)
{
  
  if (NULL_PTR != CallBack_Ptr [TIMER_1_A])
  {
    
    CallBack_Ptr [TIMER_1_A]();
    
  }
  SET_BIT (TIMER1_ICR_R, TATOCINT) ; // CLear Interrupt
}

void Timer1B_Handler (void)
{
  if (NULL_PTR != CallBack_Ptr [TIMER_1_B])
  {
    
    CallBack_Ptr [TIMER_1_B]();
    
  }
  SET_BIT (TIMER1_ICR_R, TBTOCINT) ; // Clear Interrupt
}

void Timer2A_Handler (void)
{
  if (NULL_PTR != CallBack_Ptr [TIMER_2_A])
  {
    
    CallBack_Ptr [TIMER_2_A]();
    
  }
  SET_BIT (TIMER2_ICR_R, TATOCINT) ; // CLear Interrupt
  
}

void Timer2B_Handler (void)
{
  if (NULL_PTR != CallBack_Ptr [TIMER_2_B])
  {
    
    CallBack_Ptr [TIMER_2_B]();
    
  }
  SET_BIT (TIMER2_ICR_R, TBTOCINT) ; // CLear Interrupt
}

void Timer3A_Handler (void)
{
  if (NULL_PTR != CallBack_Ptr [TIMER_3_A])
  {
    
    CallBack_Ptr [TIMER_3_A]();
    
  }
  SET_BIT (TIMER3_ICR_R, TATOCINT) ; // CLear Interrupt
  
}

void Timer3B_Handler (void)
{
  if (NULL_PTR != CallBack_Ptr [TIMER_3_B])
  {
    
    CallBack_Ptr [TIMER_3_B]();
    
  }
  SET_BIT (TIMER3_ICR_R, TBTOCINT) ; // CLear Interrupt
}

void Timer4A_Handler (void)
{
  
  if (NULL_PTR != CallBack_Ptr [TIMER_4_A])
  {
    
    CallBack_Ptr [TIMER_4_A]();
    
  }
  SET_BIT (TIMER4_ICR_R , TATOCINT) ; // CLear Interrupt
}

void Timer4B_Handler (void)
{
  if (NULL_PTR != CallBack_Ptr [TIMER_4_B])
  {
    
    CallBack_Ptr [TIMER_4_B]();
    
  }
  SET_BIT (TIMER4_ICR_R, TBTOCINT) ; // CLear Interrupt
}

void Timer5A_Handler (void)
{
  
  if (NULL_PTR != CallBack_Ptr [TIMER_5_A])
  {
    
    CallBack_Ptr [TIMER_5_A]();
    
  }
  SET_BIT (TIMER5_ICR_R , TATOCINT) ; // CLear Interrupt
}

void Timer5B_Handler (void)
{
  if (NULL_PTR != CallBack_Ptr [TIMER_5_B])
  {
    
    CallBack_Ptr [TIMER_5_B]();
    
  }
  SET_BIT (TIMER5_ICR_R, TBTOCINT) ; // CLear Interrupt
}















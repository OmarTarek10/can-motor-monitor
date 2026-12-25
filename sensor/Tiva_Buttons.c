/******************************************************************************
*
* Module: Tiva_Buttons
*
* File Name: Tiva_Buttons.c
*
* Description:  Buttons file for TM4C123GH6PM Microcontroller - Buttons Driver
*
* Author: Ahmed Ehab El Gowely
******************************************************************************/

#include "Tiva_Buttons.h"
#include "Timers.h"
#include "Dio.h"

/*******************************************************************************
*                       Global Variables                                    *
*******************************************************************************/
Button_Type_Debounce_Type Button_DB_Control[BUTTONS_SIZE] = 
{
  {
    .db_state = DB_STATE_IDLE,
    .button_state = UNPRESSED,
    .last_state = UNPRESSED
  },
  {
    .db_state = DB_STATE_IDLE,
    .button_state = UNPRESSED,
    .last_state = UNPRESSED
  },
};  

boolean Timer_Flag[BUTTONS_SIZE] = {FALSE,FALSE};
uint8 Debounce_Flag[BUTTONS_SIZE] = {DEBOUNCE_IN_ACTIVE , DEBOUNCE_IN_ACTIVE};
Button_Level_Type Prev_Button_Level[BUTTONS_SIZE] = {UNPRESSED , UNPRESSED};
/*******************************************************************************
*                              Function Definitions                            *
*******************************************************************************/

Button_Level_Type Read_Button(Button_ID_Type Button_Id)
{
  Button_Level_Type Return_Level = UNPRESSED;
  Button_Level_Type Current_Button_Level = UNPRESSED;
  Dio_ChannelType Button_Channel_Id;
  uint8  Button_Timer_Idx;
  if (Button_Id == BUTTON_1_ID)
  {
    Button_Channel_Id = DIO_CHANNEL_ID_4;
    Button_Timer_Idx = TIMER_CFG_0_ID;
  }
  else if (Button_Id == BUTTON_2_ID)
  {
    Button_Channel_Id = DIO_CHANNEL_ID_0;
    Button_Timer_Idx = TIMER_CFG_1_ID;
  }
  else
  {
    return BUTTON_ERROR;
  }
  
  Current_Button_Level = Dio_ReadChannel(Button_Channel_Id);
  
  if (Current_Button_Level != Prev_Button_Level[Button_Id])
  {
    if(Debounce_Flag[Button_Id] == DEBOUNCE_IN_ACTIVE)
    {
      Timer_Init(Button_Timer_Idx);
      Debounce_Flag[Button_Id] = DEBOUNCE_ACTIVE;
      Return_Level = Prev_Button_Level[Button_Id];
    }
    else if(Debounce_Flag[Button_Id] == DEBOUNCE_ACTIVE && Timer_Flag[Button_Id] == FALSE)
    {
      Return_Level = BUTTON_DB_STATE;
    }
    else if (Debounce_Flag[Button_Id] == DEBOUNCE_ACTIVE && Timer_Flag[Button_Id] == TRUE)
    {
      Debounce_Flag[Button_Id] = DEBOUNCE_IN_ACTIVE;
      Timer_Flag[BUTTON_1_ID] = FALSE;
      Prev_Button_Level[Button_Id] = Current_Button_Level;
      return Current_Button_Level;
    }
  }
  else
  {
    Return_Level = Current_Button_Level;
  }
  return Return_Level;
}

/*******************************************************************************
*                              Callback Function Definitions                    *
*******************************************************************************/

void Button_1_Clbk(void)
{
  Timer_Flag[BUTTON_1_ID] = TRUE;
}

void Button_2_Clbk(void)
{
  Timer_Flag[BUTTON_2_ID] = TRUE;
}
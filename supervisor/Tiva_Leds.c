/******************************************************************************
*
* Module: Tiva_Leds
*
* File Name: Tiva_Leds.c
*
* Description:  Source file for TM4C123GH6PM Microcontroller - Leds Driver
*
* Author: Ahmed Ehab El Gowely
******************************************************************************/

#include "Tiva_Leds.h"
#include "Dio.h"

/*******************************************************************************
*                              Function Definitions                            *
*******************************************************************************/


/************************************************************************************
* Service Name: Write_Led
* Sync/Async: Synchronous
* Reentrancy: Non Reentrant
* Parameters (in):  Led_Id - Id of the Led
Led_level - Level of the Led
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description:  Function to Write on Led
************************************************************************************/

void Write_Led(Led_ID_Type Led_Id , Led_Level_Type Led_level)
{
  if (Led_Id == RED_LED_ID)
  {
    Dio_WriteChannel (DIO_CHANNEL_ID_1 , Led_level);
  }
  else if (Led_Id == GREEN_LED_ID)
  {
    Dio_WriteChannel (DIO_CHANNEL_ID_3 , Led_level);
  }
  else if (Led_Id == BLUE_LED_ID)
  {
    Dio_WriteChannel (DIO_CHANNEL_ID_2 , Led_level);
  }
  else
  {
  }
}
/************************************************************************************
* Service Name: Toggle_Led
* Sync/Async: Synchronous
* Reentrancy: Non Reentrant
* Parameters (in):  Led_Id - Id of the Led
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description:  Function to Toggle a Led
************************************************************************************/

void Toggle_Led(Led_ID_Type Led_Id)
{
  if (Led_Id == RED_LED_ID)
  {
    Dio_FlipChannel(DIO_CHANNEL_ID_1);
  }
  else if (Led_Id == GREEN_LED_ID)
  {
    Dio_FlipChannel (DIO_CHANNEL_ID_3);
  }
  else if (Led_Id == BLUE_LED_ID)
  {
    Dio_FlipChannel (DIO_CHANNEL_ID_2);
  }
  else
  {
  }
}
/************************************************************************************
* Service Name: Write_All_Leds
* Sync/Async: Synchronous
* Reentrancy: Non Reentrant
* Parameters (in):  Command - Command for the Leds
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description:  Function to Write on all leds
************************************************************************************/
void Write_All_Leds(Led_Group_Command_Type Command)
{
  Dio_WriteChannelGroup( (DIO_CONF_DIO_CHANNEL_GROUP_0) ,Command);
}
/******************************************************************************
*
* Module: Tiva_Leds
*
* File Name: Tiva_Leds.h
*
* Description:  Header file for TM4C123GH6PM Microcontroller - Leds Driver
*
* Author: Ahmed Ehab El Gowely
******************************************************************************/
#ifndef TIVA_LEDS_H
#define TIVA_LEDS_H

#include "Std_Types.h"

/*******************************************************************************
*                              Module Definitions                              *
*******************************************************************************/
#define RED_LED_ID               (1U)
#define BLUE_LED_ID              (2U)
#define GREEN_LED_ID             (3U)

#define LED_GROUP                (DIO_CONF_DIO_CHANNEL_GROUP_0)             

#define WHITE_COMMAND 	        (0x07)
#define RED_COMMAND 	        (0x01)
#define GREEN_COMMAND	        (0x04)
#define BLUE_COMMAND	        (0x02)
#define ALL_OFF_COMMAND         (0x00)

#define YELLOW_COMMAND          (0x05)
#define MAGENTA_COMMAND         (0x03)
#define CYAN_COMMAND            (0x06)
/*******************************************************************************
*                              Module Data Types                              *
*******************************************************************************/
typedef uint8 Led_ID_Type;

typedef uint8 Led_Level_Type;

typedef uint8 Led_Group_Command_Type;

/*******************************************************************************
*                               Function Prototypes                            *
*******************************************************************************/
void Write_Led(Led_ID_Type Led_Id , Led_Level_Type Led_level);

void Toggle_Led(Led_ID_Type Led_Id);

void Write_All_Leds(Led_Group_Command_Type Command);
#endif
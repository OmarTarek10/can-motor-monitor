/******************************************************************************
*
* Module: Tiva_Buttons
*
* File Name: Tiva_Buttons.h
*
* Description:  Header file for TM4C123GH6PM Microcontroller - Buttons Driver
*
* Author: Ahmed Ehab El Gowely
******************************************************************************/
#ifndef TIVA_BUTTONS_H
#define TIVA_BUTTONS_H

#include "Std_Types.h"

/*******************************************************************************
*                              Module Definitions                              *
*******************************************************************************/
#define BUTTON_ERROR    (0xF7)
#define BUTTON_DB_STATE (0x7F)

#define PRESSED         ((Button_Level_Type)STD_LOW)
#define UNPRESSED       ((Button_Level_Type)STD_HIGH)

#define BUTTONS_SIZE    (2U)

#define BUTTON_1_ID     ((Button_ID_Type)0U)
#define BUTTON_2_ID     ((Button_ID_Type)1U)

#define DEBOUNCE_IN_ACTIVE      (0U)
#define DEBOUNCE_ACTIVE         (1U)
/*******************************************************************************
*                              Module Data Types                              *
*******************************************************************************/
typedef uint8 Button_ID_Type;

typedef uint8 Button_Level_Type;

typedef enum {
    DB_STATE_IDLE,
    DB_STATE_PRE_DEBOUNCE,
    DB_STATE_POST_DEBOUNCE
} Debounce_State_Type;

typedef struct {
    Debounce_State_Type db_state;
    Button_Level_Type button_state;
    Button_Level_Type last_state;
} Button_Type_Debounce_Type;
/*******************************************************************************
*                               Function Prototypes                            *
*******************************************************************************/
Button_Level_Type Read_Button(Button_ID_Type Button_Id);

#endif

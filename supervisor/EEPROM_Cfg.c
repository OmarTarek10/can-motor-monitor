/******************************************************************************
*
* Module: EEPROM
*
* File Name: EEPROM_Cfg.c
*
* Description:  Source file for TM4C123GH6PM Microcontroller - EEPROM Driver Configurations
*
* Author: Team 3
******************************************************************************/

#include "EEPROM_Cfg.h"


EEPROM_Cfg_Type EEPROM_Config[NUMBER_OF_CFG_BLOCKS] = 
{
  {
    .Block_Num = 0,
    .Protection_Level = HALF_PROTECTION,
    .Pass_Size = SINGLE_WORD_PASS,
    .Pass ={0x6969 , 0 , 0},
    .Is_Interrupt_Mode = FALSE
  },
  
  {
    .Block_Num = 1,
    .Protection_Level = FULL_PROTETCTION,
    .Pass_Size = DOUBLE_WORD_PASS,
    .Pass ={0xF1F1 , 0x2F2F , 0},
    .Is_Interrupt_Mode = FALSE
  },
  
  {
    .Block_Num = 2,
    .Protection_Level = FULL_PROTETCTION,
    .Pass_Size = TRIPLE_WORD_PASS,
    .Pass ={0xF3F3 , 0x4F4F , 0xF5F5},
    .Is_Interrupt_Mode = FALSE
  },
};
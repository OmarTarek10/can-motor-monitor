/******************************************************************************
*
* Module: EEPROM
*
* File Name: EEPROM_Cfg.h
*
* Description:  Header file for TM4C123GH6PM Microcontroller - EEPROM Driver Configurations
*
* Author: Team 3
******************************************************************************/

#ifndef EEPROM_CFG_H_
#define EEPROM_CFG_H_

#include "EEPROM.h"

#define NUMBER_OF_CFG_BLOCKS        (3U)

#define EEPROM_MAIN_BLOCK_0_ID                  (0U)
#define EEPROM_BLOCK_1_ID                       (1U)
#define EEPROM_BLOCK_2_ID                       (2U)

typedef struct
{
  EEPROM_Block_Type  Block_Num;
  EEPROM_Protection_Type Protection_Level;
  EEPROM_Password_Size_Type Pass_Size;
  EEPROM_Word_Type Pass[EEPROM_PASS_MAX_WORDS];
  boolean Is_Interrupt_Mode;
  
}EEPROM_Cfg_Type;

extern EEPROM_Cfg_Type EEPROM_Config[NUMBER_OF_CFG_BLOCKS];
#endif
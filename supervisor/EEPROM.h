/******************************************************************************
*
* Module: EEPROM
*
* File Name: EEPROM.h
*
* Description:  Header file for TM4C123GH6PM Microcontroller - EEPROM Driver
*
* Author: Team 3
******************************************************************************/

#ifndef EEPROM_H_
#define EEPROM_H_

#include "Std_Types.h"
/*******************************************************************************
*                              Module Definitions                              *
*******************************************************************************/
#define EEPROM_MAIN_BLOCK_0_ID                  (0U)
#define EEPROM_BLOCK_1_ID                       (1U)
#define EEPROM_BLOCK_2_ID                       (2U)

#define START_ADDRESS   (0x000U)
//#define END_ADDRESS     (0x20U)
#define END_ADDRESS     (2047U)

#define EEPROM_PASS_MAX_WORDS   (3U)

/* EEPROM Size Information (EESIZE) */
#define WORDCNT         (0U)
#define BLKCNT          (16U)
/* EEPROM Run Mode Clock Gating Control (RCGCEEPROM) */
/* EEPROM Software Reset (SREEPROM) */
/* EEPROM Peripheral Ready (PREEPROM) */
#define EEPROM_ID       (0U)
/* EEPROM Done Status (EEDONE) */
#define EEPROM_WORKING  (0U)
/* EEPROM Support Control and Status (EESUPP) */
#define ERETRY          (2U)
#define PRETRY          (3U)

/*  EEPROM Protection (EEPROT) */
#define ACC             (3U)
#define PROT            (0U)
/*******************************************************************************
*                              Module Data Types                              *
*******************************************************************************/
typedef uint16 EEPROM_ADDRESS_Type;
typedef uint8 EEPROM_Data_Type;

typedef uint32 EEPROM_Word_Type;
typedef uint16 EEPROM_Offset_Type;
typedef uint8 EEPROM_Block_Type;

typedef enum {
  /*This setting is the default. If there is no password, the block is
  not protected and is readable and writable.
  If there is a password, the block is readable, but only writable
  when unlocked.*/
  HALF_PROTECTION ,
  /*f there is a password, the block is readable or writable only
when unlocked.
This value has no meaning when there is no password.*/
  FULL_PROTETCTION  ,
  /*If there is no password, the block is readable, not writable.
If there is a password, the block is readable only when unlocked,
but is not writable under any conditions.*/
  READ_ONLY
}EEPROM_Protection_Type;

typedef enum {
  NO_PASSWORD, SINGLE_WORD_PASS , DOUBLE_WORD_PASS  , TRIPLE_WORD_PASS
}EEPROM_Password_Size_Type;

/*******************************************************************************
*                      Function Prototypes                                    *
*******************************************************************************/
/************************************************************************************
* Servic NO_PASSWORD, e Name: EEPROM_Init
* Sync/Async: Synchronous
* Reentrancy: Non-Reentrant
* Parameters (in):  None
* Parameters (inout): None
* Parameters (out): None
* Return value:  Std_ReturnType - E_OK: Success
E_NOT_OK: Initialization Failed
* Description:  Function to Initialize the EEPROM.
************************************************************************************/
Std_ReturnType EEPROM_Init(void);

/************************************************************************************
* Service Name: EEPROM_ReadWord
* Sync/Async: Synchronous
* Reentrancy: Non-Reentrant
* Parameters (in): EEPROM_Cfg_Idx - the idx of the configured block 
*                  offset - The offset of the word in the block 
* Parameters (inout): None
* Parameters (out): read_word - pointer to the data read from the eeprom
* Return value:  Std_ReturnType - E_OK: Success
E_NOT_OK: Failed
* Description:  Function to read a word from a block in the EEPROM.
************************************************************************************/
Std_ReturnType EEPROM_ReadWord( uint8 EEPROM_Cfg_Idx,EEPROM_Offset_Type offset , EEPROM_Word_Type* read_word );

/************************************************************************************
* Service Name: EEPROM_WriteWord
* Sync/Async: Synchronous
* Reentrancy: Non-Reentrant
* Parameters (in): EEPROM_Cfg_Idx - the idx of the configured block 
*                  offset - The offset of the word in the block
*                  read_word -  the data written to the eeprom
* Parameters (inout): None
* Parameters (out): None
* Return value:  Std_ReturnType - E_OK: Success
E_NOT_OK: Failed
* Description:  Function to write a word in a block in the EEPROM.
************************************************************************************/
Std_ReturnType EEPROM_WriteWord( uint8 EEPROM_Cfg_Idx,EEPROM_Offset_Type offset , EEPROM_Word_Type write_word );

/************************************************************************************
* Service Name: EEPROM_Read_Memory
* Sync/Async: Synchronous
* Reentrancy: Non-Reentrant
* Parameters (in):  EEPROM_Address - the address of the data
*                  EEPROM_Size -  the size of the data read
* Parameters (inout): None
* Parameters (out): read_word - pointer to the data read from the eeprom
* Return value:  Std_ReturnType - E_OK: Success
                                  E_NOT_OK: Failed
* Description:  Function to read data from the EEPROM.
************************************************************************************/
Std_ReturnType EEPROM_Read_Memory( EEPROM_ADDRESS_Type EEPROM_Address, EEPROM_Data_Type* read_word , uint16 EEPROM_Size );

/************************************************************************************
* Service Name: EEPROM_Write_Memory
* Sync/Async: Synchronous
* Reentrancy: Non-Reentrant
* Parameters (in): EEPROM_Address - the address of the data
*                  write_byte - the data written to the eeprom
*                  EEPROM_Size -  the size of the data written
* Parameters (inout): None
* Parameters (out): None
* Return value:  Std_ReturnType - E_OK: Success
                                  E_NOT_OK: Failed
* Description:  Function to write data in the EEPROM.
************************************************************************************/
Std_ReturnType EEPROM_Write_Memory( EEPROM_ADDRESS_Type EEPROM_Address, const EEPROM_Data_Type* write_byte , uint16 EEPROM_Size );

/*******************************************************************************
*                      Private Functions Prototypes                          *
*******************************************************************************/


/*******************************************************************************
*                      Innterrupt Service Routines                          *
*******************************************************************************/

#endif
/******************************************************************************
*
* Module: EEPROM
*
* File Name: EEPROM.c
*
* Description:  Source file for TM4C123GH6PM Microcontroller - EEPROM Driver
*
* Author: Team 3
******************************************************************************/

#include "EEPROM.h"
#include "Common_Macros.h"
#include "tivac_regs.h"
#include "EEPROM_Cfg.h"

/*******************************************************************************
*                              Global Variables                                *
*******************************************************************************/
EEPROM_Block_Type Max_Block_Size = 0;
EEPROM_Offset_Type Max_Offset_Size = 0;
/*******************************************************************************
*                              Function Definitions                            *
*******************************************************************************/
/************************************************************************************
* Service Name: EEPROM_Init
* Sync/Async: Synchronous
* Reentrancy: Non-Reentrant
* Parameters (in):  None
* Parameters (inout): None
* Parameters (out): None
* Return value:  Std_ReturnType - E_OK: Success
E_NOT_OK: Initialization Failed
* Description:  Function to Initialize the EEPROM.
************************************************************************************/
Std_ReturnType EEPROM_Init(void)
{
  Std_ReturnType value = E_NOT_OK;
  SET_BIT(SYSCTL_RCGCEEPROM_R, EEPROM_ID);
  while(BIT_IS_CLEAR(SYSCTL_RCGCEEPROM_R, EEPROM_ID));
  
  
  while(BIT_IS_SET(EEPROM_EEDONE_R, EEPROM_WORKING));
  
  if ( BIT_IS_SET(EEPROM_EESUPP_R , PRETRY) || BIT_IS_SET(EEPROM_EESUPP_R , ERETRY) )
  {
    value = E_NOT_OK;
    return value;
  }
  else
  {
    /*Reset EEPROM MODULE ???*/
    SET_BIT(SYSCTL_SREEPROM_R , EEPROM_ID);
    CLEAR_BIT(SYSCTL_SREEPROM_R , EEPROM_ID);
    while ( BIT_IS_CLEAR(SYSCTL_PREEPROM_R ,EEPROM_ID ) );
    /*Reset EEPROM MODULE ???*/
    
    while(BIT_IS_SET(EEPROM_EEDONE_R, EEPROM_WORKING));
    
    if ( BIT_IS_SET(EEPROM_EESUPP_R , PRETRY) || BIT_IS_SET(EEPROM_EESUPP_R , ERETRY) )
    {
      value = E_NOT_OK;
      return value;
    }
    else
    {
      Max_Block_Size = (EEPROM_EESIZE_R & (EEPROM_EESIZE_BLKCNT_M)) >> BLKCNT;
      Max_Offset_Size = ((EEPROM_EESIZE_R & (EEPROM_EESIZE_WORDCNT_M)) >> WORDCNT) / Max_Block_Size;
      
      /*Password protection*/
      /*To allow user outside prievelaged mode to use it*/
      CLEAR_BIT(EEPROM_EEPROT_R , ACC);
      
      for(uint8 i = 0 ; i <NUMBER_OF_CFG_BLOCKS ; i++)
      {
        EEPROM_EEBLOCK_R = EEPROM_Config[i].Block_Num;
        EEPROM_EEPROT_R = (EEPROM_EEPROT_R & (~EEPROM_EEPROT_PROT_M)) | (EEPROM_Config[i].Protection_Level);
        EEPROM_EEINT_R = EEPROM_Config[i].Is_Interrupt_Mode;
        if (EEPROM_Config[i].Pass_Size == TRIPLE_WORD_PASS)
        {
          EEPROM_EEPASS0_R = EEPROM_Config[i].Pass[0];
          EEPROM_EEPASS1_R = EEPROM_Config[i].Pass[1];
          EEPROM_EEPASS2_R = EEPROM_Config[i].Pass[2]; 
        }
        else if (EEPROM_Config[i].Pass_Size == DOUBLE_WORD_PASS)
        {
          EEPROM_EEPASS0_R = EEPROM_Config[i].Pass[0];
          EEPROM_EEPASS1_R = EEPROM_Config[i].Pass[1];
        }
        else if (EEPROM_Config[i].Pass_Size == SINGLE_WORD_PASS)
        {
          EEPROM_EEPASS0_R = EEPROM_Config[i].Pass[0];
        }
        else
        {
        }
        if (EEPROM_Config[i].Block_Num == 0)
        {
        }
        else
        {
          EEPROM_EEUNLOCK_R = EEPROM_EEUNLOCK_UNLOCK_M;
        }
      }
      value = E_OK;
    }
  }
  return value;
}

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
Std_ReturnType EEPROM_ReadWord( uint8 EEPROM_Cfg_Idx,EEPROM_Offset_Type offset , EEPROM_Word_Type* read_word )
{
  Std_ReturnType value = E_NOT_OK;
  uint8 Current_Pass_Size = 0;
  if (NULL_PTR == read_word)
  {
    return value;
  }
  if ( offset >= Max_Offset_Size)
  {
    return value;
  }
  EEPROM_EEBLOCK_R = EEPROM_Config[EEPROM_Cfg_Idx].Block_Num;
  Current_Pass_Size = EEPROM_Config[EEPROM_Cfg_Idx].Pass_Size ;
  for(uint8 i = 1 ; i <= Current_Pass_Size ; i++)
  {
    EEPROM_EEUNLOCK_R = EEPROM_Config[EEPROM_Cfg_Idx].Pass[Current_Pass_Size-i];
  }
  EEPROM_EEOFFSET_R = offset;
  
  *read_word = EEPROM_EERDWR_R;
  if (EEPROM_Config[EEPROM_Cfg_Idx].Block_Num == 0)
  {
  }
  else
  {
    EEPROM_EEUNLOCK_R = EEPROM_EEUNLOCK_UNLOCK_M;
  }
  
  
  return value;
}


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
Std_ReturnType EEPROM_WriteWord( uint8 EEPROM_Cfg_Idx,EEPROM_Offset_Type offset , EEPROM_Word_Type write_word )
{
  Std_ReturnType value = E_NOT_OK;
  uint8 Current_Pass_Size = 0;
  if ( offset >= Max_Offset_Size)
  {
    return value;
  }
  
  EEPROM_EEBLOCK_R = EEPROM_Config[EEPROM_Cfg_Idx].Block_Num;
  Current_Pass_Size = EEPROM_Config[EEPROM_Cfg_Idx].Pass_Size ;
  for(uint8 i = 1 ; i <= Current_Pass_Size ; i++)
  {
    EEPROM_EEUNLOCK_R = EEPROM_Config[EEPROM_Cfg_Idx].Pass[Current_Pass_Size-i];
  }
  EEPROM_EEOFFSET_R = offset;
  
  EEPROM_EERDWR_R = write_word;
  while(BIT_IS_SET(EEPROM_EEDONE_R, EEPROM_WORKING));
  
  if (EEPROM_EEDONE_R == 0)
  {
    value = E_OK;
  }
  else
  {
    value = E_NOT_OK;
  }
  
  if (EEPROM_Config[EEPROM_Cfg_Idx].Block_Num == 0)
  {
  }
  else
  {
    EEPROM_EEUNLOCK_R = EEPROM_EEUNLOCK_UNLOCK_M;
  }
  
  
  
  return value;
}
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
Std_ReturnType EEPROM_Read_Memory( EEPROM_ADDRESS_Type EEPROM_Address, EEPROM_Data_Type* read_byte , uint16 EEPROM_Size )
{
  if (EEPROM_Address > END_ADDRESS || EEPROM_Address > END_ADDRESS+EEPROM_Size)
  {
    return E_NOT_OK;
  }
  if(read_byte == NULL_PTR)
  {
    return E_NOT_OK;
  }
  
  EEPROM_Block_Type Block = EEPROM_Address/64;
  EEPROM_Offset_Type Offset= (EEPROM_Address/4)-(16*Block);
  uint8 Byte_Offset = EEPROM_Address % 4;
  for (uint16 i = 0 ; i < EEPROM_Size ; i++ )
  {
    if (Byte_Offset == 4)
    {
      Offset++;
      Byte_Offset = 0;
    }
    
    if (Offset == 16)
    {
      Block++;
      Offset = 0;
    }
    EEPROM_EEBLOCK_R = Block ;
    EEPROM_EEOFFSET_R = Offset;
    if (Byte_Offset == 0 && (EEPROM_Size - i) >= 4)
    {
      *(EEPROM_Word_Type*)(read_byte+i) = EEPROM_EERDWR_R;
      //*(EEPROM_Word_Type*)((uint8*)read_byte+i) = EEPROM_EERDWR_R;
      Offset++;
      i = i+3;
    }
    else
    {
      read_byte[i] = (0xFFFF) & (EEPROM_EERDWR_R >> (Byte_Offset*8)) ;
      Byte_Offset++;
    }
  }
  
  return E_OK;
}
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
Std_ReturnType EEPROM_Write_Memory( EEPROM_ADDRESS_Type EEPROM_Address, const EEPROM_Data_Type* write_byte , uint16 EEPROM_Size )
{
  uint8 Current_Pass_Size = 0;
  if (EEPROM_Address > END_ADDRESS || EEPROM_Address > END_ADDRESS+EEPROM_Size)
  {
    return E_NOT_OK;
  }
  if(write_byte == NULL_PTR)
  {
    return E_NOT_OK;
  }
  EEPROM_Block_Type Block = EEPROM_Address/64;
  EEPROM_Offset_Type Offset= (EEPROM_Address/4)-(16*Block);
  uint8 Byte_Offset = EEPROM_Address % 4;
  
  EEPROM_EEBLOCK_R = Block ;
  Current_Pass_Size = EEPROM_Config[EEPROM_MAIN_BLOCK_0_ID].Pass_Size ;
    for(uint8 i = 1 ; i <= Current_Pass_Size ; i++)
  {
    EEPROM_EEUNLOCK_R = EEPROM_Config[EEPROM_MAIN_BLOCK_0_ID].Pass[Current_Pass_Size-i];
  }
  
  for (uint16 i = 0 ; i < EEPROM_Size ; i++)
  {
    if (Byte_Offset == 4)
    {
      Offset++;
      Byte_Offset = 0;
    }
    
    if (Offset == 16)
    {
      Block++;
      Offset = 0;
    }
    
    //EEPROM_EEBLOCK_R = Block ;
    EEPROM_EEOFFSET_R = Offset;
    if (Byte_Offset == 0 && (EEPROM_Size - i) >= 4)
    {
      EEPROM_EERDWR_R = *(EEPROM_Word_Type*)(write_byte+i);
      while(BIT_IS_SET(EEPROM_EEDONE_R, EEPROM_WORKING));
      if (EEPROM_EEDONE_R == 0)
      {
      }
      else
      {
        return E_NOT_OK;
      }
      Offset++;
      i = i+3;
    }
    else
    {
      EEPROM_EERDWR_R = (EEPROM_EERDWR_R & ~(0xFFFF<<(Byte_Offset*8))) | write_byte[i]<<(Byte_Offset*8);
      while(BIT_IS_SET(EEPROM_EEDONE_R, EEPROM_WORKING));
      if (EEPROM_EEDONE_R == 0)
      {
      }
      else
      {
        return E_NOT_OK;
      }
      Byte_Offset++;
    }
    if (EEPROM_Config[EEPROM_MAIN_BLOCK_0_ID].Block_Num == 0)
    {
    }
    else
    {
      EEPROM_EEUNLOCK_R = EEPROM_EEUNLOCK_UNLOCK_M;
    }
  }
  return E_OK;
}

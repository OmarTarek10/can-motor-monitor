/******************************************************************************
*
* Module: Dio
*
* File Name: Dio.c
*
* Description: Source file for TM4C123GH6PM Microcontroller - Dio Driver
*
* Author: Ahmed Ehab El Gowely
******************************************************************************/

#include "Dio.h"
#include "Dio_Regs.h"
#include "Dio_LCfg.h"
#include "Common_Macros.h"

#if (DIO_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
/* AUTOSAR checking between Dio and Det Modules */

/*#if ((DET_AR_MAJOR_VERSION != STD_TYPES_AR_RELEASE_MAJOR_VERSION)\
|| (DET_AR_MINOR_VERSION != STD_TYPES_AR_RELEASE_MINOR_VERSION)\
  || (DET_AR_PATCH_VERSION != STD_TYPES_AR_RELEASE_PATCH_VERSION))
#error "The AR version of Std_Types.h does not match the expected version"
#endif*/
#endif
/*******************************************************************************
*                       Global Variables                                    *
*******************************************************************************/
/*
Dio_ChannelGroupType LED_Group = 
{
.mask = LED_GROUP_MASK,
.offset = LED_GROUP_OFFSET,
.port = LED_GROUP_PORT,
};
*/


//STATIC const  DioPort_s * Port_struct_ptr = DioPort;
//STATIC const  DioChannel_s * Channel_struct_ptr = DioChannel;

/*******************************************************************************
*                      Function Definitions                                    *
*******************************************************************************/

/************************************************************************************
* Service Name: Dio_ReadChannel
* Service ID[hex]: 0x00
* Sync/Async: Synchronous
* Reentrancy: Reentrant
* Parameters (in): ChannelId - ID of DIO channel.
* Parameters (inout): None
* Parameters (out): None
* Return value: Dio_LevelType
* Description: Function to return the value of the specified DIO channel.
************************************************************************************/

Dio_LevelType Dio_ReadChannel( Dio_ChannelType ChannelId )
{
#if (DIO_DEV_ERROR_DETECT == STD_ON)
  
  if (DIO_CHANNEL_SIZE  <= ChannelId)
  {
    /* Check if the used channel is within the valid range */
    Det_ReportError(DIO_MODULE_ID , DIO_INSTANCE_ID , DIO_READ_CHANNEL_SID , DIO_E_PARAM_INVALID_CHANNEL_ID);
    return DIO_ERROR;
  }
  else
  {
    /* No Action Required */
  }
#endif
  
  Dio_LevelType Level;
  Dio_PortType My_Port_Id;
  Dio_ChannelType My_Channel_Id;
  Dio_PortRegisterType GPIO_Data_Reg = NULL_PTR;
  
  
  for(uint8 i = ZERO; i < DIO_PORT_SIZE ;i++ )
  {
    if ( (ChannelId >= DioPort[i].DioChannel_startingIndex) && \
      (ChannelId <( DioPort[i].DioChannel_startingIndex + DioPort[i].DioChannel_numberOfInstances)))
    {
      My_Port_Id = DioPort[i].DioPortId;
      break;
    }
    else
    {
      
    }
  }
  switch (My_Port_Id)
  {
  case PORT_A:
    GPIO_Data_Reg = &GPIO_PORTA_DATA_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_A0;
    break;
  case PORT_B:
    GPIO_Data_Reg = &GPIO_PORTB_DATA_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_B0;
    break;
  case PORT_C:
    GPIO_Data_Reg = &GPIO_PORTC_DATA_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_C0;
    break;
  case PORT_D:
    GPIO_Data_Reg = &GPIO_PORTD_DATA_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_D0;
    break;
  case PORT_E:
    GPIO_Data_Reg = &GPIO_PORTE_DATA_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_E0;
    break;
  case PORT_F:
    GPIO_Data_Reg = &GPIO_PORTF_DATA_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_F0;
    break;
  default:
    return DIO_ERROR;
  }
  
  Level = GET_BIT( (*GPIO_Data_Reg) , My_Channel_Id);
  
  return Level;
}


/************************************************************************************
* Service Name: Dio_WriteChannel
* Service ID[hex]: 0x01
* Sync/Async: Synchronous
* Reentrancy: Reentrant
* Parameters (in): ChannelId - ID of DIO channel.
*                  Level - Value to be written.
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description: Function to set a level of a channel.
************************************************************************************/
void Dio_WriteChannel( Dio_ChannelType ChannelId, Dio_LevelType Level )
{
#if (DIO_DEV_ERROR_DETECT == STD_ON)
  
  if (DIO_CHANNEL_SIZE  <= ChannelId)
  {
    
    Det_ReportError(DIO_MODULE_ID , DIO_INSTANCE_ID , DIO_WRITE_CHANNEL_SID , DIO_E_PARAM_INVALID_CHANNEL_ID);
    return;
  }
  else
  {
    /* No Action Required */
  }
#endif
  Dio_PortType My_Port_Id;
  Dio_ChannelType My_Channel_Id;
  Dio_PortRegisterType GPIO_Data_Reg = NULL_PTR;
  Dio_PortRegisterType GPIO_Dir_Reg = NULL_PTR;
  
  for(uint8 i = ZERO; i < DIO_PORT_SIZE ;i++ )
  {
    if ( (ChannelId >= DioPort[i].DioChannel_startingIndex) && \
      (ChannelId <( DioPort[i].DioChannel_startingIndex + DioPort[i].DioChannel_numberOfInstances)))
    {
      My_Port_Id = DioPort[i].DioPortId;
      break;
    }
    
    else
    {
      
    }
  }
  switch (My_Port_Id)
  {
  case PORT_A:
    GPIO_Data_Reg = &GPIO_PORTA_DATA_R;
    GPIO_Dir_Reg = &GPIO_PORTA_DIR_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_A0;
    break;
  case PORT_B:
    GPIO_Data_Reg = &GPIO_PORTB_DATA_R;
    GPIO_Dir_Reg = &GPIO_PORTB_DIR_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_B0;
    break;
  case PORT_C:
    GPIO_Data_Reg = &GPIO_PORTC_DATA_R;
    GPIO_Dir_Reg = &GPIO_PORTC_DIR_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_C0;
    break;
  case PORT_D:
    GPIO_Data_Reg = &GPIO_PORTD_DATA_R;
    GPIO_Dir_Reg = &GPIO_PORTD_DIR_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_D0;
    break;
  case PORT_E:
    GPIO_Data_Reg = &GPIO_PORTE_DATA_R;
    GPIO_Dir_Reg = &GPIO_PORTE_DIR_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_E0;
    break;
  case PORT_F:
    GPIO_Data_Reg = &GPIO_PORTF_DATA_R;
    GPIO_Dir_Reg = &GPIO_PORTF_DIR_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_F0;
    break;
  default:
    return;
  }
  if ( GET_BIT( (*GPIO_Dir_Reg) , My_Channel_Id) == STD_LOW)
  {
    
  }
  else
  {
    *GPIO_Data_Reg = ((*GPIO_Data_Reg) & (~(STD_HIGH<<My_Channel_Id)) ) | (Level<<My_Channel_Id) ;
  }
}

/************************************************************************************
* Service Name: Dio_ReadPort
* Service ID[hex]: 0x02
* Sync/Async: Synchronous
* Reentrancy: Reentrant
* Parameters (in): PortId - ID of DIO Port.
* Parameters (inout): None
* Parameters (out): None
* Return value: Dio_PortLevelType
* Description: Function which returns the level of all channels of that port.
************************************************************************************/
Dio_PortLevelType Dio_ReadPort( Dio_PortType PortId )
{
  Dio_PortType My_Port_Id;
  Dio_PortLevelType Level;
  Dio_PortRegisterType GPIO_Data_Reg = NULL_PTR;
  
  My_Port_Id = DioPort[PortId].DioPortId;
  switch (My_Port_Id)
  {
  case PORT_A:
    GPIO_Data_Reg = &GPIO_PORTA_DATA_R;
    break;
  case PORT_B:
    GPIO_Data_Reg = &GPIO_PORTB_DATA_R;
    break;
  case PORT_C:
    GPIO_Data_Reg = &GPIO_PORTC_DATA_R;
    break;
  case PORT_D:
    GPIO_Data_Reg = &GPIO_PORTD_DATA_R;
    break;
  case PORT_E:
    GPIO_Data_Reg = &GPIO_PORTE_DATA_R;
    break;
  case PORT_F:
    GPIO_Data_Reg = &GPIO_PORTF_DATA_R;
    break;
  default:
    return 0;
  }
  Level = *GPIO_Data_Reg;
  return Level;
}


/************************************************************************************
* Service Name: Dio_WritePort
* Service ID[hex]: 0x03
* Sync/Async: Synchronous
* Reentrancy: Reentrant
* Parameters (in): PortId - ID of DIO Port
*                  Level - Value to be written.
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description: Function to set a level of a port.
************************************************************************************/
void Dio_WritePort( Dio_PortType PortId, Dio_PortLevelType Level )
{
  Dio_PortType My_Port_Id;
  
  Dio_PortRegisterType GPIO_Data_Reg = NULL_PTR;
  
  My_Port_Id = DioPort[PortId].DioPortId;
  
  switch (My_Port_Id)
  {
  case PORT_A:
    GPIO_Data_Reg = &GPIO_PORTA_DATA_R;
    break;
  case PORT_B:
    GPIO_Data_Reg = &GPIO_PORTB_DATA_R;
    break;
  case PORT_C:
    GPIO_Data_Reg = &GPIO_PORTC_DATA_R;
    break;
  case PORT_D:
    GPIO_Data_Reg = &GPIO_PORTD_DATA_R;
    break;
  case PORT_E:
    GPIO_Data_Reg = &GPIO_PORTE_DATA_R;
    break;
  case PORT_F:
    GPIO_Data_Reg = &GPIO_PORTF_DATA_R;
    break;
  default:
    return;
  }
  *GPIO_Data_Reg = Level;
}

/************************************************************************************
* Service Name: Dio_ReadChannelGroup
* Service ID[hex]: 0x04
* Sync/Async: Synchronous
* Reentrancy: Reentrant
* Parameters (in): ChannelGroupIdPtr - Pointer to ChannelGroup
* Parameters (inout): None
* Parameters (out): None
* Return value: Dio_PortLevelType - Level of a subset of the adjoining bits of a port
* Description: This Service reads a subset of the adjoining bits of a port.
************************************************************************************/
Dio_PortLevelType Dio_ReadChannelGroup( const Dio_ChannelGroupType* ChannelGroupIdPtr )
{
#if (DIO_DEV_ERROR_DETECT == STD_ON)
  
  if (NULL_PTR == ChannelGroupIdPtr)
  {
    Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_READ_CHANNEL_GROUP_SID,
                    DIO_E_PARAM_CONFIG);
  }
  else
  {
    
  }
#endif
  Dio_PortLevelType Level;
  Dio_PortRegisterType GPIO_Data_Reg = NULL_PTR;
  
  switch (ChannelGroupIdPtr->port)
  {
  case PORT_A:
    GPIO_Data_Reg = &GPIO_PORTA_DATA_R;
    break;
  case PORT_B:
    GPIO_Data_Reg = &GPIO_PORTB_DATA_R;
    break;
  case PORT_C:
    GPIO_Data_Reg = &GPIO_PORTC_DATA_R;
    break;
  case PORT_D:
    GPIO_Data_Reg = &GPIO_PORTD_DATA_R;
    break;
  case PORT_E:
    GPIO_Data_Reg = &GPIO_PORTE_DATA_R;
    break;
  case PORT_F:
    GPIO_Data_Reg = &GPIO_PORTF_DATA_R;
    break;
  default:
    return 0;
  }
  Level = ((*GPIO_Data_Reg) & ChannelGroupIdPtr->mask)>> ChannelGroupIdPtr->offset;
  return Level;
}


/************************************************************************************
* Service Name: Dio_WriteChannelGroup
* Service ID[hex]: 0x04
* Sync/Async: Synchronous
* Reentrancy: Reentrant
* Parameters (in): ChannelGroupIdPtr - Pointer to ChannelGroup
Level - Value to be written.
* Parameters (inout): None
* Parameters (out): None
* Return value: None
* Description: Service to set a subset of the adjoining bits of a port to a specified level.
************************************************************************************/
void Dio_WriteChannelGroup( const Dio_ChannelGroupType* ChannelGroupIdPtr, Dio_PortLevelType Level )
{
#if (DIO_DEV_ERROR_DETECT == STD_ON)
  
  if (NULL_PTR == ChannelGroupIdPtr)
  {
    Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_WRITE_CHANNEL_GROUP_SID,
                    DIO_E_PARAM_CONFIG);
  }
  else
  {
    
  }
#endif
  Dio_PortRegisterType GPIO_Data_Reg = NULL_PTR;
  
  switch (ChannelGroupIdPtr->port)
  {
  case PORT_A:
    GPIO_Data_Reg = &GPIO_PORTA_DATA_R;
    break;
  case PORT_B:
    GPIO_Data_Reg = &GPIO_PORTB_DATA_R;
    break;
  case PORT_C:
    GPIO_Data_Reg = &GPIO_PORTC_DATA_R;
    break;
  case PORT_D:
    GPIO_Data_Reg = &GPIO_PORTD_DATA_R;
    break;
  case PORT_E:
    GPIO_Data_Reg = &GPIO_PORTE_DATA_R;
    break;
  case PORT_F:
    GPIO_Data_Reg = &GPIO_PORTF_DATA_R;
    break;
  default:
    return;
  }
  *GPIO_Data_Reg = ((*GPIO_Data_Reg) & ~(ChannelGroupIdPtr->mask) ) | (Level << ChannelGroupIdPtr->offset);
}


#if (DIO_VERSION_INFO_API == STD_ON)
/************************************************************************************
* Service Name: Dio_GetVersionInfo
* Service ID[hex]: 0x12
* Sync/Async: Synchronous
* Reentrancy: Reentrant
* Parameters (in): None
* Parameters (inout): None
* Parameters (out): VersionInfo - Pointer to where to store the version information of this module.
* Return value: None
* Description: Function to get the version information of this module.
************************************************************************************/
void Dio_GetVersionInfo( Std_VersionInfoType* VersionInfo )
{
#if (DIO_DEV_ERROR_DETECT == STD_ON)
  
  if (NULL_PTR == ChannelGroupIdPtr)
  {
    Det_ReportError(DIO_MODULE_ID, DIO_INSTANCE_ID, DIO_GET_VERSION_INFO_SID,
                    DIO_E_PARAM_CONFIG);
  }
  else
  {
    
  }
#endif
  VersionInfo->vendorID = STD_TYPES_VENDOR_ID ;
  VersionInfo->moduleID = DIO_MODULE_ID;
  VersionInfo->sw_major_version = STD_TYPES_AR_RELEASE_MAJOR_VERSION;
  VersionInfo->sw_minor_version = STD_TYPES_AR_RELEASE_MINOR_VERSION;
  VersionInfo->sw_patch_version = STD_TYPES_AR_RELEASE_PATCH_VERSION;
}
#endif

#if (DIO_FLIP_CHANNEL_API == STD_ON)
/************************************************************************************
* Service Name: Dio_FlipChannel
* Service ID[hex]: 0x11
* Sync/Async: Synchronous
* Reentrancy: Reentrant
* Parameters (in): ChannelId - ID of DIO channel.
* Parameters (inout): None
* Parameters (out): None
* Return value: Dio_LevelType
* Description: Function to flip the level of a channel and return the level of the channel after flip.
************************************************************************************/
Dio_LevelType Dio_FlipChannel( Dio_ChannelType ChannelId)
{
#if (DIO_DEV_ERROR_DETECT == STD_ON)
  
  if (DIO_CHANNEL_SIZE  <= ChannelId)
  {
    
    Det_ReportError(DIO_MODULE_ID , DIO_INSTANCE_ID , DIO_FLIP_CHANNEL_SID  , DIO_E_PARAM_INVALID_CHANNEL_ID);
    
  }
  else
  {
    /* No Action Required */
  }
#endif
  Dio_LevelType Level;
  Dio_PortType My_Port_Id;
  Dio_ChannelType My_Channel_Id;
  Dio_PortRegisterType GPIO_Data_Reg = NULL_PTR;
  Dio_PortRegisterType GPIO_Dir_Reg = NULL_PTR;
  
  
  for(uint8 i = 0; i < DIO_PORT_SIZE ;i++ )
  {
    if ( (ChannelId >= DioPort[i].DioChannel_startingIndex) && \
      (ChannelId <( DioPort[i].DioChannel_startingIndex + DioPort[i].DioChannel_numberOfInstances)))
    {
      My_Port_Id = DioPort[i].DioPortId;
      break;
    }
    else
    {
      
    }
  }
  switch (My_Port_Id)
  {
  case PORT_A:
    GPIO_Data_Reg = &GPIO_PORTA_DATA_R;
    GPIO_Dir_Reg = &GPIO_PORTA_DIR_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_A0;
    break;
  case PORT_B:
    GPIO_Data_Reg = &GPIO_PORTB_DATA_R;
    GPIO_Dir_Reg = &GPIO_PORTB_DIR_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_B0;
    break;
  case PORT_C:
    GPIO_Data_Reg = &GPIO_PORTC_DATA_R;
    GPIO_Dir_Reg = &GPIO_PORTC_DIR_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_C0;
    break;
  case PORT_D:
    GPIO_Data_Reg = &GPIO_PORTD_DATA_R;
    GPIO_Dir_Reg = &GPIO_PORTD_DIR_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_D0;
    break;
  case PORT_E:
    GPIO_Data_Reg = &GPIO_PORTE_DATA_R;
    GPIO_Dir_Reg = &GPIO_PORTE_DIR_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_E0;
    break;
  case PORT_F:
    GPIO_Data_Reg = &GPIO_PORTF_DATA_R;
    GPIO_Dir_Reg = &GPIO_PORTF_DIR_R;
    My_Channel_Id = DioChannel[ChannelId].DioChannelId - PIN_F0;
    break;
  default:
    return DIO_ERROR;
  }
  if ( GET_BIT( (*GPIO_Dir_Reg) , My_Channel_Id) == STD_LOW)
  {
    return DIO_ERROR;
  }
  else
  {
    *GPIO_Data_Reg = (*GPIO_Data_Reg) ^ (STD_HIGH<<My_Channel_Id) ;
    
    Level = ((*GPIO_Data_Reg) & (STD_HIGH<<My_Channel_Id)) >> My_Channel_Id;
  }
  return Level;
}
#endif

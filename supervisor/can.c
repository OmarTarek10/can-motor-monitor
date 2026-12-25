#include "can.h"

static void CAN_gpioInit(void);
static void CAN_initOptions(const CAN_configType * Config_canInit);

static void CAN_gpioInit(void)
{
  
  SYSCTL_RCGCCAN_R |= ( STD_HIGH << CAN0_CLOCK );
  SYSCTL_RCGCCAN_R |= ( STD_HIGH << CAN1_CLOCK );
  
  SYSCTL_RCGCGPIO_R |= ( STD_HIGH << CAN0_PORT );
  
  GPIO_PORTB_DEN_R |= ( STD_HIGH << CAN0_RX );
  GPIO_PORTB_DEN_R |= ( STD_HIGH << CAN0_TX );
  
  /** set Alternitive function bits to use pin4 and pin5 for other function instead of I/O **/
  GPIO_PORTB_AFSEL_R |= ( STD_HIGH << CAN0_RX );
  GPIO_PORTB_AFSEL_R |= ( STD_HIGH << CAN0_TX ); 
  /** Set PMC value = 8 for can 0 rx and tx **/
  GPIO_PORTB_PCTL_R |= ( CAN_PMC_V << PIN4_PMC );
  GPIO_PORTB_PCTL_R |= ( CAN_PMC_V << PIN5_PMC );
  /** Set amber for 8 mAmber **/
  GPIO_PORTB_DR8R_R = GPIO_PORTB_DR8R;
  
  /** Enable Clock for port **/    
  SYSCTL_RCGCGPIO_R |= ( STD_HIGH << CAN0_PORT );
  /** Configure pin 0 and pin 1 for digital use **/
  
  
}


static void CAN_initOptions(const CAN_configType * Config_canInit)
{
  /** Enter Initiation Mode **/
  REG ( Config_canInit->can + CANCTL_R ) = ( STD_HIGH << CANCTL_INIT ) ;
  
  /** Set Can Mode **/
  REG ( Config_canInit->can + CANTST_R ) |= ( STD_HIGH << Config_canInit->mode ) ;
  
  REG ( Config_canInit->can + CANCTL_R ) |= ( STD_HIGH << CANCTL_CCE) ;
  /** Reset bit timing Register **/
  REG ( Config_canInit->can  + CANBIT_R ) = RESET_REG ;
  
  /** Bit Rate **/
  REG ( Config_canInit->can  + CANBIT_R ) = 0x34F1 ; 
  
  /** BRP Extension **/
  REG ( Config_canInit->can  + CANBRPE_R ) = RESET_REG ; 
  
  if(Config_canInit->bitTiming == CAN_500K_BIT_RATE)
  {
    REG ( Config_canInit->can  + CANBRPE_R ) = 0x00;
  }
  
  REG ( Config_canInit->can + CANCTL_R ) &= CANCTL_CCE_OFF ;
  
}

void CAN_init(const CAN_configType* Config_canInit)
{
  /** Enable GPIO CAN Registers **/
  CAN_gpioInit();
  /** Main Initialisation **/
  CAN_initOptions(Config_canInit);
  /** Enable CAN **/
  REG (Config_canInit->can + CANCTL_R) &= CANCTL_ENABLE;
  
  if(Config_canInit->interrupt == CAN_INT_ENABLE)
  {
    REG (Config_canInit->can + CANCTL_R) |= (STD_HIGH << CANCTL_IE) ;
  }
  else
  {
    
  }
}


void CAN_setMsgType(const CAN_msgType* msgType)
{
  /** Read/Write Check **/
  while ( REG ( msgType->can + CANIF1CRQ_R ) & CANIF1CRQ_BUSY ) {};
  
  /** Clear data registers **/
  uint8 shift = 0 ;
  for ( uint8 dataByte = 0 ; dataByte < MAX_DATA/2 ; dataByte++ ) 
  {
    REG ( msgType->can + CANIF1DA1_R + shift ) = RESET_REG ;
    shift += shitfDataReg ; 
  }
  
  /** Set data to data registers **/
  REG ( msgType->can + CANIF1DA1_R  ) = msgType->data[0] | ( msgType->data[1] << SEC_BYTE ) ;
  REG ( msgType->can + CANIF1DA2_R  ) = msgType->data[2] | ( msgType->data[3] << SEC_BYTE ) ;
  REG ( msgType->can + CANIF1DB1_R  ) = msgType->data[4] | ( msgType->data[5] << SEC_BYTE ) ;
  REG ( msgType->can + CANIF1DB2_R  ) = msgType->data[6] | ( msgType->data[7] << SEC_BYTE ) ;
  
  /** Reset command mask register **/
  REG ( msgType->can + CANIF1CMSK_R ) = RESET_REG ; 
  
  switch ( msgType->canMsgType )
  {
  case MSG_TX : 
    /** set the WRND bit to transfer data from Interfernce register to the CAN object **/
    REG ( msgType->can + CANIF1CMSK_R ) = ( STD_HIGH << CANIFCMSK_WRNRD ) ;
    
    /** transfer data bytes 0-3 in message object to CANIFnDA1 and CANIFnDA2. **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_DATAA ) ;
    
    /** transfer data bytes 4-7 in message object to CANIFnDA1 and CANIFnDA2. **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_DATAB ) ;
    
    /**Transfer control bits from the CANIFnMCTL register into the Interface registers    **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_CONTROL ) ;
    
    /** Transfer IDMASK + DIR + MXTD of the message object into the Interface registers **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_ARB ) ;
    
    /** Set unmask bit to allow acceptance filtering **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_MASK ) ;
    
    if ( msgType->IdLen == CAN_29_BIT )
    {
      /** Set mask bits for 29 bit ID **/
      REG ( msgType->can + CANIF1MSK1_R ) = RESET_REG ;
      REG ( msgType->can + CANIF1MSK1_R ) = msgType->msgIDMask ;
      
      REG ( msgType->can + CANIF1MSK2_R ) &= CANIF1MSK2_RE ;
      REG ( msgType->can + CANIF1MSK2_R ) |= ( msgType->msgIDMask >> MASK_EXT ) ;
      
      REG ( msgType->can + CANIF1MSK2_R ) |= ( STD_HIGH  << CANIFMSK2_MDIR ) ;
      REG ( msgType->can + CANIF1MSK2_R ) |= ( STD_HIGH  << CANIFMSK2_MXTD ) ;
      
      /** Set ID **/
      REG ( msgType->can + CANIF1ARB1_R ) = RESET_REG ;
      REG ( msgType->can + CANIF1ARB1_R ) = msgType->msgID ; 
      
      REG ( msgType->can + CANIF1ARB2_R ) &= CANIF1ARB2_RE ;
      REG ( msgType->can + CANIF1ARB2_R ) |= ( msgType->msgID >> ID_EXT ) ;  
      REG ( msgType->can + CANIF1ARB2_R ) |= ( STD_HIGH << CANIFARB2_XTD ) ;
      
    }
    else if ( msgType->IdLen == CAN_11_BIT )
    {
      /** Set mask bits for 11 bit ID **/
      REG ( msgType->can + CANIF1MSK2_R ) &= CANIF1MSK2_RE ;
      REG ( msgType->can + CANIF1MSK2_R ) |= ( msgType->msgIDMask <<  MASK ) ;
      
      REG ( msgType->can + CANIF1MSK2_R ) |= ( STD_HIGH  << CANIFMSK2_MDIR ) ;
      REG ( msgType->can + CANIF1MSK2_R ) |= ( STD_HIGH  << CANIFMSK2_MXTD ) ;
      
      /** Set 11 bit id **/
      REG ( msgType->can + CANIF1ARB2_R ) &= CANIF1ARB2_RE ;
      REG ( msgType->can + CANIF1ARB2_R ) |= ( msgType->msgID << ID ) ;  
      
      
    }
    
    REG ( msgType->can + CANIF1ARB2_R ) |= ( STD_HIGH << CANIFARB2_MGSVAL ) ;
    REG ( msgType->can + CANIF1ARB2_R ) |= ( STD_HIGH << CANIFARB2_DIR ) ;
    
    REG ( msgType->can + CANIF1MCTL_R ) |= ( STD_HIGH << CANIFMCTL_EOB ) ;    
    REG ( msgType->can + CANIF1MCTL_R ) |= ( STD_HIGH << CANIFMCTL_TXRQST) ;
    
    REG ( msgType->can + CANIF1MCTL_R ) |= ( STD_HIGH << CANIFMCTL_UMASK ) ;
    
    /** Enable Interrupt **/ 
    if (msgType->intTx == CAN_INT_ENABLE)
    {
      REG ( msgType->can + CANIF1MCTL_R ) |= ( STD_HIGH << CANIFMCTL_TXIE ) ;
    }
    
    /** Set Data size **/
    REG ( msgType->can + CANIF1MCTL_R ) &= CANIF1MCTL_DLC ;
    REG ( msgType->can + CANIF1MCTL_R ) |= msgType->dataSize ; 
    
    
    break ;
  case MSG_RX : 
    /** set the WRND bit to transfer data from Interfernce register to the CAN object **/
    REG ( msgType->can + CANIF1CMSK_R ) = ( STD_HIGH << CANIFCMSK_WRNRD ) ;
    
    /** transfer data bytes 0-3 in message object to CANIFnDA1 and CANIFnDA2. **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_DATAA ) ;
    
    /** transfer data bytes 4-7 in message object to CANIFnDA1 and CANIFnDA2. **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_DATAB ) ;
    
    /**Transfer control bits from the CANIFnMCTL register into the Interface registers    **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_CONTROL ) ;
    
    /** Transfer IDMASK + DIR + MXTD of the message object into the Interface registers **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_ARB ) ;
    
    /** Set unmask bit to allow acceptance filtering **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_MASK ) ;
    
    if ( msgType->IdLen == CAN_29_BIT )
    {
      /** Set mask bits for 29 bit ID **/
      REG ( msgType->can + CANIF1MSK1_R ) = RESET_REG ;
      REG ( msgType->can + CANIF1MSK1_R ) = msgType->msgIDMask ;
      
      REG ( msgType->can + CANIF1MSK2_R ) &= CANIF1MSK2_RE ;
      REG ( msgType->can + CANIF1MSK2_R ) |= ( msgType->msgIDMask >> MASK_EXT ) ;
      
      REG ( msgType->can + CANIF1MSK2_R ) |= ( STD_HIGH  << CANIFMSK2_MDIR ) ;
      REG ( msgType->can + CANIF1MSK2_R ) |= ( STD_HIGH  << CANIFMSK2_MXTD ) ;
      
      /** Set ID **/
      REG ( msgType->can + CANIF1ARB1_R ) = RESET_REG ;
      REG ( msgType->can + CANIF1ARB1_R ) = msgType->msgID ; 
      
      REG ( msgType->can + CANIF1ARB2_R ) &= CANIF1ARB2_RE ;
      REG ( msgType->can + CANIF1ARB2_R ) |= ( msgType->msgID >> ID_EXT ) ;  
      REG ( msgType->can + CANIF1ARB2_R ) |= ( STD_HIGH << CANIFARB2_XTD ) ;
      
    }
    else if ( msgType->IdLen == CAN_11_BIT )
    {
      /** Set mask bits for 11 bit ID **/
      REG ( msgType->can + CANIF1MSK2_R ) &= CANIF1MSK2_RE ;
      REG ( msgType->can + CANIF1MSK2_R ) |= ( msgType->msgIDMask <<  MASK ) ;
      
      REG ( msgType->can + CANIF1MSK2_R ) |= ( STD_HIGH  << CANIFMSK2_MDIR ) ;
      REG ( msgType->can + CANIF1MSK2_R ) |= ( STD_HIGH  << CANIFMSK2_MXTD ) ;
      
      /** Set 11 bit id **/
      REG ( msgType->can + CANIF1ARB2_R ) &= CANIF1ARB2_RE ;
      REG ( msgType->can + CANIF1ARB2_R ) |= ( msgType->msgID << ID ) ;  
      
      
    }
    
    REG ( msgType->can + CANIF1ARB2_R ) |= ( STD_HIGH << CANIFARB2_MGSVAL ) ;
    
    REG ( msgType->can + CANIF1ARB2_R ) &= CANIF1ARB2_RX ;
    
    
    
    REG ( msgType->can + CANIF1MCTL_R ) |= ( STD_HIGH << CANIFMCTL_TXRQST) ;
    
    REG ( msgType->can + CANIF1MCTL_R ) |= ( STD_HIGH << CANIFMCTL_EOB ) ;    
    
    
    REG ( msgType->can + CANIF1MCTL_R ) |= ( STD_HIGH << CANIFMCTL_UMASK ) ;
    
    /** Enable Interrupt **/ 
    if (msgType->intRx == CAN_INT_ENABLE)
    {
      REG ( msgType->can + CANIF1MCTL_R ) |= ( STD_HIGH << CANIFMCTL_RXIE ) ;
    }
    
    /** Set Data size **/
    REG ( msgType->can + CANIF1MCTL_R ) &= CANIF1MCTL_DLC ;
    REG ( msgType->can + CANIF1MCTL_R ) |= msgType->dataSize ; 
    break ;
    
  case MSG_TX_REMOTE :
    /** set the WRND bit to transfer data from Interfernce register to the CAN object **/
    REG ( msgType->can + CANIF1CMSK_R ) = ( STD_HIGH << CANIFCMSK_WRNRD ) ;
    
    /** transfer data bytes 0-3 in message object to CANIFnDA1 and CANIFnDA2. **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_DATAA ) ;
    
    /** transfer data bytes 4-7 in message object to CANIFnDA1 and CANIFnDA2. **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_DATAB ) ;
    
    /**Transfer control bits from the CANIFnMCTL register into the Interface registers    **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_CONTROL ) ;
    
    /** Transfer IDMASK + DIR + MXTD of the message object into the Interface registers **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_ARB ) ;
    
    /** Set unmask bit to allow acceptance filtering **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_MASK ) ;
    
    if ( msgType->IdLen == CAN_29_BIT )
    {
      /** Set mask bits for 29 bit ID **/
      REG ( msgType->can + CANIF1MSK1_R ) = RESET_REG ;
      REG ( msgType->can + CANIF1MSK1_R ) = msgType->msgIDMask ;
      
      REG ( msgType->can + CANIF1MSK2_R ) &= CANIF1MSK2_RE ;
      REG ( msgType->can + CANIF1MSK2_R ) |= ( msgType->msgIDMask >> MASK_EXT ) ;
      
      REG ( msgType->can + CANIF1MSK2_R ) |= ( STD_HIGH  << CANIFMSK2_MDIR ) ;
      REG ( msgType->can + CANIF1MSK2_R ) |= ( STD_HIGH  << CANIFMSK2_MXTD ) ;
      
      /** Set ID **/
      REG ( msgType->can + CANIF1ARB1_R ) = RESET_REG ;
      REG ( msgType->can + CANIF1ARB1_R ) = msgType->msgID ; 
      
      REG ( msgType->can + CANIF1ARB2_R ) &= CANIF1ARB2_RE ;
      REG ( msgType->can + CANIF1ARB2_R ) |= ( msgType->msgID >> ID_EXT ) ;  
      REG ( msgType->can + CANIF1ARB2_R ) |= ( STD_HIGH << CANIFARB2_XTD ) ;
      
    }
    else if ( msgType->IdLen == CAN_11_BIT )
    {
      /** Set mask bits for 11 bit ID **/
      REG ( msgType->can + CANIF1MSK2_R ) &= CANIF1MSK2_RE ;
      REG ( msgType->can + CANIF1MSK2_R ) |= ( msgType->msgIDMask <<  MASK ) ;
      
      REG ( msgType->can + CANIF1MSK2_R ) |= ( STD_HIGH  << CANIFMSK2_MDIR ) ;
      REG ( msgType->can + CANIF1MSK2_R ) |= ( STD_HIGH  << CANIFMSK2_MXTD ) ;
      
      /** Set 11 bit id **/
      REG ( msgType->can + CANIF1ARB2_R ) &= CANIF1ARB2_RE ;
      REG ( msgType->can + CANIF1ARB2_R ) |= ( msgType->msgID << ID ) ;  
      
      
    }
    
    REG ( msgType->can + CANIF1ARB2_R ) |= ( STD_HIGH << CANIFARB2_MGSVAL ) ;
    
    REG ( msgType->can + CANIF1ARB2_R ) &= CANIF1ARB2_TX_REMOTE ;
    
    REG ( msgType->can + CANIF1MCTL_R ) |= ( STD_HIGH << CANIFMCTL_EOB ) ; 
    
    REG ( msgType->can + CANIF1MCTL_R ) |= ( STD_HIGH << CANIFMCTL_TXRQST) ;
    
    REG ( msgType->can + CANIF1MCTL_R ) |= ( STD_HIGH << CANIFMCTL_UMASK ) ;
    
    /** Enable Interrupt **/ 
    if (msgType->intTx == CAN_INT_ENABLE)
    {
      REG ( msgType->can + CANIF1MCTL_R ) |= ( STD_HIGH << CANIFMCTL_TXIE ) ;
    }
    
    /** Set Data size **/
    REG ( msgType->can + CANIF1MCTL_R ) &= CANIF1MCTL_DLC ;
    REG ( msgType->can + CANIF1MCTL_R ) |= msgType->dataSize ; 
    
    break ;
  case MSG_RX_REMOTE :  
    /** set the WRND bit to transfer data from Interfernce register to the CAN object **/
    REG ( msgType->can + CANIF1CMSK_R ) = ( STD_HIGH << CANIFCMSK_WRNRD ) ;
    
    /** transfer data bytes 0-3 in message object to CANIFnDA1 and CANIFnDA2. **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_DATAA ) ;
    
    /** transfer data bytes 4-7 in message object to CANIFnDA1 and CANIFnDA2. **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_DATAB ) ;
    
    /**Transfer control bits from the CANIFnMCTL register into the Interface registers    **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_CONTROL ) ;
    
    /** Transfer IDMASK + DIR + MXTD of the message object into the Interface registers **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_ARB ) ;
    
    /** Set unmask bit to allow acceptance filtering **/
    REG ( msgType->can + CANIF1CMSK_R ) |= ( STD_HIGH << CANIFCMSK_MASK ) ;
    
    if ( msgType->IdLen == CAN_29_BIT )
    {
      /** Set mask bits for 29 bit ID **/
      REG ( msgType->can + CANIF1MSK1_R ) = RESET_REG ;
      REG ( msgType->can + CANIF1MSK1_R ) = msgType->msgIDMask ;
      
      REG ( msgType->can + CANIF1MSK2_R ) &= CANIF1MSK2_RE ;
      REG ( msgType->can + CANIF1MSK2_R ) |= ( msgType->msgIDMask >> MASK_EXT ) ;
      
      REG ( msgType->can + CANIF1MSK2_R ) |= ( STD_HIGH  << CANIFMSK2_MDIR ) ;
      REG ( msgType->can + CANIF1MSK2_R ) |= ( STD_HIGH  << CANIFMSK2_MXTD ) ;
      
      /** Set ID **/
      REG ( msgType->can + CANIF1ARB1_R ) = RESET_REG ;
      REG ( msgType->can + CANIF1ARB1_R ) = msgType->msgID ; 
      
      REG ( msgType->can + CANIF1ARB2_R ) &= CANIF1ARB2_RE ;
      REG ( msgType->can + CANIF1ARB2_R ) |= ( msgType->msgID >> ID_EXT ) ;  
      REG ( msgType->can + CANIF1ARB2_R ) |= ( STD_HIGH << CANIFARB2_XTD ) ;
      
    }
    else if ( msgType->IdLen == CAN_11_BIT )
    {
      /** Set mask bits for 11 bit ID **/
      REG ( msgType->can + CANIF1MSK2_R ) &= CANIF1MSK2_RE ;
      REG ( msgType->can + CANIF1MSK2_R ) |= ( msgType->msgIDMask <<  MASK ) ;
      
      REG ( msgType->can + CANIF1MSK2_R ) |= ( STD_HIGH  << CANIFMSK2_MDIR ) ;
      REG ( msgType->can + CANIF1MSK2_R ) |= ( STD_HIGH  << CANIFMSK2_MXTD ) ;
      
      /** Set 11 bit id **/
      REG ( msgType->can + CANIF1ARB2_R ) &= CANIF1ARB2_RE ;
      REG ( msgType->can + CANIF1ARB2_R ) |= ( msgType->msgID << ID ) ;  
      
      
    }
    
    REG ( msgType->can + CANIF1ARB2_R ) |= ( STD_HIGH << CANIFARB2_MGSVAL ) ;
   

    REG ( msgType->can + CANIF1ARB2_R ) |= ( STD_HIGH << CANIFARB2_DIR ) ;
    
    REG ( msgType->can + CANIF1MCTL_R ) |= ( STD_HIGH << CANIFMCTL_RMTEN) ;
    
    REG ( msgType->can + CANIF1MCTL_R ) |= ( STD_HIGH << CANIFMCTL_EOB ) ;    
    
    
    REG ( msgType->can + CANIF1MCTL_R ) |= ( STD_HIGH << CANIFMCTL_UMASK ) ;
    
    /** Enable Interrupt **/ 
    if (msgType->intRx == CAN_INT_ENABLE)
    {
      REG ( msgType->can + CANIF1MCTL_R ) |= ( STD_HIGH << CANIFMCTL_RXIE ) ;
    }
    
    /** Set Data size **/
    REG ( msgType->can + CANIF1MCTL_R ) &= CANIF1MCTL_DLC ;
    REG ( msgType->can + CANIF1MCTL_R ) |= msgType->dataSize ; 
    
    break ;
    
  }
  REG ( msgType->can + CANIF1CRQ_R ) = msgType->msgObj ;

  
}

void CAN_receive(CAN_msgType* msgType) 
{
  uint8 regCh = 0 ;
  regCh = REG ( msgType->can + CANNWDA1_R ) ;
  /** set the WRND bit to transfer data from Interfernce register to the CAN object **/
  
  REG ( msgType->can + CANIF2ARB2_R ) |= ( msgType->msgID << ID ) ;  
  
  REG ( msgType->can + CANIF2CRQ_R ) = msgType->msgObj;
  
  REG ( msgType->can + CANIF2CMSK_R ) &= CANIF2CMSK_WR_RE ;
  
  /** transfer data bytes 0-3 in message object to CANIFnDA1 and CANIFnDA2. **/
  REG ( msgType->can + CANIF2CMSK_R ) = ( STD_HIGH << CANIFCMSK_DATAA ) ;
  
  /** transfer data bytes 4-7 in message object to CANIFnDA1 and CANIFnDA2. **/
  REG ( msgType->can + CANIF2CMSK_R ) |= ( STD_HIGH << CANIFCMSK_DATAB ) ;
  
  /**Transfer control bits from the CANIFnMCTL register into the Interface registers    **/
  REG ( msgType->can + CANIF2CMSK_R ) |= ( STD_HIGH << CANIFCMSK_CONTROL ) ;
  
  /** Transfer IDMASK + DIR + MXTD of the message object into the Interface registers **/
  REG ( msgType->can + CANIF2CMSK_R ) |= ( STD_HIGH << CANIFCMSK_ARB ) ;
  
  /** Set unmask bit to allow acceptance filtering **/
  REG ( msgType->can + CANIF2CMSK_R ) |= ( STD_HIGH << CANIFCMSK_MASK ) ;
  
  REG ( msgType->can + CANIF2CMSK_R ) |= ( STD_HIGH << 2 ) ;
  
  while ( REG ( msgType->can + CANIF2CRQ_R ) & CANIF2CRQ_BUSY ) {};
  
  if ( REG ( msgType->can + CANIF2MCTL_R ) & CANIF2MCTL_NEWDAT )
  {
    
    msgType->data[0] =   REG ( msgType->can   + CANIF2DA1_R  ) ;
    msgType->data[1] = ( REG ( msgType->can   + CANIF2DA1_R  ) >> SEC_BYTE ) ;
    msgType->data[2] =   REG ( msgType->can   + CANIF2DA2_R  ) ;
    msgType->data[3] = ( REG ( msgType->can   + CANIF2DA2_R  ) >> SEC_BYTE ) ;
    msgType->data[4] =   REG ( msgType->can   + CANIF2DB1_R  ) ;
    msgType->data[5] = ( REG ( msgType->can   + CANIF2DB1_R  ) >> SEC_BYTE ) ;
    msgType->data[6] =   REG ( msgType->can   + CANIF2DB2_R  ) ;
    msgType->data[7] = ( REG ( msgType->can   + CANIF2DB2_R  ) >> SEC_BYTE ) ;
    
    REG ( msgType->can + CANIF2CMSK_R  ) = ( STD_HIGH << CANIFCMSK_NEWDAT ) ;
    
    REG ( msgType->can + CANIF2MCTL_R ) &= CANMCTL_RE ;  
    
    while ( REG ( msgType->can + CANIF2CRQ_R ) & CANIF2CRQ_BUSY ) {};
    
  }

  /** Receive Remote Frame **/ 
  if ((REG ( msgType->can + CANIF2MCTL_R) & CANIF2MCTL_TXRQST) || (REG(msgType->can + CANNWDA1_R)))
  {
      REG ( msgType->can + CANIF2MCTL_R ) &= CANIF2MCTL_TXRQST_RE  ;
      msgType->data[7]= 1;
  }
}

void CAN_deInit(const CAN_configType * Config_canInit)
{
  REG(Config_canInit->can + CANCTL_R) = (STD_HIGH << CANCTL_INIT) ;
}

void CAN_interruptDisable (const CAN_configType * Config_canInit)
{
  REG(Config_canInit->can + CANCTL_R) &=  CANCTL_INTDIS ;
}

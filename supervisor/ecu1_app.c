#include "ecu1_app.h"
#include "pc.h"
#include "Tiva_Leds.h"
#include "Tiva_Buttons.h"
#include "EEPROM.h"
#include "can.h"
#include "Port.h"
#include <stdio.h>
#include <string.h>

volatile static APP_States state = APP_NORMAL;
volatile static APP_SendMsg sendMsg = APP_NO_SEND_MSG;
volatile static APP_LastMsg lastMsg = APP_NO_MSG;

static float32 lastTempReading = 20.0;
static float32 knownVoltageReading = 20.0;

static uint8 remote = 0;
static uint16 highTempCntr = 0;
static uint8 keepAliveCntr = 0;
static uint8 connectionLostCntr = 0;
static uint8 connectionLostWrittenMemory = 0;
static uint16 overheatCntr = 0;
static uint8 faultDtcWritten = 0;
static uint8 overheatDtcWritten = 0;
static uint8 remoteSw1Sw2Pressed = 0;
static uint8 remoteSw2Pressed = 0;
static uint8 remoteSw1Pressed = 0;
static uint8 localSw1Sw2Pressed = 0;
static uint8 localSw2Pressed = 0;
static uint8 localSw1Pressed = 0;

char pcMsgs[][35] = {
  "ECU2: Error Communication Lost\n",
  "ECU2: Average Temp: ",
  "ECU2: System in fault\n",
  "Motor Overheated\n"
};

void APP_init(void* ptr)
{
  EEPROM_Word_Type lastState;
  EEPROM_Init();
  PC_init();
  Port_init();
  
  EEPROM_ReadWord(EEPROM_MAIN_BLOCK_0_ID, 2, &lastState);
  
  state = (APP_States)lastState;
  
  CAN_init (&CAN_config) ;
  CAN_setMsgType(&recType);
  CAN_setMsgType(&canMsgSend);
}

void APP_sendCan(void* ptr)
{
  /* Send sendMsg via CAN */
  if(APP_KEEP_ALIVE_SEND_MSG == sendMsg)
  {
    sendData[0] = APP_CAN_SEND_KEEP_ALIVE;
  }
  else if(APP_SEND_REMOTE == sendMsg)
  {
    sendData[0] = APP_CAN_SEND_REMOTE;
  }
  else if(APP_SEND_OVERHEAT == sendMsg)
  {
    sendData[0] = APP_CAN_SEND_OVERHEAT;
  }
  else if(APP_SEND_FAULT_DTC == sendMsg)
  {
    sendData[0] = APP_CAN_SEND_FAULT_DTC;
  }
  else if(APP_SEND_OVERHEAT_DTC == sendMsg)
  {
    sendData[0] = APP_CAN_SEND_DTC_OVERHEAT;
  }
  else if(APP_SEND_COMM_LOST_DTC_REMOVER == sendMsg)
  {
    sendData[0] = APP_CAN_SEND_COMM_LOST_DTC_REMOVER;
  }
  else if(APP_SEND_OVERHEAT_DTC_REMOVER == sendMsg)
  {
    sendData[0] = APP_CAN_SEND_OVERHEAT_DTC_REMOVER;
  }
  else if(APP_SEND_FAULT_DTC_REMOVER == sendMsg)
  {
    sendData[0] = APP_CAN_SEND_FAULT_DTC_REMOVER;
  }
  else
  {
    sendData[0] = 0;
  }
  
  CAN_setMsgType(&canMsgSend);
  sendData[0] = 0;
}


void APP_receiveCan(void* ptr)
{
  /* Receive CAN msg */
  CAN_receive(&recType);
  
  uint8 byte = receiveData[0];
  
  if(APP_REC_TEMPERATURE == byte)
  {
    lastMsg = APP_TEMP_MSG;
    lastTempReading = receiveData[1];
  }
  else if(APP_REC_KEEP_ALIVE == byte)
  {
    lastMsg = APP_KEEP_ALIVE_MSG;
  }
  else if(APP_REC_KNOWN_VOLTAGE == byte)
  {
    lastMsg = APP_ADC_HEALTH;
    knownVoltageReading = receiveData[2];
  }
  else if(APP_REC_SW1SW2 == byte)
  {
    lastMsg = APP_SW2SW1_MSG;
  }
  else if(APP_REC_SW2 == byte)
  {
    lastMsg = APP_SW2_MSG;
  }
  else if(APP_REC_SW1 == byte)
  {
    lastMsg = APP_SW1_MSG;
  }
  else
  {
    lastMsg = APP_NO_MSG;
  }
  
  receiveData[0] = 0;
  receiveData[1] = 0;
  receiveData[2] = 0;
  
  if(APP_SW2SW1_MSG == lastMsg)
  {
    if(APP_FAULT_DTC == state)
    {
      remoteSw1Sw2Pressed = 1;
    }
    else
    {
      
    }
  }
  else if(APP_SW2_MSG == lastMsg)
  {
    if(APP_CONNECTION_LOST_DTC == state)
    {
      remoteSw2Pressed = 1;
    }
    else
    {
      
    }
  }
  else if(APP_SW1_MSG == lastMsg)
  {
    if(APP_OVERHEAT_DTC == state)
    {
      remoteSw1Pressed = 1;
    }
  }
  else
  {
    
  }
}

void APP_receiveKeepAlive(void* ptr)
{
    if(APP_NO_MSG != lastMsg)
    {
        keepAliveCntr = 0;
        connectionLostCntr = 0;
        connectionLostWrittenMemory = 0;
        if(APP_KEEP_ALIVE_MSG == lastMsg && APP_CONNECTION_LOST_DTC != state && APP_FAULT_DTC != state && APP_OVERHEAT_DTC != state)
        {
            state = APP_NORMAL;
            overheatCntr = 0;
        }
        else
        {

        }
    }
    else
    {
        if((uint16)keepAliveCntr * APP_KEEP_ALIVE_CHECK_PERIOD < APP_KEEP_ALIVE_MAX_CHECK_PERIOD)
        {
            keepAliveCntr++;
        }
        else
        {
            if(APP_FAULT_DTC != state && APP_OVERHEAT_DTC != state && APP_CONNECTION_LOST_DTC != state)
            {
              if((APP_CONNECTION_DEAD_MAX_PERIOD * 3) <= connectionLostCntr)
              {
                state = APP_CONNECTION_LOST_DTC;
                if(!connectionLostWrittenMemory)
                {
                  EEPROM_WriteWord(EEPROM_MAIN_BLOCK_0_ID, 2, APP_CONNECTION_LOST_DTC);
                  connectionLostWrittenMemory = 1;
                }
                else
                {
                  
                }
              }
              else
              {
                state = APP_CONNECTION_LOST;
              }
          }
          else
          {
            
          }
        }
    }
}


void APP_checkTemperature(void* ptr)
{
  if(APP_MIN_TEMP <= lastTempReading && APP_MAX_TEMP >= lastTempReading)
  {
    if(APP_FAULT_DTC != state && APP_OVERHEAT_DTC != state && APP_CONNECTION_LOST_DTC != state)
    {
      sendMsg = APP_KEEP_ALIVE_SEND_MSG;
      if(APP_CONNECTION_LOST != state && APP_CONNECTION_LOST_DTC != state)
      {
        state = APP_NORMAL;
        overheatCntr = 0;
      }
      else
      {
        
      }
      remote = 0; 
      highTempCntr = 0;
    }
    else
    {
      
    }
  }
  else
  {
    if((APP_MAX_HIGH_TEMP_TIME * 10) > highTempCntr)
    {
      highTempCntr++;
    }
    else
    {
      if(!remote)
      {
        sendMsg = APP_SEND_REMOTE;
        remote = 1;
      }
      else
      {
        if(APP_ADC_HEALTH == lastMsg)
        {
          if(APP_MIN_TEMP <= knownVoltageReading && APP_MAX_TEMP >= knownVoltageReading)
          {        
            state = APP_OVERHEAT;
          }
          else
          {
            sendMsg = APP_SEND_FAULT_DTC;
            state = APP_FAULT_DTC;
          }          
        }
        else
        {
          
        }
      }      
    }
  }
  
  if(APP_OVERHEAT == state)
  { 
    if((APP_OVERHEAT_MAX_PERIOD * 3) <= overheatCntr)
    {
      state = APP_OVERHEAT_DTC;
      sendMsg = APP_SEND_OVERHEAT_DTC;
    }
    else
    {
      sendMsg = APP_SEND_OVERHEAT;
    }
  }
  else
  {

  }
}

void APP_dtcSaver(void* ptr)
{
  if(APP_OVERHEAT_DTC == state)
  {
    if(!overheatDtcWritten)
    {
      EEPROM_WriteWord(EEPROM_MAIN_BLOCK_0_ID, 2, APP_OVERHEAT_DTC); 
      overheatDtcWritten = 1;
    }
    else
    {
      
    }
  }
  else if(APP_FAULT_DTC == state)
  {
    if(!faultDtcWritten)
    {
      EEPROM_WriteWord(EEPROM_MAIN_BLOCK_0_ID, 2, APP_FAULT_DTC);
      faultDtcWritten = 1;
    }
    else
    {
      
    }
  }
  else
  {
    
  }
}

void APP_localDtcChecker(void* ptr)
{
  uint8 sw1 = Read_Button(BUTTON_1_ID);
  uint8 sw2 = Read_Button(BUTTON_2_ID);
  if(PRESSED == sw1 && PRESSED == sw2)
  {
    if(state == APP_FAULT_DTC)
    {
      localSw1Sw2Pressed = 1;
    }
    else
    {
      
    }
  }
  else if(PRESSED == sw2)
  {
    if(state == APP_CONNECTION_LOST_DTC)
    {
      localSw2Pressed = 1;
    }
    else
    {
      
    }    
  }
  else if(PRESSED == sw1)
  {
    if(state == APP_OVERHEAT_DTC)
    {
      localSw1Pressed = 1;
    }
    else
    {
      
    }
  }
  else
  {
    
  }
}

void APP_dtcRemover(void* ptr)
{
  if(localSw1Sw2Pressed && remoteSw1Sw2Pressed && APP_FAULT_DTC == state)
  {
      state = APP_NORMAL;
      EEPROM_WriteWord(EEPROM_MAIN_BLOCK_0_ID, 2, APP_NORMAL);
      localSw1Sw2Pressed = 0;
      remoteSw1Sw2Pressed = 0;
      faultDtcWritten = 0;
      sendMsg = APP_SEND_FAULT_DTC_REMOVER;
  }
  else if(localSw2Pressed && remoteSw2Pressed && APP_CONNECTION_LOST_DTC == state)
    {
      state = APP_NORMAL;
      EEPROM_WriteWord(EEPROM_MAIN_BLOCK_0_ID, 2, APP_NORMAL);
      localSw2Pressed = 0;
      remoteSw2Pressed = 0;
      sendMsg = APP_SEND_COMM_LOST_DTC_REMOVER;
    }
  else if(localSw1Pressed && remoteSw1Pressed && APP_OVERHEAT_DTC == state)
    {
      state = APP_NORMAL;
      EEPROM_WriteWord(EEPROM_MAIN_BLOCK_0_ID, 2, APP_NORMAL);
      localSw1Pressed = 0;
      remoteSw1Pressed = 0;
      overheatDtcWritten = 0;
      sendMsg = APP_SEND_OVERHEAT_DTC_REMOVER;
    }
  else
  {
      
  }
}

void APP_preformState(void* ptr)
{

    if(APP_FAULT == state || APP_FAULT_DTC == state)
    {
        Write_Led(BLUE_LED_ID, STD_LOW);
        Write_Led(GREEN_LED_ID, STD_LOW);
        Toggle_Led(RED_LED_ID);
        
        PC_sendString(pcMsgs[2]);
    }
    else if(APP_OVERHEAT == state || APP_OVERHEAT_DTC == state)
    {
        static uint8 last = WHITE_COMMAND;
        Write_All_Leds(last);
        last = ~last & WHITE_COMMAND;
        
        PC_sendString(pcMsgs[3]);
        if(APP_OVERHEAT == state)
        {
          overheatCntr++;
        }
    }
    else if(APP_NORMAL == state)
    {
        char finalStr[50] = "ECU2: Average Temperature: ";
        char tempStr[10];
        
        sprintf(tempStr, "%d", (int)lastTempReading);
        
        Write_All_Leds(ALL_OFF_COMMAND);
        Write_Led(GREEN_LED_ID, STD_HIGH);
        
        strcat(finalStr, tempStr);
        strcat(finalStr, " C\n");
        
        PC_sendString(finalStr);
        
    }
    else if(APP_CONNECTION_LOST == state || APP_CONNECTION_LOST_DTC == state)
    {
        
        Write_Led(RED_LED_ID, STD_LOW);
        Write_Led(GREEN_LED_ID, STD_LOW);
        Toggle_Led(BLUE_LED_ID);
        
        PC_sendString(pcMsgs[0]);
        if(APP_CONNECTION_LOST == state)
        {
          connectionLostCntr++;
        }
    }
    else if(APP_DEAD == state)
    {
      Write_All_Leds(ALL_OFF_COMMAND);
    }
    else
    {
        Write_All_Leds(ALL_OFF_COMMAND);
        Write_All_Leds(MAGENTA_COMMAND);        
    }
}

#include "ecu2_app.h"
#include "adc.h"
#include "Tiva_Leds.h"
#include "temp_sensor.h"
#include "known_voltage.h"
#include "EEPROM.h"
#include "Tiva_Buttons.h"
#include "pc.h"
#include "can.h"
#include "Port.h"
#include <stdio.h>
#include <string.h>

static uint8 keepAliveCntr = 0;
static uint8 connectionLostCntr = 0;
static uint8 connectionLostWrittenMemory = 0;
static uint8 waitAdcHealthCheck = 0;
static uint8 dtcDetected = 0;
static uint8 waitForDtcRaiseConfirm = 0;

static APP_States state = APP_NORMAL;
static APP_LastMsg lastMsg = APP_NO_MSG;

void APP_init(void* ptr)
{
  EEPROM_Word_Type lastState;
  
  EEPROM_Init();
  Port_init();
  KNOWN_VOLTAGE_init();
  TEMP_SENSOR_init();
  
  EEPROM_ReadWord(EEPROM_MAIN_BLOCK_0_ID, 2, &lastState);
  
  state = (APP_States)lastState;
  
  CAN_init (&CAN_config) ;
  CAN_setMsgType(&recType);
  CAN_setMsgType(&msgSend);
}

void APP_updateTemperature(void* ptr)
{
    static float32 prevReading = 0;
      float32 curReading = 0;

    curReading = TEMP_SENSOR_readTemp();

    curReading = (uint16)APP_EXP_MOVING_AVG(prevReading, curReading);
    prevReading = curReading;
    
    if(APP_NORMAL == state || APP_OVERHEAT == state)
    {
      /* Send temperature to ECU1 through CAN */
      sendData[0] = APP_SEND_TEMPERATURE;
      sendData[1] = (uint8)curReading;
      CAN_setMsgType(&msgSend);
      sendData[0] = 0;
      sendData[1] = 0;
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
            /* Send Keep ALive via Can */ 
            sendData[0] = APP_SEND_KEEP_ALIVE;
            CAN_setMsgType(&msgSend);
            sendData[0] = 0;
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


void APP_receiveRemoteFrame(void* ptr)
{
    volatile float32 knownTemp = 0.0;
    if(APP_REMOTE_MSG == lastMsg)
    {    
        waitAdcHealthCheck = 1;
        /* Read Known Voltage */
        knownTemp = KNOWN_VOLTAGE_read();

        /* Send known voltage via CAN */
        sendData[0] = APP_SEND_KNOWN_VOLTAGE;
        sendData[2] = (uint8)knownTemp;
        CAN_setMsgType(&msgSend);
        sendData[0] = 0;
        sendData[2] = 0;
    }
    else
    {

    }
}


void APP_adcHealth(void* ptr)
{
    if(APP_FAULT_DTC_MSG == lastMsg || APP_OVERHEAT_DTC_MSG == lastMsg)
    {
      dtcDetected = 1;
      waitAdcHealthCheck = 0;
    }
    else
    {
      dtcDetected = 0;
    }
    
    if(waitAdcHealthCheck)
    {
        if(APP_OVERHEAT_MSG == lastMsg)
        {
            state = APP_OVERHEAT;
            waitAdcHealthCheck = 0;
        }
        else if(APP_NO_MSG == lastMsg)
        {
            // state = APP_NORMAL;
        }
        else
        {
            // state = APP_UNKOWN;
        }
    }
    else
    {
        
    }
}

void APP_dtcMsg(void* ptr)
{
  if(dtcDetected)
  {
    if(APP_OVERHEAT_DTC_MSG == lastMsg)
    {
      state = APP_OVERHEAT_DTC;
      EEPROM_WriteWord(EEPROM_MAIN_BLOCK_0_ID, 2, APP_OVERHEAT_DTC);
      
    }
    else if(APP_FAULT_DTC_MSG == lastMsg)
    {
      state = APP_FAULT_DTC;
      EEPROM_WriteWord(EEPROM_MAIN_BLOCK_0_ID, 2, APP_FAULT_DTC);
    }
    else
    {
      state = APP_UNKOWN;
    }
  }
  else
  {
    
  }
}

void APP_updateLastMsg(void* ptr)
{
  /* Update lastMsg using CAN */
  
  CAN_receive(&recType);
  uint8 byte = receiveData[0];
  
  if(APP_REC_KEEP_ALIVE == byte)
  {
    lastMsg = APP_KEEP_ALIVE_MSG;
  }
  else if(APP_REC_REMOTE == byte)
  {
    lastMsg = APP_REMOTE_MSG;
  }
  else if(APP_REC_OVERHEAT == byte)
  {
    lastMsg = APP_OVERHEAT_MSG;
  }
  else if(APP_REC_FAULT_DTC == byte)
  {
    lastMsg = APP_FAULT_DTC_MSG;
  }
  else if(APP_REC_DTC_OVERHEAT == byte)
  {
    lastMsg = APP_OVERHEAT_DTC_MSG;
  }
  else if(APP_REC_OVERHEAT_DTC_REMOVER == byte)
  {
    lastMsg = APP_OVERHEAT_DTC_REMOVER;
  }
  else if(APP_REC_FAULT_DTC_REMOVER == byte)
  {
    lastMsg = APP_FAULT_DTC_REMOVER;
  }
  else if(APP_REC_COMM_LOST_DTC_REMOVER == byte)
  {
    lastMsg = APP_COMM_LOST_DTC_REMOVER;
  }
  else
  {
    lastMsg = APP_NO_MSG;
  }
  
  receiveData[0] = 0;
}


void APP_dtcRemover(void* ptr)
{
  uint8 sw1 = Read_Button(BUTTON_1_ID);
  uint8 sw2 = Read_Button(BUTTON_2_ID);
  if(PRESSED == sw1 && PRESSED == sw2)
  {
    if(state == APP_FAULT_DTC)
    {
      /* Send sw1 and sw2 pressed via CAN */
      sendData[0] = APP_SEND_SW1SW2;
      CAN_setMsgType(&msgSend);
      sendData[0] = 0;
      
      waitForDtcRaiseConfirm = 1;
    }
    else
    {
      
    }
  }
  else if(PRESSED == sw2)
  {
    if(state == APP_CONNECTION_LOST_DTC)
    {
      /* Send sw2 pressed via CAN */
      sendData[0] = APP_SEND_SW2;
      CAN_setMsgType(&msgSend);
      sendData[0] = 0;
      
      waitForDtcRaiseConfirm = 1;
    }
    else
    {
      
    }    
  }
  else if(PRESSED == sw1)
  {
    if(state == APP_OVERHEAT_DTC)
    {
      /* Send sw1 pressed via CAN */
      sendData[0] = APP_SEND_SW1;
      CAN_setMsgType(&msgSend);
      sendData[0] = 0;
      
      waitForDtcRaiseConfirm = 1;
    }
    else
    {
      
    }
  }
  else
  {
    
  }
}

void APP_dtcRemoverConfirm(void* ptr)
{
  if(waitForDtcRaiseConfirm)
  {
    if((APP_FAULT_DTC_REMOVER == lastMsg || APP_KEEP_ALIVE_MSG == lastMsg) && APP_FAULT_DTC == state)
    {
      waitForDtcRaiseConfirm = 0;
      state = APP_NORMAL;
      EEPROM_WriteWord(EEPROM_MAIN_BLOCK_0_ID, 2, APP_NORMAL);
    }
    else if((APP_COMM_LOST_DTC_REMOVER == lastMsg || APP_KEEP_ALIVE_MSG == lastMsg) && APP_CONNECTION_LOST_DTC == state)
    {
      waitForDtcRaiseConfirm = 0;
      state = APP_NORMAL;
      EEPROM_WriteWord(EEPROM_MAIN_BLOCK_0_ID, 2, APP_NORMAL);
    }
    else if((APP_OVERHEAT_DTC_REMOVER == lastMsg || APP_KEEP_ALIVE_MSG == lastMsg) && APP_OVERHEAT_DTC == state)
    {
      waitForDtcRaiseConfirm = 0;
      state = APP_NORMAL;
      EEPROM_WriteWord(EEPROM_MAIN_BLOCK_0_ID, 2, APP_NORMAL);
    }
    else
    {
      
    }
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
    }
    else if(APP_OVERHEAT == state || APP_OVERHEAT_DTC == state)
    {
        static uint8 last = WHITE_COMMAND;
        Write_All_Leds(last);
        last = ~last & WHITE_COMMAND;
    }
    else if(APP_NORMAL == state)
    {
        Write_All_Leds(ALL_OFF_COMMAND);
        Write_Led(GREEN_LED_ID, STD_HIGH);
    }
    else if(APP_CONNECTION_LOST == state || APP_CONNECTION_LOST_DTC == state)
    {
        Write_Led(RED_LED_ID, STD_LOW);
        Write_Led(GREEN_LED_ID, STD_LOW);
        Toggle_Led(BLUE_LED_ID);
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

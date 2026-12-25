/******************************************************************************
*
* Module: Timers
*
* File Name: Timers_Regs.h
*
* Description:  Header file for TM4C123GH6PM Microcontroller - Timer Registers
*
* Author: Team 3
******************************************************************************/

#ifndef TIMERS_REGS_H
#define TIMERS_REGS_H



#define CLEAR_REGISTER  (0x00000000UL)

#define TAMR_MASK       (0xFFFFFFFCUL)
#define TBMR_MASK       (0xFFFFFFFCUL)
// GPTMTAMR , GPTMTBMR
#define TAMIE           (5U)
#define TBMIE           (5U)
#define TACDIR          (4U)
#define TBCDIR          (4U)
// GPTMTCTL
#define TAEN            (0U)
#define TASTALL         (1U)
#define TBEN            (8U)
#define TBSTALL         (9U)
// GPTMIMR
#define TATOIM          (0U)
#define TBTOIM          (8U)
//GPTMRIS
#define TATORIS         (0U)
#define TBTORIS         (8U)
//GPTMMIS
#define TATOMIS         (0U)
#define TBTOMIS         (8U)
//GPTMICR
#define TATOCINT        (0U)
#define TBTOCINT        (8U)
/*
//GPTMTAILR,GPTMTBILR
#define FIRST_16_BITS_MASK
#define LAST_16_BITS_MASK
*/

#define TIMER0_BASE ((TimerRegisters_Type *)0x40030000UL)
#define TIMER1_BASE ((TimerRegisters_Type *)0x40031000UL)
#define TIMER2_BASE ((TimerRegisters_Type *)0x40032000UL)
#define TIMER3_BASE ((TimerRegisters_Type *)0x40033000UL)
#define TIMER4_BASE ((TimerRegisters_Type *)0x40034000UL)
#define TIMER5_BASE ((TimerRegisters_Type *)0x40035000UL)


typedef volatile uint32 Register_Type;

typedef volatile struct
{
  Register_Type GPTMCFG;
  Register_Type GPTMTAMR;
  Register_Type GPTMTBMR;
  Register_Type GPTMCTL;
  Register_Type GPTMSYNC;
  Register_Type RESERVED;
  Register_Type GPTMIMR; //
  Register_Type GPTMRIS; // GPTM Raw Interrupt Status Check For Polling
  Register_Type GPTMMIS; //GPTM Masked Interrupt Status 
  Register_Type GPTMICR; // GPTM Interrupt Clear
  Register_Type GPTMTAILR; //GPTM Timer A Interval Load 
  Register_Type GPTMTBILR; //GPTM Timer B Interval Load
  Register_Type GPTMTAMATCHR;
  Register_Type GPTMTBMATCHR;
  Register_Type GPTMTAPR; // GPTM Timer A Prescale 
  Register_Type GPTMTBPR; // GPTM Timer B Prescale
  Register_Type GPTMTAPMR;
  Register_Type GPTMTBPMR;
  Register_Type GPTMTAR; //GPTM Timer A 
  Register_Type GPTMTBR;//GPTM Timer B
  Register_Type GPTMTAV; //GPTM Timer A Value
  Register_Type GPTMTBV; //GPTM Timer B Value
  Register_Type GPTMRTCPD;
  Register_Type GPTMTAPS;
  Register_Type GPTMTBPS;
  Register_Type GPTMTAPV;
  Register_Type GPTMTBPV; //0x068
  //Register_Type GPTMPP; //GPTM Peripheral Properties 0xFC0
}TimerRegisters_Type;





#endif
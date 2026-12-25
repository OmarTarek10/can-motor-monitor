 /******************************************************************************
 *
 * Module: Dio
 *
 * File Name: Dio_Regs.h
 *
 * Description: Header file for TM4C123GH6PM Microcontroller - Dio Driver Registers
 *
 * Author: Ahmed Ehab El Gowely
 ******************************************************************************/

#ifndef DIO_REGS_H
#define DIO_REGS_H

#include "Std_Types.h"

#define PORT_A          (0U)
#define PORT_B          (1U)
#define PORT_C          (2U)
#define PORT_D          (3U)
#define PORT_E          (4U)
#define PORT_F          (5U)

#define PIN0            (0U)
#define PIN1            (1U)
#define PIN2            (2U)
#define PIN3            (3U)
#define PIN4            (4U)
#define PIN5            (5U)
#define PIN6            (6U)
#define PIN7            (7U)

#define PIN_A0	        (1U)
#define PIN_A1	        (2U)
#define PIN_A2	        (3U)
#define PIN_A3	        (4U)
#define PIN_A4	        (5U)
#define PIN_A5	        (6U)
#define PIN_A6	        (7U)
#define PIN_A7	        (8U)

#define PIN_B0	        (9U)
#define PIN_B1	        (10U)
#define PIN_B2	        (12U)
#define PIN_B3	        (13U)
#define PIN_B4	        (14U)
#define PIN_B5	        (15U)
#define PIN_B6	        (16U)
#define PIN_B7	        (16U)

#define PIN_C0	        (17U)
#define PIN_C1	        (18U)
#define PIN_C2	        (19U)
#define PIN_C3	        (20U)
#define PIN_C4	        (21U)
#define PIN_C5	        (22U)
#define PIN_C6	        (23U)
#define PIN_C7	        (24U)

#define PIN_D0	        (25U)
#define PIN_D1	        (26U)
#define PIN_D2	        (27U)
#define PIN_D3	        (28U)
#define PIN_D4	        (29U)
#define PIN_D5	        (30U)
#define PIN_D6	        (31U)
#define PIN_D7	        (32U)

#define PIN_E0	        (33U)
#define PIN_E1	        (34U)
#define PIN_E2	        (35U)
#define PIN_E3	        (36U)
#define PIN_E4	        (37U)
#define PIN_E5	        (38U)

#define PIN_F0	        (39U)
#define PIN_F1	        (40U)
#define PIN_F2	        (41U)
#define PIN_F3	        (42U)
#define PIN_F4	        (43U)


#define GPIO_PORTA_DATA_R       (*((volatile uint32 *)0x400043FC))
#define GPIO_PORTB_DATA_R       (*((volatile uint32 *)0x400053FC))
#define GPIO_PORTC_DATA_R       (*((volatile uint32 *)0x400063FC))
#define GPIO_PORTD_DATA_R       (*((volatile uint32 *)0x400073FC))
#define GPIO_PORTE_DATA_R       (*((volatile uint32 *)0x400243FC))
#define GPIO_PORTF_DATA_R       (*((volatile uint32 *)0x400253FC))

#define GPIO_PORTA_DIR_R        (*((volatile uint32 *)0x40004400))
#define GPIO_PORTB_DIR_R        (*((volatile uint32 *)0x40005400))
#define GPIO_PORTC_DIR_R        (*((volatile uint32 *)0x40006400))
#define GPIO_PORTD_DIR_R        (*((volatile uint32 *)0x40007400))
#define GPIO_PORTE_DIR_R        (*((volatile uint32 *)0x40024400))
#define GPIO_PORTF_DIR_R        (*((volatile uint32 *)0x40025400))
#endif /* DIO_REGS_H */

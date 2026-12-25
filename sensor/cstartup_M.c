/**************************************************
*
* This file contains an interrupt vector for Cortex-M written in C.
* The actual interrupt functions must be provided by the application developer.
*
* Copyright 2007 IAR Systems. All rights reserved.
*
* $Revision: 66254 $
*
**************************************************/

#pragma language=extended
#pragma segment="CSTACK"

extern void __iar_program_start( void );

extern void NMI_Handler( void );
extern void HardFault_Handler( void );
extern void MemManage_Handler( void );
extern void BusFault_Handler( void );
extern void UsageFault_Handler( void );
extern void SVC_Handler( void );
extern void DebugMon_Handler( void );
extern void PendSV_Handler( void );
extern void SysTick_Handler( void );
extern void Uart0_Handler(void);
extern void Uart1_Handler(void);
extern void Timer0A_Handler (void);
extern void Timer0B_Handler (void);
extern void Timer1A_Handler (void);
extern void Timer1B_Handler (void);
extern void Timer2A_Handler (void);
extern void Timer2B_Handler (void);
extern void Timer3A_Handler (void);
extern void Timer3B_Handler (void);
extern void Timer4A_Handler (void);
extern void Timer4B_Handler (void);
extern void Timer5A_Handler (void);
extern void Timer5B_Handler (void);
extern void SSI0_Handler (void);
extern void SSI1_Handler (void);
extern void SSI2_Handler (void);
extern void SSI3_Handler (void);

typedef void( *intfunc )( void );
typedef union { intfunc __fun; void * __ptr; } intvec_elem;

// The vector table is normally located at address 0.
// When debugging in RAM, it can be located in RAM, aligned to at least 2^6.
// If you need to define interrupt service routines,
// make a copy of this file and include it in your project.
// The name "__vector_table" has special meaning for C-SPY, which
// is where to find the SP start value.
// If vector table is not located at address 0, the user has to initialize
// the  NVIC vector table register (VTOR) before using interrupts.


#pragma location = ".intvec"
const intvec_elem __vector_table[] =
{
  { .__ptr = __sfe( "CSTACK" ) },
  __iar_program_start,
  
  NMI_Handler, /*2*/
  HardFault_Handler,/*3*/
  MemManage_Handler,/*4*/
  BusFault_Handler,/*5*/
  UsageFault_Handler,/*6*/
  0,/*7*/
  0,/*8*/
  0,/*9*/
  0,/*10*/
  SVC_Handler,/*11*/
  DebugMon_Handler,/*12*/
  0,/*13*/
  PendSV_Handler,/*14*/
  SysTick_Handler, /*15*/
  0,/*16*/ /*0*/
  0,/*17*/
  0,/*18*/
  0,/*19*/
  0, /*20*/
  Uart0_Handler,/*21*/
  Uart1_Handler,/*22*/
  0,//SSI0_Handler,/*23*/ //SSI0
  0,/*24*/
  0,/*25*/
  0,/*26*/
  0,/*27*/
  0,/*28*/
  0,/*29*/
  0,/*30*/
  0,/*31*/
  0,/*32*/
  0,/*33*/
  0,/*34*/
  Timer0A_Handler,/*35*/
  Timer0B_Handler,/*36*/
  Timer1A_Handler,/*37*/
  Timer1B_Handler,/*38*/
  Timer2A_Handler,/*39*/
  Timer2B_Handler,/*40*/
  0,/*41*/
  0,/*42*/
  0,/*43*/
  0,/*44*/
  0,/*45*/
  0,/*46*/
  0,/*47*/
  0,/*48*/
  0,/*49*/ //UART2
  0,//SSI1_Handler,/*50*/ //SSI1
  Timer3A_Handler,/*51*/
  Timer3B_Handler,/*52*/
  0,/*53*/
  0,/*54*/
  0,/*55*/
  0,/*56*/
  0,/*57*/
  0,/*58*/
  0,/*59*/
  0,/*60*/
  0,/*61*/
  0,/*62*/
  0,/*63*/
  0,/*64*/
  0,/*65*/
  0,/*66*/
  0,/*67*/
  0,/*68*/
  0,/*69*/
  0,/*70*/
  0,/*71*/
  0,/*72*/
  0,/*SSI2_Handler*//*73*/ //SSI2
  0,/*SSI3_Handler*//*74*/ //SSI3
  0,/*75*/ //UART3
  0,/*76*/ //UART4
  0,/*77*/ //UART5
  0,/*78*/ //UART6
  0,/*79*/ //UART7
  0,/*80*/
  0,/*81*/
  0,/*82*/
  0,/*83*/
  0,/*84*/
  0,/*85*/
  Timer4A_Handler,/*86*/
  Timer4B_Handler,/*87*/
  0,/*88*/
  0,/*89*/
  0,/*90*/
  0,/*91*/
  0,/*92*/
  0,/*93*/
  0,/*94*/
  0,/*95*/
  0,/*96*/
  0,/*97*/
  0,/*98*/
  0,/*99*/
  0,/*100*/
  0,/*101*/
  0,/*102*/
  0,/*103*/
  0,/*104*/
  0,/*105*/
  0,/*106*/
  0,/*107*/
  Timer5A_Handler,/*108*/
  Timer5B_Handler,/*109*/
  0,/*110*/ //WideTimer0A
  0,/*111*/
  0,/*112*/
  0,/*113*/
  0,/*114*/
  0,/*115*/
  0,/*116*/
  0,/*117*/
  0,/*118*/
  0,/*119*/
  0,/*120*/
  0,/*121*/ //32/64-Bit Timer 5B
  0,/*122*/
  0,/*123*/   
  0,/*124*/ 
  0,/*125*/ 
  0,/*126*/ 
  0,/*127*/ 
  0,/*128*/ 
  0,/*129*/
  0,/*130*/ 
  0,/*131*/ 
  0,/*132*/ 
  0,/*133*/ 
  0,/*134*/ 
  0,/*135*/ 
  0,/*136*/ 
  0,/*137*/ 
  0,/*138*/ 
  0,/*139*/
  0,/*140*/ 
  0,/*141*/ 
  0,/*142*/ 
  0,/*143*/ 
  0,/*144*/ 
  0,/*145*/ 
  0,/*146*/ 
  0,/*147*/ 
  0,/*148*/ 
  0,/*149*/ 
  0,/*150*/ 
  0,/*151*/
  0,/*152*/
  0,/*153*/ 
  0 /*154*/ /*138*/
};

#pragma call_graph_root = "interrupt"
__weak void NMI_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void HardFault_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void MemManage_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void BusFault_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void UsageFault_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void SVC_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void DebugMon_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void PendSV_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void SysTick_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void Uart0_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void Uart1_Handler( void ) { while (1) {} }

#pragma call_graph_root = "interrupt"
__weak void Timer0A_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void Timer0B_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void Timer1A_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void Timer1B_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void Timer2A_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void Timer2B_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void Timer3A_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void Timer3B_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void Timer4A_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void Timer4B_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void Timer5A_Handler( void ) { while (1) {} }
#pragma call_graph_root = "interrupt"
__weak void Timer5B_Handler( void ) { while (1) {} }


void __cmain( void );
__weak void __iar_init_core( void );
__weak void __iar_init_vfp( void );

#pragma required=__vector_table
void __iar_program_start( void )
{
  __iar_init_core();
  __iar_init_vfp();
  __cmain();
}

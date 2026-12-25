#include "tivac_regs.h"
#include "ecu1_app.h"
#include "Scheduler.h"
#include "pc.h"
#include "EEPROM.h"

void main()
{
  APP_init(NULL);

  Scheduler_Init();
  Start_Sch();
  
  while(1)
  {
    
  } 
}

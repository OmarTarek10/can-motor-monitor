#include "Scheduler.h"
#include "ecu2_app.h"

void main()
{   
  APP_init(NULL);
  
  Scheduler_Init();
  Start_Sch();
  
  while(1)
  {
    
  }
}

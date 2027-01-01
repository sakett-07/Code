#include "cmsis_os2.h" 
#include <stdint.h> 
volatile uint32_t tick_count, event_count, elapsed_ticks; 
 void EventTask(void *arg) 
{ 
    uint32_t prev = osKernelGetTickCount(); 
    while (1) 
    { 
        osDelay(500); 
        tick_count = osKernelGetTickCount(); 
        elapsed_ticks = tick_count - pre; 
        prev = tick_count; 
        event_count++; 
    } 
} 
  
int main(void) 
{ 
    osKernelInitialize(); 
    osThreadNew(EventTask, NULL, NULL); 
    osKernelStart(); 
    while (1); 
}

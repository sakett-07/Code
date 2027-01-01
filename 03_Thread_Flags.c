#include "stm32f10x.h" 
#include "cmsis_os2.h" 
 
osThreadId_t receiver_id; 
osThreadId_t sender_id; 
 
volatile int sent = 0; 
volatile int received = 0; 
 
// Task 1: Sender 
void Task1(void *argument) 
{ 
while(1) 
{ 
osDelay(1000); 
sent++; 
osThreadFlagsSet(receiver_id, 0x01); 
} 
} 
 
// Task 2: Receiver 
void Task2(void *argument) 
{ 
while(1) 
{ 
osThreadFlagsWait(0x01, osFlagsWaitAny, osWaitForever); 
received++; 
} 
} 
 
int main(void) 
{ 
SystemCoreClockUpdate(); 
osKernelInitialize(); 
 
receiver_id = osThreadNew(Task2, NULL, NULL); 
sender_id = osThreadNew(Task1, NULL, NULL); 
 
osKernelStart(); 
 
while(1); 
}

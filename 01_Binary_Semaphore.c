#include "cmsis_os2.h" 
#include <stddef.h> 
osSemaphoreId_t sem; 
volatile int counter = 0;  // Shared resource 
 
void Task1(void *arg) { 
    while (1) { 
        osSemaphoreAcquire(sem, osWaitForever); // Acquire 
        counter++; 
        osDelay(1000); 
        osSemaphoreRelease(sem);               // Release 
        osDelay(1000); 
    } 
} 
void Task2(void *arg) { 
    while (1) { 
        osSemaphoreAcquire(sem, osWaitForever); 
        counter++; 
        osDelay(1000); 
        osSemaphoreRelease(sem); 
        osDelay(1000); 
    } 
} 
int main(void) { 
    osKernelInitialize(); 
    sem = osSemaphoreNew(1, 1, NULL); // Binary semaphore 
    osThreadNew(Task1, NULL, NULL); 
    osThreadNew(Task2, NULL, NULL); 
    osKernelStart(); 
    while (1); 
}

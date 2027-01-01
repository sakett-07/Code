#include "stm32f10x.h" 
#include "cmsis_os2.h" 
 
void LED_Task(void *argument) 
{ 
    while(1) 
    { 
        GPIOA->ODR ^= (1 << 5); 
        osDelay(500); 
    } 
} 
 
int main(void) 
{ 
    RCC->APB2ENR |= (1 << 2); 
    GPIOA->CRL &= ~(0xF << 20); 
    GPIOA->CRL |= (0x2 << 20); 
 
    osKernelInitialize(); 
    osThreadNew(LED_Task, NULL, NULL); 
    osKernelStart(); 
 
    while(1); 
}
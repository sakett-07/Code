#include "stm32f10x.h"

volatile int count = 0;

// SysTick Interrupt
void SysTick_Handler(void)
{
    count++;

    if(count >= 500)
    {
        GPIOA->ODR ^= (1U << 5);

        count = 0;
    }
}

int main(void)
{
    // Enable GPIOA clock
    RCC->APB2ENR |= (1U << 2);

    // Configure PA5 as output
    GPIOA->CRL &= ~(0xFU << 20);
    GPIOA->CRL |=  (0x2U << 20);

    // Configure SysTick timer
    SysTick_Config(8000);

    while(1)
    {
    }
}

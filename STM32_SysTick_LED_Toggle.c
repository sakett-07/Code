#include "stm32f10x.h"

// INITIALIZATION

void GPIO_Init(void)
{
    RCC->APB2ENR |= (1 << 2);

    GPIOA->CRL &= ~(0xF << 20);

    GPIOA->CRL |= (0x2 << 20);
}

void SysTick_Init(void)
{
    SysTick_Config(72000);
}

// INTERRUPT

void SysTick_Handler(void)
{
    GPIOA->ODR ^= (1 << 5);
}

// MAIN PROGRAM

int main(void)
{
    GPIO_Init();

    SysTick_Init();

    while(1)
    {
    }
}

#include "stm32f10x.h"

// GPIO INITIALIZATION

void GPIO_Init(void)
{
    // Enable GPIOA clock
    RCC->APB2ENR |= (1 << 2);

    // Configure PA0 as Alternate Function Push-Pull
    GPIOA->CRL &= ~(0xF << 0);
    GPIOA->CRL |=  (0xB << 0);
}

// PWM INITIALIZATION

void PWM_Init(void)
{
    // Enable TIM2 clock
    RCC->APB1ENR |= (1 << 0);

    // Set timer frequency
    TIM2->PSC = 7;                //Prescaler(It divides the incoming timer clock (72MHz/7+1))
    TIM2->ARR = 999;              //Auto-Reload Register

    // Set PWM mode 1
    TIM2->CCMR1 |= (6 << 4);

    // Enable preload
    TIM2->CCMR1 |= (1 << 3);

    // Set initial duty cycle to 50%
    TIM2->CCR1 = 500;               // Duty Cycle = (CCR1/(ARR+1))*100

    // Enable TIM2 Channel 1
    TIM2->CCER |= (1 << 0);

    // Enable timer
    TIM2->CR1 |= (1 << 7);
    TIM2->EGR |= (1 << 0);
    TIM2->CR1 |= (1 << 0);
}

// MAIN PROGRAM

int main(void)

{
    GPIO_Init();

    PWM_Init();

    while(1)
    {
    }
}

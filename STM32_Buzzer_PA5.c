#include "stm32f10x.h"

void delay(void)
{
    int i;
    for(i = 0; i < 500000; i++);
}

int main(void)
{
    // Enable GPIOA clock
    RCC->APB2ENR |= (1 << 2);

    // Configure PA5 as output push-pull
    GPIOA->CRL &= ~(0xF << 20);
    GPIOA->CRL |=  (0x2 << 20);

    while(1)
    {
        // Buzzer ON
        GPIOA->BSRR = (1 << 5);
        delay();

        // Buzzer OFF
        GPIOA->BRR = (1 << 5);
        delay();
    }

}

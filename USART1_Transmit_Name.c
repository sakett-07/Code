#include "stm32f10x.h"

int main(void)
{
    unsigned int i;
    char name[] = "Sanket\r\n";

    // Enable GPIOA and USART1 clocks
    RCC->APB2ENR |= (1U << 2) | (1U << 14);

    // Configure PA9 as Alternate Function Push-Pull
    GPIOA->CRH &= ~(0xFU << 4);
    GPIOA->CRH |=  (0xBU << 4);

    // Set baud rate to 9600 (8 MHz USART clock)
    USART1->BRR = 0x0341;

    // Enable USART and transmitter
    USART1->CR1 |= (1U << 13) | (1U << 3);

    while(1)
    {
        // Transmit the name Sanket
        for(i = 0; name[i] != '\0'; i++)
        {
            // Wait until transmit register is empty
            while(!(USART1->SR & (1U << 7)));

            // Send one character
            USART1->DR = name[i];
        }

        // Small delay between messages
        for(volatile unsigned int j = 0; j < 500000; j++)
        {
        }
    }
}

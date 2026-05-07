#include "board.h"
#include "stm32f103xb.h"

void Board_DelayCycles(volatile uint32_t cycles)
{
    while (cycles--) { __NOP(); }
}

void Board_Init(void)
{
    /* Enable GPIOA, GPIOC, AFIO, USART1 clocks */
    RCC->APB2ENR |= (1UL << 0) | (1UL << 2) | (1UL << 4) | (1UL << 14);

    /* PC13 output push-pull 2MHz (Blue Pill LED) */
    GPIOC->CRH &= ~(0xFUL << 20);
    GPIOC->CRH |=  (0x2UL << 20);

    /* PA9 USART1_TX alternate push-pull 50MHz */
    GPIOA->CRH &= ~(0xFUL << 4);
    GPIOA->CRH |=  (0xBUL << 4);

    /* USART1 @72MHz, 115200 baud */
    USART1->BRR = 0x271;
    USART1->CR1 = (1UL << 13) | (1UL << 3);
}

void Board_LedToggle(void)
{
    if (GPIOC->ODR & (1UL << 13)) {
        GPIOC->BRR = (1UL << 13);
    } else {
        GPIOC->BSRR = (1UL << 13);
    }
}

void Board_UartWrite(const char *s)
{
    while (*s != '\0') {
        while ((USART1->SR & (1UL << 7)) == 0UL) {}
        USART1->DR = (uint32_t)(uint8_t)*s++;
    }
}

#include "system_stm32f1xx.h"
#include "stm32f103xb.h"

uint32_t SystemCoreClock = 8000000UL;

void SystemInit(void)
{
    RCC->CR |= (1UL << 16);                 /* HSE ON */
    while ((RCC->CR & (1UL << 17)) == 0UL) {}

    RCC->CFGR &= ~(0xFUL << 18);
    RCC->CFGR |= (0x7UL << 18);             /* PLL x9 */
    RCC->CFGR |= (1UL << 16);               /* PLL source = HSE */

    RCC->CR |= (1UL << 24);                 /* PLL ON */
    while ((RCC->CR & (1UL << 25)) == 0UL) {}

    RCC->CFGR &= ~(0x3UL << 0);
    RCC->CFGR |= (0x2UL << 0);              /* SYSCLK = PLL */
    while (((RCC->CFGR >> 2) & 0x3UL) != 0x2UL) {}

    SystemCoreClock = 72000000UL;
}

void SystemCoreClockUpdate(void)
{
    SystemCoreClock = 72000000UL;
}

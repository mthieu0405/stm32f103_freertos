#ifndef STM32F103XB_H
#define STM32F103XB_H

#include <stdint.h>

#define __IO volatile

typedef struct
{
    __IO uint32_t CR;
    __IO uint32_t CFGR;
    __IO uint32_t CIR;
    __IO uint32_t APB2RSTR;
    __IO uint32_t APB1RSTR;
    __IO uint32_t AHBENR;
    __IO uint32_t APB2ENR;
    __IO uint32_t APB1ENR;
    __IO uint32_t BDCR;
    __IO uint32_t CSR;
} RCC_TypeDef;

typedef struct
{
    __IO uint32_t CRL;
    __IO uint32_t CRH;
    __IO uint32_t IDR;
    __IO uint32_t ODR;
    __IO uint32_t BSRR;
    __IO uint32_t BRR;
    __IO uint32_t LCKR;
} GPIO_TypeDef;

typedef struct
{
    __IO uint32_t SR;
    __IO uint32_t DR;
    __IO uint32_t BRR;
    __IO uint32_t CR1;
    __IO uint32_t CR2;
    __IO uint32_t CR3;
    __IO uint32_t GTPR;
} USART_TypeDef;

#define PERIPH_BASE        (0x40000000UL)
#define APB1PERIPH_BASE    PERIPH_BASE
#define APB2PERIPH_BASE    (PERIPH_BASE + 0x00010000UL)
#define AHBPERIPH_BASE     (PERIPH_BASE + 0x00020000UL)

#define RCC_BASE           (AHBPERIPH_BASE + 0x00001000UL)
#define GPIOA_BASE         (APB2PERIPH_BASE + 0x00000800UL)
#define GPIOC_BASE         (APB2PERIPH_BASE + 0x00001000UL)
#define USART1_BASE        (APB2PERIPH_BASE + 0x00003800UL)

#define RCC                ((RCC_TypeDef *) RCC_BASE)
#define GPIOA              ((GPIO_TypeDef *) GPIOA_BASE)
#define GPIOC              ((GPIO_TypeDef *) GPIOC_BASE)
#define USART1             ((USART_TypeDef *) USART1_BASE)

static inline void __enable_irq(void) { __asm volatile ("cpsie i" : : : "memory"); }
static inline void __disable_irq(void) { __asm volatile ("cpsid i" : : : "memory"); }
static inline void __NOP(void) { __asm volatile ("nop"); }

#endif

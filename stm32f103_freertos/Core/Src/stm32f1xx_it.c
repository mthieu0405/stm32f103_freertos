#include "stm32f1xx_it.h"
#include "FreeRTOS.h"
#include "task.h"

/* FreeRTOS Cortex-M3 port ISR (defined in FreeRTOS portable layer). */
extern void xPortSysTickHandler( void );

void NMI_Handler(void) {}

void HardFault_Handler(void)
{
    for (;;) {}
}

void MemManage_Handler(void)
{
    for (;;) {}
}

void BusFault_Handler(void)
{
    for (;;) {}
}

void UsageFault_Handler(void)
{
    for (;;) {}
}

void DebugMon_Handler(void) {}

void SysTick_Handler(void)
{
    if (xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED) {
        xPortSysTickHandler();
    }
}

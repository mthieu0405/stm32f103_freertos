#include "stm32f103xb.h"
#include "board.h"
#include "app.h"
#include "FreeRTOS.h"
#include "task.h"

void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask;
    (void)pcTaskName;
    __disable_irq();
    for (;;) {}
}

void vApplicationMallocFailedHook(void)
{
    __disable_irq();
    for (;;) {}
}

int main(void)
{
    Board_Init();
    Board_UartWrite("Boot STM32F103 + FreeRTOS\r\n");

    App_Init();
    vTaskStartScheduler();

    __disable_irq();
    for (;;) {}
}

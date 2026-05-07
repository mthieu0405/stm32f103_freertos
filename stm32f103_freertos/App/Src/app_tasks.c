#include "app.h"
#include "board.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include <stdio.h>

static QueueHandle_t sCounterQueue;

static void LedTask(void *arg)
{
    (void)arg;
    for (;;) {
        Board_LedToggle();
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

static void ProducerTask(void *arg)
{
    (void)arg;
    uint32_t n = 0;
    for (;;) {
        xQueueSend(sCounterQueue, &n, portMAX_DELAY);
        n++;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

static void ConsumerTask(void *arg)
{
    (void)arg;
    char msg[48];
    uint32_t rx = 0;
    for (;;) {
        if (xQueueReceive(sCounterQueue, &rx, portMAX_DELAY) == pdPASS) {
            (void)snprintf(msg, sizeof(msg), "Queue rx: %lu\r\n", (unsigned long)rx);
            Board_UartWrite(msg);
        }
    }
}

static void HeartbeatTask(void *arg)
{
    (void)arg;
    for (;;) {
        Board_UartWrite("FreeRTOS heartbeat\r\n");
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void App_Init(void)
{
    sCounterQueue = xQueueCreate(8, sizeof(uint32_t));
    configASSERT(sCounterQueue != NULL);

    xTaskCreate(LedTask, "led", 128, NULL, tskIDLE_PRIORITY + 1, NULL);
    xTaskCreate(ProducerTask, "prod", 192, NULL, tskIDLE_PRIORITY + 2, NULL);
    xTaskCreate(ConsumerTask, "cons", 192, NULL, tskIDLE_PRIORITY + 2, NULL);
    xTaskCreate(HeartbeatTask, "hb", 192, NULL, tskIDLE_PRIORITY + 1, NULL);
}

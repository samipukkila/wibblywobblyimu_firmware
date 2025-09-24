#include "main.h"
#include "can.h"
#include "dma.h"
#include "spi.h"
#include "tim.h"
#include "gpio.h"
#include <FreeRTOS.h>
#include <task.h>

void SystemClock_Config(void);

static StaticTask_t InitTask_TCB;
static StackType_t InitTask_stack[configMINIMAL_STACK_SIZE];

static StaticTask_t ExampleTask_TCB;
static StackType_t ExampleTask_stack[configMINIMAL_STACK_SIZE];

void ExampleTask(void *parameters)
{
    (void)parameters;

    while (1)
    {
        vTaskDelay(100);
    }
}

void InitTask(void *parameters)
{
    (void)parameters;

    (void)xTaskCreateStatic(ExampleTask, "ExampleTask", configMINIMAL_STACK_SIZE,
                            NULL, 1u, &(ExampleTask_stack[0]),
                            &(ExampleTask_TCB));

    vTaskDelete(NULL);
}

int main(void)
{
    HAL_Init();
    SystemClock_Config();

    MX_GPIO_Init();
    MX_DMA_Init();
    MX_CAN_Init();
    MX_SPI1_Init();
    MX_TIM2_Init();

    (void)xTaskCreateStatic(InitTask, "InitTask", configMINIMAL_STACK_SIZE,
                            NULL, 0u, &(InitTask_stack[0]),
                            &(InitTask_TCB));
    vTaskStartScheduler();

    while (1)
    {
    }
}

#include "main.h"

#include <FreeRTOS.h>
#include <task.h>

#include "can.h"
#include "dma.h"
#include "execution_analyzer.h"
#include "gpio.h"
#include "spi.h"
#include "tim.h"

void SystemClock_Config(void);

static StaticTask_t InitTask_TCB;
static StackType_t InitTask_stack[configMINIMAL_STACK_SIZE];

static StaticTask_t ExampleTask_TCB;
static StackType_t ExampleTask_stack[configMINIMAL_STACK_SIZE];

void ExampleTask(void *parameters) {
  (void)parameters;

  execution_analyzer_t analyzer = EXECUTION_ANALYZER_INIT;
  uint32_t periodicity[10] = {0u};
  (void)periodicity;
  uint8_t index = 0;

  while (1) {
    (void)ExecutionAnalyzer_Begin(&analyzer);

    vTaskDelay(pdMS_TO_TICKS(50));

    (void)ExecutionAnalyzer_End(&analyzer);
    periodicity[index] = ExecutionAnalyzer_GetLastPeriodicity(&analyzer);
    index = (index + 1) % 10;
  }
}

void InitTask(void *parameters) {
  (void)parameters;

  (void)xTaskCreateStatic(ExampleTask, "ExampleTask", configMINIMAL_STACK_SIZE,
                          NULL, 1u, &(ExampleTask_stack[0]),
                          &(ExampleTask_TCB));

  vTaskDelete(NULL);
}

int main(void) {
  HAL_Init();
  SystemClock_Config();

  MX_GPIO_Init();
  MX_DMA_Init();
  MX_CAN_Init();
  MX_SPI1_Init();
  MX_TIM2_Init();

  HAL_TIM_Base_Start(&htim2);

  (void)xTaskCreateStatic(InitTask, "InitTask", configMINIMAL_STACK_SIZE, NULL,
                          0u, &(InitTask_stack[0]), &(InitTask_TCB));
  vTaskStartScheduler();

  while (1) {
  }
}

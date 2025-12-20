#include "main.h"

#include <FreeRTOS.h>
#include <task.h>

#include "can.h"
#include "dma.h"
#include "freertosgen_signals.h"
#include "freertosgen_tasks.h"
#include "gpio.h"
#include "spi.h"
#include "tim.h"

void SystemClock_Config(void);

static StaticTask_t InitTask_TCB;
static StackType_t InitTask_stack[configMINIMAL_STACK_SIZE];

void InitTask(void *parameters) {
  (void)parameters;

  __HAL_DBGMCU_FREEZE_TIM1();
  __HAL_DBGMCU_FREEZE_TIM2();
  __HAL_DBGMCU_FREEZE_TIM3();

  FreertosSignalling_Init();
  CreateInitStartTasks();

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
  MX_TIM3_Init();

  HAL_TIM_Base_Start(&htim2);
  HAL_TIM_Base_Start(&htim3);

  (void)xTaskCreateStatic(InitTask, "InitTask", configMINIMAL_STACK_SIZE, NULL,
                          0u, &(InitTask_stack[0]), &(InitTask_TCB));
  vTaskStartScheduler();

  while (1) {
  }
}

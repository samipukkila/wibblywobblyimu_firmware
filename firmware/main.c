#include "main.h"

#include <FreeRTOS.h>
#include <task.h>

#include "can.h"
#include "communication_tasks.h"
#include "dma.h"
#include "execution_analyzer.h"
#include "gpio.h"
#include "imu_tasks.h"
#include "spi.h"
#include "tim.h"

void SystemClock_Config(void);

static StaticTask_t InitTask_TCB;
static StackType_t InitTask_stack[configMINIMAL_STACK_SIZE];

void InitTask(void *parameters) {
  (void)parameters;

  ImuTasks_Init();
  CommunicationTasks_Init();

  ImuTasks_CreateAndStartTasks();
  CommunicationTasks_CreateAndStartTasks();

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

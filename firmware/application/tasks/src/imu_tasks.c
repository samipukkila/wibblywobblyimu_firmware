#include "imu_tasks.h"

#include "FreeRTOS.h"
#include "imu_driver.h"
#include "task.h"
#include "task_priorities.h"

#define MEASURE_STACK_SIZE (configMINIMAL_STACK_SIZE * 2)
#define IMU_MEASUREMENTS_QUEUE_LENGTH 1u

static StaticTask_t ImuTasks_Measure_TCB;
static StackType_t ImuTasks_Measure_stack[MEASURE_STACK_SIZE];

QueueHandle_t g_imu_measurements_queue;
static StaticQueue_t s_imu_measurements_queue_data;
static uint8_t s_measurements_queue_storage[IMU_MEASUREMENTS_QUEUE_LENGTH *
                                            sizeof(imu_output_t)];

void ImuTasks_Init(void) {
  g_imu_measurements_queue = xQueueCreateStatic(
      IMU_MEASUREMENTS_QUEUE_LENGTH, sizeof(imu_output_t),
      s_measurements_queue_storage, &s_imu_measurements_queue_data);

  (void)ImuDriver_Init();
}

void ImuTasks_Measure(void *parameters) {
  (void)parameters;

  while (1) {
    imu_output_t imu_data = ImuDriver_WaitForData();
    xQueueSendToBack(g_imu_measurements_queue, &imu_data, portMAX_DELAY);
  }
}

void ImuTasks_CreateAndStartTasks(void) {
  (void)xTaskCreateStatic(
      ImuTasks_Measure, "ImuTasks_Measure", MEASURE_STACK_SIZE, NULL,
      IMU_TASK_PRIORITY, &(ImuTasks_Measure_stack[0]), &(ImuTasks_Measure_TCB));
}

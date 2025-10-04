#include "can_tasks.h"

#include "FreeRTOS.h"
#include "can_hal.h"
#include "can_msg_sender.h"
#include "imu_tasks.h"
#include "task.h"
#include "task_priorities.h"

#define SEND_IMU_DATA_STACK_SIZE (configMINIMAL_STACK_SIZE * 2)
#define SEND_IMU_DELAY_STACK_SIZE (configMINIMAL_STACK_SIZE * 2)

static StaticTask_t s_SendImuData_TCB;
static StackType_t s_SendImuData_stack[SEND_IMU_DATA_STACK_SIZE];

static StaticTask_t s_SendImuDelay_TCB;
static StackType_t s_SendImuDelay_stack[SEND_IMU_DELAY_STACK_SIZE];

void CanTasks_Init(void) { (void)CanHal_Init(); }

void CanTasks_SendImuData(void *parameters) {
  (void)parameters;

  while (1) {
    imu_output_t imu_data = {0};
    (void)xQueueReceive(g_imu_measurements_queue, &imu_data, portMAX_DELAY);
    (void)CanMsgSender_SendImuData(&imu_data);
  }
}

void CanTasks_SendImuDelay(void *parameters) {
  (void)parameters;

  while (1) {
    (void)CanMsgSender_SendImuDelayData();
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void CanTasks_CreateAndStartTasks(void) {
  (void)xTaskCreateStatic(CanTasks_SendImuData, "CanTasks_SendImuData",
                          SEND_IMU_DATA_STACK_SIZE, NULL,
                          IMU_READOUT_SEND_TASK_PRIORITY,
                          &(s_SendImuData_stack[0]), &(s_SendImuData_TCB));

  (void)xTaskCreateStatic(CanTasks_SendImuDelay, "CanTasks_SendImuDelay",
                          SEND_IMU_DELAY_STACK_SIZE, NULL,
                          IMU_DELAY_SEND_TASK_PRIORITY,
                          &(s_SendImuDelay_stack[0]), &(s_SendImuDelay_TCB));
}

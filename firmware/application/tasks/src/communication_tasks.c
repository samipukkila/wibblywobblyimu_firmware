#include "communication_tasks.h"

#include "FreeRTOS.h"
#include "can_hal.h"
#include "can_msg_sender.h"
#include "imu_tasks.h"
#include "task.h"
#include "task_priorities.h"

#define COMMUNICATIONTASKS_SEND_IMU_DATA_STACK_SIZE \
  (configMINIMAL_STACK_SIZE * 2)

static StaticTask_t CommunicationTasks_SendImuData_TCB;
static StackType_t CommunicationTasks_SendImuData_stack
    [COMMUNICATIONTASKS_SEND_IMU_DATA_STACK_SIZE];

void CommunicationTasks_Init(void) { (void)CanHal_Init(); }

void CommunicationTasks_SendImuData(void *parameters) {
  (void)parameters;

  while (1) {
    imu_output_t imu_data = {0};
    (void)xQueueReceive(g_imutasks_measurements_queue, &imu_data,
                        portMAX_DELAY);
    (void)CanMsgSender_SendImuData(&imu_data);
  }
}

void CommunicationTasks_CreateAndStartTasks(void) {
  (void)xTaskCreateStatic(
      CommunicationTasks_SendImuData, "CommunicationTasks_SendImuData",
      COMMUNICATIONTASKS_SEND_IMU_DATA_STACK_SIZE, NULL,
      COMMUNICATION_TASK_PRIORITY, &(CommunicationTasks_SendImuData_stack[0]),
      &(CommunicationTasks_SendImuData_TCB));
}
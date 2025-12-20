#include "freertosgen_tasks.h"

#include "FreeRTOS.h"
#include "task.h"

TaskHandle_t g_Can_PublishImuPhysical_handle;
StaticTask_t g_Can_PublishImuPhysical_task_buffer;
StackType_t g_Can_PublishImuPhysical_stack[240];

TaskHandle_t g_Can_PublishImuDelay_handle;
StaticTask_t g_Can_PublishImuDelay_task_buffer;
StackType_t g_Can_PublishImuDelay_stack[240];

TaskHandle_t g_Imu_DelayMonitor_handle;
StaticTask_t g_Imu_DelayMonitor_task_buffer;
StackType_t g_Imu_DelayMonitor_stack[240];

TaskHandle_t g_Imu_Raw2Physical_handle;
StaticTask_t g_Imu_Raw2Physical_task_buffer;
StackType_t g_Imu_Raw2Physical_stack[240];

TaskHandle_t g_Can_Manager_handle;
StaticTask_t g_Can_Manager_task_buffer;
StackType_t g_Can_Manager_stack[120];

TaskHandle_t g_StatusLedUpdate_handle;
StaticTask_t g_StatusLedUpdate_task_buffer;
StackType_t g_StatusLedUpdate_stack[120];

void Can_PublishImuPhysical(void *parameters);
void Can_PublishImuPhysical_Init(void);
static void Can_PublishImuPhysical_Create(void) {
  g_Can_PublishImuPhysical_handle = xTaskCreateStatic(
      Can_PublishImuPhysical, "Can_PublishImuPhysical", 240, NULL, 3,
      g_Can_PublishImuPhysical_stack, &g_Can_PublishImuPhysical_task_buffer);
}

void Can_PublishImuDelay(void *parameters);
void Can_PublishImuDelay_Init(void);
static void Can_PublishImuDelay_Create(void) {
  g_Can_PublishImuDelay_handle = xTaskCreateStatic(
      Can_PublishImuDelay, "Can_PublishImuDelay", 240, NULL, 2,
      g_Can_PublishImuDelay_stack, &g_Can_PublishImuDelay_task_buffer);
}

void Imu_DelayMonitor(void *parameters);
void Imu_DelayMonitor_Init(void);
static void Imu_DelayMonitor_Create(void) {
  g_Imu_DelayMonitor_handle = xTaskCreateStatic(
      Imu_DelayMonitor, "Imu_DelayMonitor", 240, NULL, 2,
      g_Imu_DelayMonitor_stack, &g_Imu_DelayMonitor_task_buffer);
}

void Imu_Raw2Physical(void *parameters);
void Imu_Raw2Physical_Init(void);
static void Imu_Raw2Physical_Create(void) {
  g_Imu_Raw2Physical_handle = xTaskCreateStatic(
      Imu_Raw2Physical, "Imu_Raw2Physical", 240, NULL, 4,
      g_Imu_Raw2Physical_stack, &g_Imu_Raw2Physical_task_buffer);
}

void Can_Manager(void *parameters);
void Can_Manager_Init(void);
static void Can_Manager_Create(void) {
  g_Can_Manager_handle =
      xTaskCreateStatic(Can_Manager, "Can_Manager", 120, NULL, 2,
                        g_Can_Manager_stack, &g_Can_Manager_task_buffer);
}

void StatusLedUpdate(void *parameters);
void StatusLedUpdate_Init(void);
static void StatusLedUpdate_Create(void) {
  g_StatusLedUpdate_handle = xTaskCreateStatic(
      StatusLedUpdate, "StatusLedUpdate", 120, NULL, 2, g_StatusLedUpdate_stack,
      &g_StatusLedUpdate_task_buffer);
}

void CreateInitStartTasks(void) {
  Can_PublishImuPhysical_Init();
  Can_PublishImuDelay_Init();
  Imu_DelayMonitor_Init();
  Imu_Raw2Physical_Init();
  Can_Manager_Init();
  StatusLedUpdate_Init();

  Can_PublishImuPhysical_Create();
  Can_PublishImuDelay_Create();
  Imu_DelayMonitor_Create();
  Imu_Raw2Physical_Create();
  Can_Manager_Create();
  StatusLedUpdate_Create();
}
#include "status_led_tasks.h"

#include "FreeRTOS.h"
#include "can_hal.h"
#include "status_led.h"
#include "task.h"
#include "task_priorities.h"

#define UPDATE_TASK_STACK_SIZE (configMINIMAL_STACK_SIZE)

static StaticTask_t s_UpdateTask_TCB;
static StackType_t s_UpdateTask_stack[UPDATE_TASK_STACK_SIZE];

void StatusLedTasks_Init(void) { StatusLed_SetPattern(STATUS_LED_PATTERN_OFF); }

void StatusLedTasks_Update(void *parameters) {
  (void)parameters;

  while (1) {
    if (!CanHal_BusIsHealthy()) {
      StatusLed_SetPattern(STATUS_LED_PATTERN_BLINK_SLOW);
    } else {
      StatusLed_SetPattern(STATUS_LED_PATTERN_CONSTANT);
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void StatusLedTasks_CreateAndStartTasks(void) {
  (void)xTaskCreateStatic(StatusLedTasks_Update, "StatusLedTasks_Update",
                          UPDATE_TASK_STACK_SIZE, NULL,
                          STATUS_LED_TASK_PRIORITY, &(s_UpdateTask_stack[0]),
                          &(s_UpdateTask_TCB));
}

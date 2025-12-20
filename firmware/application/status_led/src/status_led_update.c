#include "status_led_update.h"

#include "FreeRTOS.h"
#include "StatusLedUpdate_signals.h"
#include "status_led.h"
#include "task.h"

void StatusLedUpdate_Init(void) {
  StatusLed_SetPattern(STATUS_LED_PATTERN_OFF);
}

void StatusLedUpdate(void *parameters) {
  (void)parameters;

  while (1) {
    can_bus_status_t can_bus_status;
    StatusLedUpdate_CanBusStatus_peek_block(&can_bus_status);
    if (can_bus_status == CAN_BUS_STATUS_OK) {
      StatusLed_SetPattern(STATUS_LED_PATTERN_CONSTANT);
    } else {
      StatusLed_SetPattern(STATUS_LED_PATTERN_BLINK_SLOW);
    }
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

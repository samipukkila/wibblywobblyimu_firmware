#include "StatusLedUpdate_signals.h"

#include "freertosgen_signals.h"

bool StatusLedUpdate_CanBusStatus_peek_block(can_bus_status_t* out_value) {
  BaseType_t retval =
      xQueuePeek(g_CanBusStatus_queue, out_value, portMAX_DELAY);
  return pdPASS == retval;
}
bool StatusLedUpdate_CanBusStatus_peek_timeout(can_bus_status_t* out_value,
                                               uint32_t timeout_ms) {
  BaseType_t retval =
      xQueuePeek(g_CanBusStatus_queue, out_value, pdMS_TO_TICKS(timeout_ms));
  return pdPASS == retval;
}
bool StatusLedUpdate_CanBusStatus_pop_block(can_bus_status_t* out_value) {
  BaseType_t retval =
      xQueueReceive(g_CanBusStatus_queue, out_value, portMAX_DELAY);
  return pdPASS == retval;
}
bool StatusLedUpdate_CanBusStatus_pop_timeout(can_bus_status_t* out_value,
                                              uint32_t timeout_ms) {
  BaseType_t retval =
      xQueueReceive(g_CanBusStatus_queue, out_value, pdMS_TO_TICKS(timeout_ms));
  return pdPASS == retval;
}

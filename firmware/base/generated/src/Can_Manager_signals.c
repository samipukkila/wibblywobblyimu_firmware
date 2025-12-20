#include "Can_Manager_signals.h"

#include "freertosgen_signals.h"

bool Can_Manager_CanBusStatus_write_block(can_bus_status_t value) {
  BaseType_t retval = xQueueSend(g_CanBusStatus_queue, &value, portMAX_DELAY);
  return pdPASS == retval;
}
bool Can_Manager_CanBusStatus_write_timeout(can_bus_status_t value,
                                            uint32_t timeout_ms) {
  BaseType_t retval =
      xQueueSend(g_CanBusStatus_queue, &value, pdMS_TO_TICKS(timeout_ms));
  return pdPASS == retval;
}
bool Can_Manager_CanBusStatus_write_force(can_bus_status_t value) {
  BaseType_t retval = xQueueOverwrite(g_CanBusStatus_queue, &value);
  return pdPASS == retval;
}

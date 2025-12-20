#include "can_manager.h"

#include "Can_Manager_signals.h"
#include "can_hal.h"

void Can_Manager_Init(void) { (void)CanHal_Init(); }

void Can_Manager(void *parameters) {
  (void)parameters;

  while (1) {
    const bool bus_health = CanHal_BusIsHealthy();
    const can_bus_status_t status =
        bus_health ? CAN_BUS_STATUS_OK : CAN_BUS_STATUS_ERROR;
    (void)Can_Manager_CanBusStatus_write_force(status);

    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

#include "Can_PublishImuPhysical_signals.h"

#include "freertosgen_signals.h"

bool Can_PublishImuPhysical_ImuPhysical_peek_block(imu_float_t* out_value) {
  BaseType_t retval = xQueuePeek(g_ImuPhysical_queue, out_value, portMAX_DELAY);
  return pdPASS == retval;
}
bool Can_PublishImuPhysical_ImuPhysical_peek_timeout(imu_float_t* out_value,
                                                     uint32_t timeout_ms) {
  BaseType_t retval =
      xQueuePeek(g_ImuPhysical_queue, out_value, pdMS_TO_TICKS(timeout_ms));
  return pdPASS == retval;
}
bool Can_PublishImuPhysical_ImuPhysical_pop_block(imu_float_t* out_value) {
  BaseType_t retval =
      xQueueReceive(g_ImuPhysical_queue, out_value, portMAX_DELAY);
  return pdPASS == retval;
}
bool Can_PublishImuPhysical_ImuPhysical_pop_timeout(imu_float_t* out_value,
                                                    uint32_t timeout_ms) {
  BaseType_t retval =
      xQueueReceive(g_ImuPhysical_queue, out_value, pdMS_TO_TICKS(timeout_ms));
  return pdPASS == retval;
}

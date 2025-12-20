#include "Imu_Raw2Physical_signals.h"

#include "freertosgen_signals.h"

bool Imu_Raw2Physical_ImuRaw_peek_block(imu_raw_t* out_value) {
  BaseType_t retval = xQueuePeek(g_ImuRaw_queue, out_value, portMAX_DELAY);
  return pdPASS == retval;
}
bool Imu_Raw2Physical_ImuRaw_peek_timeout(imu_raw_t* out_value,
                                          uint32_t timeout_ms) {
  BaseType_t retval =
      xQueuePeek(g_ImuRaw_queue, out_value, pdMS_TO_TICKS(timeout_ms));
  return pdPASS == retval;
}
bool Imu_Raw2Physical_ImuRaw_pop_block(imu_raw_t* out_value) {
  BaseType_t retval = xQueueReceive(g_ImuRaw_queue, out_value, portMAX_DELAY);
  return pdPASS == retval;
}
bool Imu_Raw2Physical_ImuRaw_pop_timeout(imu_raw_t* out_value,
                                         uint32_t timeout_ms) {
  BaseType_t retval =
      xQueueReceive(g_ImuRaw_queue, out_value, pdMS_TO_TICKS(timeout_ms));
  return pdPASS == retval;
}

bool Imu_Raw2Physical_ImuPhysical_write_block(imu_float_t value) {
  BaseType_t retval = xQueueSend(g_ImuPhysical_queue, &value, portMAX_DELAY);
  return pdPASS == retval;
}
bool Imu_Raw2Physical_ImuPhysical_write_timeout(imu_float_t value,
                                                uint32_t timeout_ms) {
  BaseType_t retval =
      xQueueSend(g_ImuPhysical_queue, &value, pdMS_TO_TICKS(timeout_ms));
  return pdPASS == retval;
}
bool Imu_Raw2Physical_ImuPhysical_write_force(imu_float_t value) {
  BaseType_t retval = xQueueOverwrite(g_ImuPhysical_queue, &value);
  return pdPASS == retval;
}

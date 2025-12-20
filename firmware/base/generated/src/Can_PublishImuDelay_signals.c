#include "Can_PublishImuDelay_signals.h"

#include "freertosgen_signals.h"

bool Can_PublishImuDelay_ImuDelayRecord_peek_block(
    imu_delay_record_t* out_value) {
  BaseType_t retval =
      xQueuePeek(g_ImuDelayRecord_queue, out_value, portMAX_DELAY);
  return pdPASS == retval;
}
bool Can_PublishImuDelay_ImuDelayRecord_peek_timeout(
    imu_delay_record_t* out_value, uint32_t timeout_ms) {
  BaseType_t retval =
      xQueuePeek(g_ImuDelayRecord_queue, out_value, pdMS_TO_TICKS(timeout_ms));
  return pdPASS == retval;
}
bool Can_PublishImuDelay_ImuDelayRecord_pop_block(
    imu_delay_record_t* out_value) {
  BaseType_t retval =
      xQueueReceive(g_ImuDelayRecord_queue, out_value, portMAX_DELAY);
  return pdPASS == retval;
}
bool Can_PublishImuDelay_ImuDelayRecord_pop_timeout(
    imu_delay_record_t* out_value, uint32_t timeout_ms) {
  BaseType_t retval = xQueueReceive(g_ImuDelayRecord_queue, out_value,
                                    pdMS_TO_TICKS(timeout_ms));
  return pdPASS == retval;
}

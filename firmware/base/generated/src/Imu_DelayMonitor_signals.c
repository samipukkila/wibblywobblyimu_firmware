#include "Imu_DelayMonitor_signals.h"

#include "freertosgen_signals.h"

bool Imu_DelayMonitor_ImuDataTimestamp_peek_block(uint32_t* out_value) {
  BaseType_t retval =
      xQueuePeek(g_ImuDataTimestamp_queue, out_value, portMAX_DELAY);
  return pdPASS == retval;
}
bool Imu_DelayMonitor_ImuDataTimestamp_peek_timeout(uint32_t* out_value,
                                                    uint32_t timeout_ms) {
  BaseType_t retval = xQueuePeek(g_ImuDataTimestamp_queue, out_value,
                                 pdMS_TO_TICKS(timeout_ms));
  return pdPASS == retval;
}
bool Imu_DelayMonitor_ImuDataTimestamp_pop_block(uint32_t* out_value) {
  BaseType_t retval =
      xQueueReceive(g_ImuDataTimestamp_queue, out_value, portMAX_DELAY);
  return pdPASS == retval;
}
bool Imu_DelayMonitor_ImuDataTimestamp_pop_timeout(uint32_t* out_value,
                                                   uint32_t timeout_ms) {
  BaseType_t retval = xQueueReceive(g_ImuDataTimestamp_queue, out_value,
                                    pdMS_TO_TICKS(timeout_ms));
  return pdPASS == retval;
}

bool Imu_DelayMonitor_ImuAccelSentTimestamp_peek_block(uint32_t* out_value) {
  BaseType_t retval =
      xQueuePeek(g_ImuAccelSentTimestamp_queue, out_value, portMAX_DELAY);
  return pdPASS == retval;
}
bool Imu_DelayMonitor_ImuAccelSentTimestamp_peek_timeout(uint32_t* out_value,
                                                         uint32_t timeout_ms) {
  BaseType_t retval = xQueuePeek(g_ImuAccelSentTimestamp_queue, out_value,
                                 pdMS_TO_TICKS(timeout_ms));
  return pdPASS == retval;
}
bool Imu_DelayMonitor_ImuAccelSentTimestamp_pop_block(uint32_t* out_value) {
  BaseType_t retval =
      xQueueReceive(g_ImuAccelSentTimestamp_queue, out_value, portMAX_DELAY);
  return pdPASS == retval;
}
bool Imu_DelayMonitor_ImuAccelSentTimestamp_pop_timeout(uint32_t* out_value,
                                                        uint32_t timeout_ms) {
  BaseType_t retval = xQueueReceive(g_ImuAccelSentTimestamp_queue, out_value,
                                    pdMS_TO_TICKS(timeout_ms));
  return pdPASS == retval;
}

bool Imu_DelayMonitor_ImuGyroSentTimestamp_peek_block(uint32_t* out_value) {
  BaseType_t retval =
      xQueuePeek(g_ImuGyroSentTimestamp_queue, out_value, portMAX_DELAY);
  return pdPASS == retval;
}
bool Imu_DelayMonitor_ImuGyroSentTimestamp_peek_timeout(uint32_t* out_value,
                                                        uint32_t timeout_ms) {
  BaseType_t retval = xQueuePeek(g_ImuGyroSentTimestamp_queue, out_value,
                                 pdMS_TO_TICKS(timeout_ms));
  return pdPASS == retval;
}
bool Imu_DelayMonitor_ImuGyroSentTimestamp_pop_block(uint32_t* out_value) {
  BaseType_t retval =
      xQueueReceive(g_ImuGyroSentTimestamp_queue, out_value, portMAX_DELAY);
  return pdPASS == retval;
}
bool Imu_DelayMonitor_ImuGyroSentTimestamp_pop_timeout(uint32_t* out_value,
                                                       uint32_t timeout_ms) {
  BaseType_t retval = xQueueReceive(g_ImuGyroSentTimestamp_queue, out_value,
                                    pdMS_TO_TICKS(timeout_ms));
  return pdPASS == retval;
}

bool Imu_DelayMonitor_ImuDelayRecord_write_block(imu_delay_record_t value) {
  BaseType_t retval = xQueueSend(g_ImuDelayRecord_queue, &value, portMAX_DELAY);
  return pdPASS == retval;
}
bool Imu_DelayMonitor_ImuDelayRecord_write_timeout(imu_delay_record_t value,
                                                   uint32_t timeout_ms) {
  BaseType_t retval =
      xQueueSend(g_ImuDelayRecord_queue, &value, pdMS_TO_TICKS(timeout_ms));
  return pdPASS == retval;
}
bool Imu_DelayMonitor_ImuDelayRecord_write_force(imu_delay_record_t value) {
  BaseType_t retval = xQueueOverwrite(g_ImuDelayRecord_queue, &value);
  return pdPASS == retval;
}

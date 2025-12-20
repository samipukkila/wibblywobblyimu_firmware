#include "freertosgen_signals.h"

#include "signal_types.h"
#include "stdbool.h"
#include "stdint.h"

QueueHandle_t g_ImuPhysical_queue;
StaticQueue_t g_ImuPhysical_instace;
uint8_t g_ImuPhysical_data[1 * sizeof(imu_float_t)];

QueueHandle_t g_ImuRaw_queue;
StaticQueue_t g_ImuRaw_instace;
uint8_t g_ImuRaw_data[1 * sizeof(imu_raw_t)];

QueueHandle_t g_ImuDataTimestamp_queue;
StaticQueue_t g_ImuDataTimestamp_instace;
uint8_t g_ImuDataTimestamp_data[1 * sizeof(uint32_t)];

QueueHandle_t g_ImuAccelSentTimestamp_queue;
StaticQueue_t g_ImuAccelSentTimestamp_instace;
uint8_t g_ImuAccelSentTimestamp_data[1 * sizeof(uint32_t)];

QueueHandle_t g_ImuGyroSentTimestamp_queue;
StaticQueue_t g_ImuGyroSentTimestamp_instace;
uint8_t g_ImuGyroSentTimestamp_data[1 * sizeof(uint32_t)];

QueueHandle_t g_ImuDelayRecord_queue;
StaticQueue_t g_ImuDelayRecord_instace;
uint8_t g_ImuDelayRecord_data[1 * sizeof(imu_delay_record_t)];

QueueHandle_t g_CanBusStatus_queue;
StaticQueue_t g_CanBusStatus_instace;
uint8_t g_CanBusStatus_data[1 * sizeof(can_bus_status_t)];

void FreertosSignalling_Init(void) {
  g_ImuPhysical_queue = xQueueCreateStatic(
      1, sizeof(imu_float_t), g_ImuPhysical_data, &g_ImuPhysical_instace);
  g_ImuRaw_queue = xQueueCreateStatic(1, sizeof(imu_raw_t), g_ImuRaw_data,
                                      &g_ImuRaw_instace);
  g_ImuDataTimestamp_queue =
      xQueueCreateStatic(1, sizeof(uint32_t), g_ImuDataTimestamp_data,
                         &g_ImuDataTimestamp_instace);
  g_ImuAccelSentTimestamp_queue =
      xQueueCreateStatic(1, sizeof(uint32_t), g_ImuAccelSentTimestamp_data,
                         &g_ImuAccelSentTimestamp_instace);
  g_ImuGyroSentTimestamp_queue =
      xQueueCreateStatic(1, sizeof(uint32_t), g_ImuGyroSentTimestamp_data,
                         &g_ImuGyroSentTimestamp_instace);
  g_ImuDelayRecord_queue =
      xQueueCreateStatic(1, sizeof(imu_delay_record_t), g_ImuDelayRecord_data,
                         &g_ImuDelayRecord_instace);
  g_CanBusStatus_queue =
      xQueueCreateStatic(1, sizeof(can_bus_status_t), g_CanBusStatus_data,
                         &g_CanBusStatus_instace);
}

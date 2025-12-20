#include "imu_delay_monitor.h"

#include "Imu_DelayMonitor_signals.h"
#include "debug_markers.h"
#include "tick_us.h"

#define DELAY_AVERAGE_COUNT 500u

static uint32_t s_delay_history_pos = 0u;
static uint32_t s_accel_delay_history[DELAY_AVERAGE_COUNT];
static uint32_t s_gyro_delay_history[DELAY_AVERAGE_COUNT];

static uint32_t Calc_Avg(const uint32_t *const data, uint32_t len) {
  uint32_t sum = 0;

  for (uint32_t i = 0; i < len; i++) {
    sum += data[i];
  }

  return sum / len;
}

void Imu_DelayMonitor_Init(void) {}

void Imu_DelayMonitor(void *parameters) {
  (void)parameters;

  while (1) {
    uint32_t imu_data_timestamp;
    uint32_t imu_accel_sent_timestamp;
    uint32_t imu_gyro_sent_timestamp;
    (void)Imu_DelayMonitor_ImuDataTimestamp_pop_block(&imu_data_timestamp);
    DebugMarkers_SetDbg1(true);
    DebugMarkers_SetDbg2(true);

    (void)Imu_DelayMonitor_ImuAccelSentTimestamp_pop_block(
        &imu_accel_sent_timestamp);
    DebugMarkers_SetDbg1(false);

    (void)Imu_DelayMonitor_ImuGyroSentTimestamp_pop_block(
        &imu_gyro_sent_timestamp);
    DebugMarkers_SetDbg2(false);

    uint32_t accel_delay =
        TickUs_MicrosDiff(imu_accel_sent_timestamp, imu_data_timestamp);
    uint32_t gyro_delay =
        TickUs_MicrosDiff(imu_gyro_sent_timestamp, imu_data_timestamp);

    s_accel_delay_history[s_delay_history_pos] = accel_delay;
    s_gyro_delay_history[s_delay_history_pos] = gyro_delay;
    s_delay_history_pos++;
    if (s_delay_history_pos == DELAY_AVERAGE_COUNT - 1u) {
      s_delay_history_pos = 0u;

      const imu_delay_record_t delay_record = {
          .accel_avg_delay_us =
              Calc_Avg(s_accel_delay_history, DELAY_AVERAGE_COUNT),
          .gyro_avg_delay_us =
              Calc_Avg(s_gyro_delay_history, DELAY_AVERAGE_COUNT)};

      (void)Imu_DelayMonitor_ImuDelayRecord_write_force(delay_record);
    }
  }
}

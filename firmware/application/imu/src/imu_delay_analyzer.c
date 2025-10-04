#include "imu_delay_analyzer.h"

#include "debug_markers.h"
#include "tick_us.h"

static uint32_t imu_readout_time = 0;
static uint32_t imu_accel_sent_time = 0;
static uint32_t imu_gyro_sent_time = 0;

static uint32_t imu_accel_delay = 0;
static uint32_t imu_gyro_delay = 0;

void ImuDelayAnalyzer_OnImuReadout(void) {
  imu_readout_time = TickUs_Micros();
  DebugMarkers_SetDbg1(true);
  DebugMarkers_SetDbg2(true);
}

void ImuDelayAnalyzer_OnImuAccelSent(void) {
  imu_accel_sent_time = TickUs_Micros();
  DebugMarkers_SetDbg1(false);

  imu_accel_delay = TickUs_MicrosDiff(imu_accel_sent_time, imu_readout_time);
}

void ImuDelayAnalyzer_OnImuGyroSent(void) {
  imu_gyro_sent_time = TickUs_Micros();
  DebugMarkers_SetDbg2(false);

  imu_gyro_delay = TickUs_MicrosDiff(imu_gyro_sent_time, imu_readout_time);
}

uint32_t ImuDelayAnalyzer_GetAccelDelay(void) { return imu_accel_delay; }
uint32_t ImuDelayAnalyzer_GetGyroDelay(void) { return imu_gyro_delay; }

#include "can_msg_sender.h"

#include "can_hal.h"
#include "debug_markers.h"
#include "imu_execution_analyzers.h"
#include "wibbly_wobbly_imu_can.h"

static uint8_t s_imu_accelerometer_counter = 0u;
static uint8_t s_imu_gyro_counter = 0u;

static void CanMsgSender_ImuAccelerationSentCallback(void) {
  ExecutionAnalyzer_End(&g_imu_exec_int_2_accel_sent);
}
static void CanMsgSender_ImuGyroSentCallback(void) {
  ExecutionAnalyzer_End(&g_imu_exec_int_2_gyro_sent);
  DebugMarkers_SetDbg1(false);
}

static uint8_t CanMsgSender_SendImuAcceleration(const imu_output_t *data) {
  uint8_t accelerometer_can_buffer
      [WIBBLY_WOBBLY_IMU_CAN_ACCELEROMETER_READOUT_LENGTH];
  struct wibbly_wobbly_imu_can_accelerometer_readout_t accelerometer_data;

  accelerometer_data.counter =
      wibbly_wobbly_imu_can_accelerometer_readout_counter_encode(
          s_imu_accelerometer_counter);
  accelerometer_data.acceleration_x =
      wibbly_wobbly_imu_can_accelerometer_readout_acceleration_x_encode(
          data->acceleration[0]);
  accelerometer_data.acceleration_y =
      wibbly_wobbly_imu_can_accelerometer_readout_acceleration_y_encode(
          data->acceleration[1]);
  accelerometer_data.acceleration_z =
      wibbly_wobbly_imu_can_accelerometer_readout_acceleration_z_encode(
          data->acceleration[2]);

  int packing_retval = wibbly_wobbly_imu_can_accelerometer_readout_pack(
      accelerometer_can_buffer, &accelerometer_data,
      WIBBLY_WOBBLY_IMU_CAN_ACCELEROMETER_READOUT_LENGTH);

  if (packing_retval < 0) {
    return 1;
  }

  uint8_t retval = CanHal_Send(
      WIBBLY_WOBBLY_IMU_CAN_ACCELEROMETER_READOUT_FRAME_ID,
      WIBBLY_WOBBLY_IMU_CAN_ACCELEROMETER_READOUT_LENGTH,
      accelerometer_can_buffer, CanMsgSender_ImuAccelerationSentCallback);
  if (retval == 0) {
    s_imu_accelerometer_counter++;
  }

  return retval;
}

static uint8_t CanMsgSender_SendImuGyro(const imu_output_t *data) {
  uint8_t gyro_can_buffer[WIBBLY_WOBBLY_IMU_CAN_GYROSCOPE_READOUT_LENGTH];
  struct wibbly_wobbly_imu_can_gyroscope_readout_t gyro_data;

  gyro_data.counter = wibbly_wobbly_imu_can_gyroscope_readout_counter_encode(
      s_imu_gyro_counter);
  gyro_data.angular_velocity_x =
      wibbly_wobbly_imu_can_gyroscope_readout_angular_velocity_x_encode(
          data->angular_velocity[0]);
  gyro_data.angular_velocity_y =
      wibbly_wobbly_imu_can_gyroscope_readout_angular_velocity_y_encode(
          data->angular_velocity[1]);
  gyro_data.angular_velocity_z =
      wibbly_wobbly_imu_can_gyroscope_readout_angular_velocity_z_encode(
          data->angular_velocity[2]);

  int packing_retval = wibbly_wobbly_imu_can_gyroscope_readout_pack(
      gyro_can_buffer, &gyro_data,
      WIBBLY_WOBBLY_IMU_CAN_GYROSCOPE_READOUT_LENGTH);

  if (packing_retval < 0) {
    return 1;
  }

  uint8_t retval =
      CanHal_Send(WIBBLY_WOBBLY_IMU_CAN_GYROSCOPE_READOUT_FRAME_ID,
                  WIBBLY_WOBBLY_IMU_CAN_GYROSCOPE_READOUT_LENGTH,
                  gyro_can_buffer, CanMsgSender_ImuGyroSentCallback);
  if (retval == 0) {
    s_imu_gyro_counter++;
  }

  return retval;
}

uint8_t CanMsgSender_SendImuData(const imu_output_t *imu_data) {
  uint8_t accelerometer_send_retval =
      CanMsgSender_SendImuAcceleration(imu_data);
  uint8_t gyro_send_retval = CanMsgSender_SendImuGyro(imu_data);

  return (accelerometer_send_retval == 0 && gyro_send_retval == 0) ? 0 : 1;
}
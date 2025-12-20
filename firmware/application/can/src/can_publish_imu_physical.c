#include "can_publish_imu_physical.h"

#include "Can_PublishImuPhysical_signals.h"
#include "can_hal.h"
#include "can_imu_acc_sent_isr.h"
#include "can_imu_gyro_sent_isr.h"
#include "debug_markers.h"
#include "profiler.h"
#include "return_codes.h"
#include "wibbly_wobbly_imu_can.h"

static uint8_t s_imu_accelerometer_counter = 0u;
static uint8_t s_imu_gyro_counter = 0u;

uint8_t CanMsgSender_SendImuAcceleration(const imu_float_t *data,
                                         void (*sent_callback)(void)) {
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

  uint8_t retval =
      CanHal_Send(WIBBLY_WOBBLY_IMU_CAN_ACCELEROMETER_READOUT_FRAME_ID,
                  WIBBLY_WOBBLY_IMU_CAN_ACCELEROMETER_READOUT_LENGTH,
                  accelerometer_can_buffer, sent_callback);
  if (retval == 0) {
    s_imu_accelerometer_counter++;
  }

  return retval;
}

uint8_t CanMsgSender_SendImuGyro(const imu_float_t *data,
                                 void (*sent_callback)(void)) {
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

  uint8_t retval = CanHal_Send(WIBBLY_WOBBLY_IMU_CAN_GYROSCOPE_READOUT_FRAME_ID,
                               WIBBLY_WOBBLY_IMU_CAN_GYROSCOPE_READOUT_LENGTH,
                               gyro_can_buffer, sent_callback);
  if (retval == 0) {
    s_imu_gyro_counter++;
  }

  return retval;
}

void Can_PublishImuPhysical_Init(void) {}

void Can_PublishImuPhysical(void *parameters) {
  (void)parameters;
  imu_float_t imu_data = {0};

  while (1) {
    Can_PublishImuPhysical_ImuPhysical_pop_block(&imu_data);

    (void)CanMsgSender_SendImuAcceleration(&imu_data,
                                           Imu_Acceleration_Sent_Callback);

    (void)CanMsgSender_SendImuGyro(&imu_data, Imu_Gyro_Sent_Callback);
  }
}

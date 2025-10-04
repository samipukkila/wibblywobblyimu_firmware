#include "can_msg_sender.h"

#include "can_hal.h"
#include "circular_buffer.h"
#include "debug_markers.h"
#include "imu_delay_analyzer.h"
#include "profiler.h"
#include "return_codes.h"
#include "wibbly_wobbly_imu_can.h"

#define DELAY_AVERAGE_COUNT 500u

static uint8_t s_imu_accelerometer_counter = 0u;
static uint8_t s_imu_gyro_counter = 0u;
static uint8_t s_imu_delay_counter = 0u;

static uint32_t s_accel_delay_history[DELAY_AVERAGE_COUNT];
static CircularBuffer_t s_accel_delay_buffer_handle =
    CIRCULARBUFFER_INIT(s_accel_delay_history);

static uint32_t s_gyro_delay_history[DELAY_AVERAGE_COUNT];
static CircularBuffer_t s_gyro_delay_buffer_handle =
    CIRCULARBUFFER_INIT(s_gyro_delay_history);

static void CanMsgSender_ImuAccelerationSentCallback(void) {
  ImuDelayAnalyzer_OnImuAccelSent();

  const uint32_t delay = ImuDelayAnalyzer_GetAccelDelay();
  CircularBuffer_PutBack(&s_accel_delay_buffer_handle, &delay);
}
static void CanMsgSender_ImuGyroSentCallback(void) {
  ImuDelayAnalyzer_OnImuGyroSent();

  const uint32_t delay = ImuDelayAnalyzer_GetGyroDelay();
  CircularBuffer_PutBack(&s_gyro_delay_buffer_handle, &delay);
}

static uint32_t Calc_Avg(const CircularBuffer_t *const cb) {
  uint32_t sum = 0;
  const uint16_t items = CircularBuffer_Size(cb);

  if (items == 0) {
    return 0;
  }

  for (uint16_t i = 0; i < items; i++) {
    sum += ((uint32_t *)cb->buffer)[i];
  }

  return sum / items;
}

uint32_t CanMsgSender_GetAvgAccelDelay(void) {
  return Calc_Avg(&s_accel_delay_buffer_handle);
}

uint32_t CanMsgSender_GetAvgGyroDelay(void) {
  return Calc_Avg(&s_gyro_delay_buffer_handle);
}

FUNC_PROF_DECLARE(CanMsgSender_SendImuDelayData);

uint8_t CanMsgSender_SendImuDelayData(void) {
  FUNC_PROF_BEGIN(CanMsgSender_SendImuDelayData);

  const uint32_t avg_accel_delay = CanMsgSender_GetAvgAccelDelay();
  const uint32_t avg_gyro_delay = CanMsgSender_GetAvgGyroDelay();

  uint8_t imu_delay_can_buffer
      [WIBBLY_WOBBLY_IMU_CAN_MESSAGE_DELAY_STATISTICS_LENGTH];
  struct wibbly_wobbly_imu_can_message_delay_statistics_t delay_data;

  delay_data.counter =
      wibbly_wobbly_imu_can_message_delay_statistics_counter_encode(
          s_imu_delay_counter);
  delay_data.accel_avg_delay =
      wibbly_wobbly_imu_can_message_delay_statistics_accel_avg_delay_encode(
          avg_accel_delay);
  delay_data.gyro_avg_delay =
      wibbly_wobbly_imu_can_message_delay_statistics_gyro_avg_delay_encode(
          avg_gyro_delay);

  int packing_retval = wibbly_wobbly_imu_can_message_delay_statistics_pack(
      imu_delay_can_buffer, &delay_data,
      WIBBLY_WOBBLY_IMU_CAN_MESSAGE_DELAY_STATISTICS_LENGTH);

  if (packing_retval < 0) {
    FUNC_PROF_END(CanMsgSender_SendImuDelayData);
    return 1;
  }

  uint8_t retval =
      CanHal_Send(WIBBLY_WOBBLY_IMU_CAN_MESSAGE_DELAY_STATISTICS_FRAME_ID,
                  WIBBLY_WOBBLY_IMU_CAN_MESSAGE_DELAY_STATISTICS_LENGTH,
                  imu_delay_can_buffer, NULL);
  if (retval == 0) {
    s_imu_delay_counter++;
  }

  FUNC_PROF_END(CanMsgSender_SendImuDelayData);
  return retval;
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

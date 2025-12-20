#include "can_publish_imu_delay.h"

#include "Can_PublishImuDelay_signals.h"
#include "FreeRTOS.h"
#include "can_hal.h"
#include "profiler.h"
#include "return_codes.h"
#include "wibbly_wobbly_imu_can.h"

static uint8_t s_imu_delay_counter = 0u;

FUNC_PROF_DECLARE(CanMsgSender_SendImuDelayData);
uint8_t CanMsgSender_SendImuDelayData(uint32_t avg_accel_delay,
                                      uint32_t avg_gyro_delay) {
  FUNC_PROF_BEGIN(CanMsgSender_SendImuDelayData);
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

void Can_PublishImuDelay_Init(void) {}
void Can_PublishImuDelay(void *parameters) {
  (void)parameters;
  TickType_t xLastWakeTime = xTaskGetTickCount();

  while (1) {
    imu_delay_record_t delay_record;
    Can_PublishImuDelay_ImuDelayRecord_pop_block(&delay_record);
    (void)CanMsgSender_SendImuDelayData(delay_record.accel_avg_delay_us,
                                        delay_record.gyro_avg_delay_us);
    xTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(1000));
  }
}

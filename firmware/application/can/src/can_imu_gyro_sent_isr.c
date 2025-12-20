#include "can_imu_gyro_sent_isr.h"

#include "Can_ImuGyroSentIsr_signals.h"
#include "tick_us.h"

void Imu_Gyro_Sent_Callback(void) {
  bool high_prio_task_woken;
  uint32_t imu_gyro_sent_time = TickUs_Micros();
  (void)Can_ImuGyroSentIsr_ImuGyroSentTimestamp_write_force(
      imu_gyro_sent_time, &high_prio_task_woken);

  if (high_prio_task_woken) {
    portYIELD_FROM_ISR(pdTRUE);
  }
}

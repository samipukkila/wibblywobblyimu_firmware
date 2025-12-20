#include "can_imu_acc_sent_isr.h"

#include "Can_ImuAccSentIsr_signals.h"
#include "tick_us.h"

void Imu_Acceleration_Sent_Callback(void) {
  bool high_prio_task_woken;
  uint32_t imu_acceleration_sent_time = TickUs_Micros();
  (void)Can_ImuAccSentIsr_ImuAccelSentTimestamp_write_force(
      imu_acceleration_sent_time, &high_prio_task_woken);

  if (high_prio_task_woken) {
    portYIELD_FROM_ISR(pdTRUE);
  }
}

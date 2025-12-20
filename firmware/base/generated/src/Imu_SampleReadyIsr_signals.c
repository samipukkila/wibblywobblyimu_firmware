#include "Imu_SampleReadyIsr_signals.h"

#include "freertosgen_signals.h"

bool Imu_SampleReadyIsr_ImuRaw_write(imu_raw_t value,
                                     bool* high_prio_task_woken) {
  BaseType_t xHigherPriorityTaskWoken;
  BaseType_t retval =
      xQueueSendFromISR(g_ImuRaw_queue, &value, &xHigherPriorityTaskWoken);
  if (NULL != high_prio_task_woken) {
    *high_prio_task_woken = (pdTRUE == xHigherPriorityTaskWoken);
  }

  return pdPASS == retval;
}
void Imu_SampleReadyIsr_ImuRaw_write_force(imu_raw_t value,
                                           bool* high_prio_task_woken) {
  BaseType_t xHigherPriorityTaskWoken;
  (void)xQueueOverwriteFromISR(g_ImuRaw_queue, &value,
                               &xHigherPriorityTaskWoken);
  if (NULL != high_prio_task_woken) {
    *high_prio_task_woken = (pdTRUE == xHigherPriorityTaskWoken);
  }
}

bool Imu_SampleReadyIsr_ImuDataTimestamp_write(uint32_t value,
                                               bool* high_prio_task_woken) {
  BaseType_t xHigherPriorityTaskWoken;
  BaseType_t retval = xQueueSendFromISR(g_ImuDataTimestamp_queue, &value,
                                        &xHigherPriorityTaskWoken);
  if (NULL != high_prio_task_woken) {
    *high_prio_task_woken = (pdTRUE == xHigherPriorityTaskWoken);
  }

  return pdPASS == retval;
}
void Imu_SampleReadyIsr_ImuDataTimestamp_write_force(
    uint32_t value, bool* high_prio_task_woken) {
  BaseType_t xHigherPriorityTaskWoken;
  (void)xQueueOverwriteFromISR(g_ImuDataTimestamp_queue, &value,
                               &xHigherPriorityTaskWoken);
  if (NULL != high_prio_task_woken) {
    *high_prio_task_woken = (pdTRUE == xHigherPriorityTaskWoken);
  }
}

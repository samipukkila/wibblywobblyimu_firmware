#include "Can_ImuGyroSentIsr_signals.h"

#include "freertosgen_signals.h"

bool Can_ImuGyroSentIsr_ImuGyroSentTimestamp_write(uint32_t value,
                                                   bool* high_prio_task_woken) {
  BaseType_t xHigherPriorityTaskWoken;
  BaseType_t retval = xQueueSendFromISR(g_ImuGyroSentTimestamp_queue, &value,
                                        &xHigherPriorityTaskWoken);
  if (NULL != high_prio_task_woken) {
    *high_prio_task_woken = (pdTRUE == xHigherPriorityTaskWoken);
  }

  return pdPASS == retval;
}
void Can_ImuGyroSentIsr_ImuGyroSentTimestamp_write_force(
    uint32_t value, bool* high_prio_task_woken) {
  BaseType_t xHigherPriorityTaskWoken;
  (void)xQueueOverwriteFromISR(g_ImuGyroSentTimestamp_queue, &value,
                               &xHigherPriorityTaskWoken);
  if (NULL != high_prio_task_woken) {
    *high_prio_task_woken = (pdTRUE == xHigherPriorityTaskWoken);
  }
}

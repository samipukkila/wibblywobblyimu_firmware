#include "Can_ImuAccSentIsr_signals.h"

#include "freertosgen_signals.h"

bool Can_ImuAccSentIsr_ImuAccelSentTimestamp_write(uint32_t value,
                                                   bool* high_prio_task_woken) {
  BaseType_t xHigherPriorityTaskWoken;
  BaseType_t retval = xQueueSendFromISR(g_ImuAccelSentTimestamp_queue, &value,
                                        &xHigherPriorityTaskWoken);
  if (NULL != high_prio_task_woken) {
    *high_prio_task_woken = (pdTRUE == xHigherPriorityTaskWoken);
  }

  return pdPASS == retval;
}
void Can_ImuAccSentIsr_ImuAccelSentTimestamp_write_force(
    uint32_t value, bool* high_prio_task_woken) {
  BaseType_t xHigherPriorityTaskWoken;
  (void)xQueueOverwriteFromISR(g_ImuAccelSentTimestamp_queue, &value,
                               &xHigherPriorityTaskWoken);
  if (NULL != high_prio_task_woken) {
    *high_prio_task_woken = (pdTRUE == xHigherPriorityTaskWoken);
  }
}

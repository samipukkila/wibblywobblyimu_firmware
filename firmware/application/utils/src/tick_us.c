#include "tick_us.h"

#include "tim.h"

uint32_t TickUs_Micros(void) { return htim2.Instance->CNT; }

uint32_t TickUs_MicrosMax(void) { return htim2.Init.Period; }

uint32_t TickUs_MicrosDiff(uint32_t new_tick, uint32_t old_tick) {
  if (new_tick >= old_tick) {
    return new_tick - old_tick;
  } else {
    // Timer overrun (wrap-around)
    return (TickUs_MicrosMax() - old_tick) + new_tick;
  }
}

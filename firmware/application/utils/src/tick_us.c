#include "tick_us.h"

#include "tim.h"

uint32_t TickUs_GetTicks(void) { return htim2.Instance->CNT; }

uint32_t TickUs_MaxTicks(void) { return htim2.Init.Period; }

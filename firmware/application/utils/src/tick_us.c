#include "tick_us.h"

#include "tim.h"

uint32_t TickUs_Micros(void) { return htim2.Instance->CNT; }

uint32_t TickUs_MicrosMax(void) { return htim2.Init.Period; }

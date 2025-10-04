#ifndef TICK_US_H_
#define TICK_US_H_
#include <stdint.h>

/**
 * @brief Get the current tick count in microseconds.
 * @return Current tick value in microseconds.
 */
uint32_t TickUs_Micros(void);

/**
 * @brief Get the maximum tick count value before overflow.
 * @return Maximum tick value supported by the tick counter.
 */
uint32_t TickUs_MicrosMax(void);

#endif

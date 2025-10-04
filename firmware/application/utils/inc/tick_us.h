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

/**
 * @brief   Calculate the difference between two tick counts, accounting for
 * overflow.
 *
 * @param new_tick later time
 * @param old_tick earlier time
 * @return uint32_t difference in microseconds between new_tick and old_tick
 */
uint32_t TickUs_MicrosDiff(uint32_t new_tick, uint32_t old_tick);

#endif

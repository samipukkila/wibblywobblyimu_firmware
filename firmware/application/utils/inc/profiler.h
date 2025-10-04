#ifndef PROFILER_H_
#define PROFILER_H_

#include <stdbool.h>
#include <stdint.h>

#define PROFILER_INIT \
  { .cycle_started = false, .execution_start_time = 0, .last_periodicity = 0 }

#define FUNC_PROF_DECLARE(func_name) \
  profiler_t g_prof_##func_name##data = PROFILER_INIT

#define FUNC_PROF_BEGIN(func_name) ProfilerBegin(&g_prof_##func_name##data);
#define FUNC_PROF_END(func_name) ProfilerEnd(&g_prof_##func_name##data);

typedef struct {
  bool cycle_started; /**< Indicates if a cycle is currently started. */
  uint32_t execution_start_time; /**< Timestamp when the cycle started. */
  uint32_t last_periodicity; /**< Last measured periodicity in microseconds. */
} profiler_t;

/**
 * @brief Begin a new execution cycle.
 * @param analyzer Pointer to profiler_t instance.
 * @return RETURN_CODE_OK on success, RETURN_CODE_ERROR on failure.
 */
uint8_t ProfilerBegin(profiler_t *analyzer);

/**
 * @brief End the current execution cycle and calculate periodicity.
 * @param analyzer Pointer to profiler_t instance.
 * @return RETURN_CODE_OK on success, RETURN_CODE_ERROR on failure.
 */
uint8_t ProfilerEnd(profiler_t *analyzer);

/**
 * @brief Get the last measured periodicity.
 * @param analyzer Pointer to profiler_t instance.
 * @return Last periodicity in microseconds, or 0 if analyzer is NULL.
 */
uint32_t ProfilerGetLastPeriodicity(profiler_t *analyzer);

#endif

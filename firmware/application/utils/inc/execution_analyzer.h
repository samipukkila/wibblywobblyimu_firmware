#ifndef EXECUTION_ANALYZER_H_
#define EXECUTION_ANALYZER_H_

#include <stdbool.h>
#include <stdint.h>

#define EXECUTION_ANALYZER_INIT \
  { .cycle_started = false, .execution_start_time = 0, .last_periodicity = 0 }

typedef struct {
  bool cycle_started; /**< Indicates if a cycle is currently started. */
  uint32_t execution_start_time; /**< Timestamp when the cycle started. */
  uint32_t last_periodicity; /**< Last measured periodicity in microseconds. */
} execution_analyzer_t;

/**
 * @brief Begin a new execution cycle.
 * @param analyzer Pointer to execution_analyzer_t instance.
 * @return RETURN_CODE_OK on success, RETURN_CODE_ERROR on failure.
 */
uint8_t ExecutionAnalyzer_Begin(execution_analyzer_t *analyzer);

/**
 * @brief End the current execution cycle and calculate periodicity.
 * @param analyzer Pointer to execution_analyzer_t instance.
 * @return RETURN_CODE_OK on success, RETURN_CODE_ERROR on failure.
 */
uint8_t ExecutionAnalyzer_End(execution_analyzer_t *analyzer);

/**
 * @brief Get the last measured periodicity.
 * @param analyzer Pointer to execution_analyzer_t instance.
 * @return Last periodicity in microseconds, or 0 if analyzer is NULL.
 */
uint32_t ExecutionAnalyzer_GetLastPeriodicity(execution_analyzer_t *analyzer);

#endif
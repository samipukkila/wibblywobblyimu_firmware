#include "execution_analyzer.h"

#include <stddef.h>

#include "return_codes.h"
#include "tick_us.h"

uint8_t ExecutionAnalyzer_Begin(execution_analyzer_t *analyzer) {
  if (analyzer == NULL) {
    return RETURN_CODE_ERROR;
  }
  if (analyzer->cycle_started) {
    return RETURN_CODE_ERROR;
  }

  analyzer->cycle_started = true;
  analyzer->execution_start_time = TickUs_GetTicks();

  return RETURN_CODE_OK;
}

uint8_t ExecutionAnalyzer_End(execution_analyzer_t *analyzer) {
  if (analyzer == NULL) {
    return RETURN_CODE_ERROR;
  }
  if (!analyzer->cycle_started) {
    return RETURN_CODE_ERROR;
  }

  const uint32_t now = TickUs_GetTicks();
  uint32_t periodicity;

  if (now >= analyzer->execution_start_time) {
    periodicity = now - analyzer->execution_start_time;
  } else {
    // Timer overrun (wrap-around)
    periodicity = (TickUs_MaxTicks() + 1 - analyzer->execution_start_time) + now;
  }

  analyzer->cycle_started = false;
  analyzer->last_periodicity = periodicity;

  return RETURN_CODE_OK;
}

uint32_t ExecutionAnalyzer_GetLastPeriodicity(execution_analyzer_t *analyzer) {
  if (analyzer == NULL) {
    return 0;
  }

  return analyzer->last_periodicity;
}
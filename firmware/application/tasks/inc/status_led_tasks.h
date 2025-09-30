#ifndef STATUS_LED_TASKS_H_
#define STATUS_LED_TASKS_H_
#include "FreeRTOS.h"

/**
 * @brief Initialize status LED hardware and related peripherals.
 *
 */
void StatusLedTasks_Init(void);

/**
 * @brief Create and start all status led related tasks.
 *
 */
void StatusLedTasks_CreateAndStartTasks(void);

#endif
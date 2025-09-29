#ifndef IMU_TASKS_H_
#define IMU_TASKS_H_
#include "FreeRTOS.h"
#include "queue.h"

extern QueueHandle_t g_imutasks_measurements_queue;

/**
 * @brief Initialize IMU hardware and related peripherals.
 *
 * This function must be called before starting any IMU tasks.
 */
void ImuTasks_Init(void);

/**
 * @brief Create and start all IMU-related tasks.
 *
 * This function creates and starts the tasks responsible for acquiring IMU
 * data.
 */
void ImuTasks_CreateAndStartTasks(void);

#endif
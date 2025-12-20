#ifndef IMU_TASKS_H_
#define IMU_TASKS_H_
#include "FreeRTOS.h"
#include "queue.h"

/**
 * @brief Initialize IMU hardware and related peripherals.
 *
 * This function must be called before starting any IMU tasks.
 */
void Imu_Raw2Physical_Init(void);

#endif

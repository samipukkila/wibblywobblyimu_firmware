#pragma once
#include "FreeRTOS.h"
#include "queue.h"
#include "signal_types.h"
#include "stdbool.h"
#include "stdint.h"

/**
 * @brief Write a value to signal ImuRaw from ISR context.
 * @param value Value to write.
 * @param[out] high_prio_task_woken If non-NULL, will be set to true when a
 * higher-priority task was woken.
 * @return true if the value was enqueued/copied, false otherwise.
 * @note Safe to call from ISR context.
 */
bool Imu_SampleReadyIsr_ImuRaw_write(imu_raw_t value,
                                     bool* high_prio_task_woken);
/**
 * @brief Force-write a value to signal ImuRaw (overwrite) from ISR context.
 * @param value Value to write.
 * @param[out] high_prio_task_woken If non-NULL, will be set to true when a
 * higher-priority task was woken.
 * @return void
 * @note Safe to call from ISR context.
 */
void Imu_SampleReadyIsr_ImuRaw_write_force(imu_raw_t value,
                                           bool* high_prio_task_woken);

/**
 * @brief Write a value to signal ImuDataTimestamp from ISR context.
 * @param value Value to write.
 * @param[out] high_prio_task_woken If non-NULL, will be set to true when a
 * higher-priority task was woken.
 * @return true if the value was enqueued/copied, false otherwise.
 * @note Safe to call from ISR context.
 */
bool Imu_SampleReadyIsr_ImuDataTimestamp_write(uint32_t value,
                                               bool* high_prio_task_woken);
/**
 * @brief Force-write a value to signal ImuDataTimestamp (overwrite) from ISR
 * context.
 * @param value Value to write.
 * @param[out] high_prio_task_woken If non-NULL, will be set to true when a
 * higher-priority task was woken.
 * @return void
 * @note Safe to call from ISR context.
 */
void Imu_SampleReadyIsr_ImuDataTimestamp_write_force(
    uint32_t value, bool* high_prio_task_woken);

/**
 * @brief Write a value to signal ImuRaw from ISR context.
 * @param value Value to write.
 * @param[out] high_prio_task_woken If non-NULL, will be set to true when a
 * higher-priority task was woken.
 * @return true if the value was enqueued/copied, false otherwise.
 * @note Safe to call from ISR context.
 */
bool Imu_SampleReadyIsr_ImuRaw_write(imu_raw_t value,
                                     bool* high_prio_task_woken);
/**
 * @brief Force-write a value to signal ImuRaw (overwrite) from ISR context.
 * @param value Value to write.
 * @param[out] high_prio_task_woken If non-NULL, will be set to true when a
 * higher-priority task was woken.
 * @note Safe to call from ISR context.
 */
void Imu_SampleReadyIsr_ImuRaw_write_force(imu_raw_t value,
                                           bool* high_prio_task_woken);

/**
 * @brief Write a value to signal ImuDataTimestamp from ISR context.
 * @param value Value to write.
 * @param[out] high_prio_task_woken If non-NULL, will be set to true when a
 * higher-priority task was woken.
 * @return true if the value was enqueued/copied, false otherwise.
 * @note Safe to call from ISR context.
 */
bool Imu_SampleReadyIsr_ImuDataTimestamp_write(uint32_t value,
                                               bool* high_prio_task_woken);
/**
 * @brief Force-write a value to signal ImuDataTimestamp (overwrite) from ISR
 * context.
 * @param value Value to write.
 * @param[out] high_prio_task_woken If non-NULL, will be set to true when a
 * higher-priority task was woken.
 * @note Safe to call from ISR context.
 */
void Imu_SampleReadyIsr_ImuDataTimestamp_write_force(
    uint32_t value, bool* high_prio_task_woken);

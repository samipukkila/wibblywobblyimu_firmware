#pragma once
#include "FreeRTOS.h"
#include "queue.h"
#include "signal_types.h"
#include "stdbool.h"
#include "stdint.h"

/**
 * @brief Peek the latest value of signal ImuRaw (blocking).
 * @param[out] out_value Destination to receive the popped/peeked value.
 * @return true if a value was available and copied, false otherwise.
 */
bool Imu_Raw2Physical_ImuRaw_peek_block(imu_raw_t* out_value);
/**
 * @brief Peek the latest value of signal ImuRaw with timeout.
 * @param[out] out_value Destination to receive the value.
 * @param timeout_ms Timeout in milliseconds to wait for a value.
 * @return true if a value was available within timeout, false otherwise.
 */
bool Imu_Raw2Physical_ImuRaw_peek_timeout(imu_raw_t* out_value,
                                          uint32_t timeout_ms);
/**
 * @brief Read and remove the latest value of signal ImuRaw (blocking).
 * @param[out] out_value Destination to receive the popped value.
 * @return true if a value was received, false otherwise.
 */
bool Imu_Raw2Physical_ImuRaw_pop_block(imu_raw_t* out_value);
/**
 * @brief Read and remove the latest value of signal ImuRaw with timeout.
 * @param[out] out_value Destination to receive the popped value.
 * @param timeout_ms Timeout in milliseconds to wait for a value.
 * @return true if a value was received within timeout, false otherwise.
 */
bool Imu_Raw2Physical_ImuRaw_pop_timeout(imu_raw_t* out_value,
                                         uint32_t timeout_ms);

/**
 * @brief Write a value to signal ImuPhysical (blocking).
 * @param value Value to write.
 * @return true if the value was enqueued/copied, false otherwise.
 */
bool Imu_Raw2Physical_ImuPhysical_write_block(imu_float_t value);
/**
 * @brief Write a value to signal ImuPhysical with timeout.
 * @param value Value to write.
 * @param timeout_ms Timeout in milliseconds to wait.
 * @return true if the value was enqueued within timeout, false otherwise.
 */
bool Imu_Raw2Physical_ImuPhysical_write_timeout(imu_float_t value,
                                                uint32_t timeout_ms);
/**
 * @brief Force-write a value to signal ImuPhysical (overwrite).
 * @param value Value to write.
 * @return true if the operation succeeded.
 */
bool Imu_Raw2Physical_ImuPhysical_write_force(imu_float_t value);

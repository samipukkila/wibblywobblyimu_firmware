#pragma once
#include "FreeRTOS.h"
#include "queue.h"
#include "signal_types.h"
#include "stdbool.h"
#include "stdint.h"

/**
 * @brief Peek the latest value of signal ImuDataTimestamp (blocking).
 * @param[out] out_value Destination to receive the popped/peeked value.
 * @return true if a value was available and copied, false otherwise.
 */
bool Imu_DelayMonitor_ImuDataTimestamp_peek_block(uint32_t* out_value);
/**
 * @brief Peek the latest value of signal ImuDataTimestamp with timeout.
 * @param[out] out_value Destination to receive the value.
 * @param timeout_ms Timeout in milliseconds to wait for a value.
 * @return true if a value was available within timeout, false otherwise.
 */
bool Imu_DelayMonitor_ImuDataTimestamp_peek_timeout(uint32_t* out_value,
                                                    uint32_t timeout_ms);
/**
 * @brief Read and remove the latest value of signal ImuDataTimestamp
 * (blocking).
 * @param[out] out_value Destination to receive the popped value.
 * @return true if a value was received, false otherwise.
 */
bool Imu_DelayMonitor_ImuDataTimestamp_pop_block(uint32_t* out_value);
/**
 * @brief Read and remove the latest value of signal ImuDataTimestamp with
 * timeout.
 * @param[out] out_value Destination to receive the popped value.
 * @param timeout_ms Timeout in milliseconds to wait for a value.
 * @return true if a value was received within timeout, false otherwise.
 */
bool Imu_DelayMonitor_ImuDataTimestamp_pop_timeout(uint32_t* out_value,
                                                   uint32_t timeout_ms);

/**
 * @brief Peek the latest value of signal ImuAccelSentTimestamp (blocking).
 * @param[out] out_value Destination to receive the popped/peeked value.
 * @return true if a value was available and copied, false otherwise.
 */
bool Imu_DelayMonitor_ImuAccelSentTimestamp_peek_block(uint32_t* out_value);
/**
 * @brief Peek the latest value of signal ImuAccelSentTimestamp with timeout.
 * @param[out] out_value Destination to receive the value.
 * @param timeout_ms Timeout in milliseconds to wait for a value.
 * @return true if a value was available within timeout, false otherwise.
 */
bool Imu_DelayMonitor_ImuAccelSentTimestamp_peek_timeout(uint32_t* out_value,
                                                         uint32_t timeout_ms);
/**
 * @brief Read and remove the latest value of signal ImuAccelSentTimestamp
 * (blocking).
 * @param[out] out_value Destination to receive the popped value.
 * @return true if a value was received, false otherwise.
 */
bool Imu_DelayMonitor_ImuAccelSentTimestamp_pop_block(uint32_t* out_value);
/**
 * @brief Read and remove the latest value of signal ImuAccelSentTimestamp with
 * timeout.
 * @param[out] out_value Destination to receive the popped value.
 * @param timeout_ms Timeout in milliseconds to wait for a value.
 * @return true if a value was received within timeout, false otherwise.
 */
bool Imu_DelayMonitor_ImuAccelSentTimestamp_pop_timeout(uint32_t* out_value,
                                                        uint32_t timeout_ms);

/**
 * @brief Peek the latest value of signal ImuGyroSentTimestamp (blocking).
 * @param[out] out_value Destination to receive the popped/peeked value.
 * @return true if a value was available and copied, false otherwise.
 */
bool Imu_DelayMonitor_ImuGyroSentTimestamp_peek_block(uint32_t* out_value);
/**
 * @brief Peek the latest value of signal ImuGyroSentTimestamp with timeout.
 * @param[out] out_value Destination to receive the value.
 * @param timeout_ms Timeout in milliseconds to wait for a value.
 * @return true if a value was available within timeout, false otherwise.
 */
bool Imu_DelayMonitor_ImuGyroSentTimestamp_peek_timeout(uint32_t* out_value,
                                                        uint32_t timeout_ms);
/**
 * @brief Read and remove the latest value of signal ImuGyroSentTimestamp
 * (blocking).
 * @param[out] out_value Destination to receive the popped value.
 * @return true if a value was received, false otherwise.
 */
bool Imu_DelayMonitor_ImuGyroSentTimestamp_pop_block(uint32_t* out_value);
/**
 * @brief Read and remove the latest value of signal ImuGyroSentTimestamp with
 * timeout.
 * @param[out] out_value Destination to receive the popped value.
 * @param timeout_ms Timeout in milliseconds to wait for a value.
 * @return true if a value was received within timeout, false otherwise.
 */
bool Imu_DelayMonitor_ImuGyroSentTimestamp_pop_timeout(uint32_t* out_value,
                                                       uint32_t timeout_ms);

/**
 * @brief Write a value to signal ImuDelayRecord (blocking).
 * @param value Value to write.
 * @return true if the value was enqueued/copied, false otherwise.
 */
bool Imu_DelayMonitor_ImuDelayRecord_write_block(imu_delay_record_t value);
/**
 * @brief Write a value to signal ImuDelayRecord with timeout.
 * @param value Value to write.
 * @param timeout_ms Timeout in milliseconds to wait.
 * @return true if the value was enqueued within timeout, false otherwise.
 */
bool Imu_DelayMonitor_ImuDelayRecord_write_timeout(imu_delay_record_t value,
                                                   uint32_t timeout_ms);
/**
 * @brief Force-write a value to signal ImuDelayRecord (overwrite).
 * @param value Value to write.
 * @return true if the operation succeeded.
 */
bool Imu_DelayMonitor_ImuDelayRecord_write_force(imu_delay_record_t value);

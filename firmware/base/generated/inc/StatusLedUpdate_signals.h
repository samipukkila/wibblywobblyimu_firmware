#pragma once
#include "FreeRTOS.h"
#include "queue.h"
#include "signal_types.h"
#include "stdbool.h"
#include "stdint.h"

/**
 * @brief Peek the latest value of signal CanBusStatus (blocking).
 * @param[out] out_value Destination to receive the popped/peeked value.
 * @return true if a value was available and copied, false otherwise.
 */
bool StatusLedUpdate_CanBusStatus_peek_block(can_bus_status_t* out_value);
/**
 * @brief Peek the latest value of signal CanBusStatus with timeout.
 * @param[out] out_value Destination to receive the value.
 * @param timeout_ms Timeout in milliseconds to wait for a value.
 * @return true if a value was available within timeout, false otherwise.
 */
bool StatusLedUpdate_CanBusStatus_peek_timeout(can_bus_status_t* out_value,
                                               uint32_t timeout_ms);
/**
 * @brief Read and remove the latest value of signal CanBusStatus (blocking).
 * @param[out] out_value Destination to receive the popped value.
 * @return true if a value was received, false otherwise.
 */
bool StatusLedUpdate_CanBusStatus_pop_block(can_bus_status_t* out_value);
/**
 * @brief Read and remove the latest value of signal CanBusStatus with timeout.
 * @param[out] out_value Destination to receive the popped value.
 * @param timeout_ms Timeout in milliseconds to wait for a value.
 * @return true if a value was received within timeout, false otherwise.
 */
bool StatusLedUpdate_CanBusStatus_pop_timeout(can_bus_status_t* out_value,
                                              uint32_t timeout_ms);

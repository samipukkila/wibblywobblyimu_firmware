#pragma once
#include "FreeRTOS.h"
#include "queue.h"
#include "signal_types.h"
#include "stdbool.h"
#include "stdint.h"

/**
 * @brief Write a value to signal CanBusStatus (blocking).
 * @param value Value to write.
 * @return true if the value was enqueued/copied, false otherwise.
 */
bool Can_Manager_CanBusStatus_write_block(can_bus_status_t value);
/**
 * @brief Write a value to signal CanBusStatus with timeout.
 * @param value Value to write.
 * @param timeout_ms Timeout in milliseconds to wait.
 * @return true if the value was enqueued within timeout, false otherwise.
 */
bool Can_Manager_CanBusStatus_write_timeout(can_bus_status_t value,
                                            uint32_t timeout_ms);
/**
 * @brief Force-write a value to signal CanBusStatus (overwrite).
 * @param value Value to write.
 * @return true if the operation succeeded.
 */
bool Can_Manager_CanBusStatus_write_force(can_bus_status_t value);

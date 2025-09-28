#ifndef CAN_HAL_H_
#define CAN_HAL_H_

#include <stdbool.h>
#include <stdint.h>

typedef void (*CanHal_RxCallbackFunction_t)(uint32_t msg_id, uint32_t msg_len,
                                            const uint8_t* const data);

/**
 * @brief Initializes the CAN hardware abstraction layer
 * @return 0 on success
 */
uint8_t CanHal_Init(void);

/**
 * @brief Sends a CAN message (non-blocking)
 * @param msg_id The CAN message identifier
 * @param msg_len Length of the message data in bytes
 * @param msg_data Pointer to the message data buffer
 * @param sent_callback Function pointer called when message is sent (can be
 * NULL)
 * @return 0 on success
 */
uint8_t CanHal_Send(uint32_t msg_id, uint32_t msg_len,
                    const uint8_t* const msg_data, void (*sent_callback)(void));

/**
 * @brief Sets the callback function for received CAN messages
 * @param callback Function pointer to be called when a message is received
 */
void CanHal_SetRxCallback(CanHal_RxCallbackFunction_t callback);

/**
 * @brief Checks if the CAN bus is operating normally
 * @return true if bus is healthy
 */
bool CanHal_BusIsHealthy(void);

#endif
#pragma once
#include "FreeRTOS.h"
#include "queue.h"

/**
 * @brief Initialize all generated FreeRTOS signal queues.
 * @return void
 *
 * Must be called prior to using any generated signal accessors.
 */
void FreertosSignalling_Init(void);

/** @brief Queue handle for signal ImuPhysical */
extern QueueHandle_t g_ImuPhysical_queue;
/** @brief Queue handle for signal ImuRaw */
extern QueueHandle_t g_ImuRaw_queue;
/** @brief Queue handle for signal ImuDataTimestamp */
extern QueueHandle_t g_ImuDataTimestamp_queue;
/** @brief Queue handle for signal ImuAccelSentTimestamp */
extern QueueHandle_t g_ImuAccelSentTimestamp_queue;
/** @brief Queue handle for signal ImuGyroSentTimestamp */
extern QueueHandle_t g_ImuGyroSentTimestamp_queue;
/** @brief Queue handle for signal ImuDelayRecord */
extern QueueHandle_t g_ImuDelayRecord_queue;
/** @brief Queue handle for signal CanBusStatus */
extern QueueHandle_t g_CanBusStatus_queue;

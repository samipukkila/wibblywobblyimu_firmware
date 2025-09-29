#ifndef COMMUNICATION_TASKS_H_
#define COMMUNICATION_TASKS_H_

/**
 * @brief Initialize communication hardware and related peripherals.
 *
 * This function must be called before starting the communication tasks.
 */
void CommunicationTasks_Init(void);

/**
 * @brief Create and start all communication-related tasks.
 *
 * This function creates and starts the tasks responsible for sending IMU data
 * over CAN.
 */
void CommunicationTasks_CreateAndStartTasks(void);

#endif
#ifndef CAN_MSG_SENDER_H_
#define CAN_MSG_SENDER_H_

#include "imu_driver.h"

/**
 * @brief Send IMU data (accelerometer and gyroscope) over CAN bus.
 *
 * @param imu_data Pointer to the imu_output_t structure containing the IMU
 * readings.
 * @return uint8_t Returns 0 on success
 */
uint8_t CanMsgSender_SendImuData(const imu_output_t *imu_data);

/**
 * @brief Send IMU delay data over CAN bus.
 *
 * @return uint8_t Returns 0 on success
 */
uint8_t CanMsgSender_SendImuDelayData(void);

#endif
/**
 * @file imu_driver.h
 * @brief IMU driver interface for initialization and configuration.
 *
 * Provides functions to initialize and configure the IMU hardware.
 */
#ifndef IMU_DRIVER_H_
#define IMU_DRIVER_H_

#include <stdint.h>

/**
 * @brief Initialize the IMU hardware.
 *
 * This function initializes and configures the IMU and should be called once
 * after power-up.
 *
 * @return RETURN_CODE_OK on success, RETURN_CODE_ERROR on failure.
 */
uint8_t ImuDriver_Init(void);

/**
 * @brief Configure the IMU hardware.
 *
 * This function sets up the IMU registers for operation.
 *
 * @return RETURN_CODE_OK on success, RETURN_CODE_ERROR on failure.
 */
uint8_t ImuDriver_Config(void);

#endif
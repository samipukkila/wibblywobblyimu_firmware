#ifndef IMU_DRIVER_H_
#define IMU_DRIVER_H_

#include <stdint.h>

#include "signal_types.h"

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

imu_float_t ImuDriver_RawDataToOutput(const imu_raw_t raw);

#endif

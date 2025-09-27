#ifndef IMU_DRIVER_H_
#define IMU_DRIVER_H_

#include <stdint.h>

typedef struct {
  float acceleration[3];      // X, Y, Z axes m/s^2
  float angular_velocity[3];  // X, Y, Z axes rad/s
} imu_output_t;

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

/**
 * @brief Waits for and retrieves IMU sensor data with FreeRTOS queue blocking.
 *
 * This function blocks until new IMU data is available and returns the sensor
 * physical readings.
 *
 * @return imu_output_t Structure containing the latest IMU measurements
 */
imu_output_t ImuDriver_WaitForData(void);

#endif
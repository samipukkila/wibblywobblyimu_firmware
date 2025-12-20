#ifndef IMU_ISRS_H_
#define IMU_ISRS_H_

/**
 * @brief Initialize IMU interrupt service routines.
 *
 * Configures and enables any hardware interrupt handlers needed by the IMU.
 *
 * @note Call during system startup before configuring the IMU.
 */
void Imu_SampleReadyIsr_Init(void);

#endif

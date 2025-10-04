#ifndef IMU_DELAY_ANALYZER_H_
#define IMU_DELAY_ANALYZER_H_
#include <stdint.h>

/**
 * @brief Mark the timestamp of the latest IMU readout event.
 */
void ImuDelayAnalyzer_OnImuReadout(void);

/**
 * @brief Mark the timestamp and calculate delay for accelerometer data sent
 * over CAN.
 */
void ImuDelayAnalyzer_OnImuAccelSent(void);

/**
 * @brief Mark the timestamp and calculate delay for gyroscope data sent over
 * CAN.
 */
void ImuDelayAnalyzer_OnImuGyroSent(void);

/**
 * @brief Get the delay (in microseconds) between IMU readout and accelerometer
 * CAN transmission.
 * @return Delay in microseconds.
 */
uint32_t ImuDelayAnalyzer_GetAccelDelay(void);

/**
 * @brief Get the delay (in microseconds) between IMU readout and gyroscope CAN
 * transmission.
 * @return Delay in microseconds.
 */
uint32_t ImuDelayAnalyzer_GetGyroDelay(void);

#endif

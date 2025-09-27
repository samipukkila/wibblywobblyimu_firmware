#ifndef IMU_SPI_H_
#define IMU_SPI_H_

#include <stdint.h>

#define IMU_SPI_MAX_READ_LEN (14u)

typedef void (*ImuSpi_ReadDmaReadyFunction)(uint8_t *, uint16_t);
typedef void (*ImuSpi_OnInterruptFunction)(void);

/**
 * @brief Write a single byte to an IMU register over SPI (blocking).
 *
 * Note: This function only supports writing a single byte at a time
 * and it happens to be enough for the IMU operations used in this project.
 *
 * @param handle Pointer to the SPI handle (must not be NULL).
 * @param reg Register address to write to.
 * @param bufp Pointer to the data buffer (must not be NULL, must point to at
 * least one byte).
 * @param len Length of data to write. Must be 1.
 * @return 0 on success, 1 on error (invalid args, busy, or HAL failure).
 */
int32_t ImuSpi_WriteSync(void *handle, uint8_t reg, const uint8_t *bufp,
                         uint16_t len);

/**
 * @brief Read bytes from an IMU register over SPI (blocking).
 *
 * @param handle Pointer to the SPI handle (must not be NULL).
 * @param reg Register address to read from.
 * @param bufp Pointer to the buffer to store read data (must not be NULL).
 * @param len Number of bytes to read (must be <= IMU_SPI_MAX_READ_LEN).
 * @return 0 on success, 1 on error (invalid args, busy, or HAL failure).
 */
int32_t ImuSpi_ReadSync(void *handle, uint8_t reg, uint8_t *bufp, uint16_t len);

/**
 * @brief Delay for a given number of milliseconds (uses FreeRTOS vTaskDelay).
 *
 * @param ms Number of milliseconds to delay.
 */
void ImuSpi_Delay(uint32_t ms);

/**
 * @brief Start a DMA-based read from an IMU register over SPI (non-blocking).
 *
 * @param handle Pointer to the SPI handle (must not be NULL).
 * @param reg Register address to read from.
 * @param len Number of bytes to read (must be <= IMU_SPI_MAX_READ_LEN).
 * @param read_ready_callback Callback to invoke when read completes (must not
 * be NULL). The callback receives a pointer to the read data and the number of
 * bytes read. The callback is invoked from the SPI IRQ context
 * @return 0 on success, 1 on error (invalid args, busy, or HAL failure).
 */
int32_t ImuSpi_ReadDma(void *handle, uint8_t reg, uint16_t len,
                       ImuSpi_ReadDmaReadyFunction read_ready_callback);

/**
 * @brief Set the callback function for IMU INT1 interrupt.
 *
 * @param callback Function to call on INT1 interrupt (can be NULL to disable).
 */
void ImuSpi_SetInt1Callback(ImuSpi_OnInterruptFunction callback);

/**
 * @brief Set the callback function for IMU INT2 interrupt.
 *
 * @param callback Function to call on INT2 interrupt (can be NULL to disable).
 */
void ImuSpi_SetInt2Callback(ImuSpi_OnInterruptFunction callback);

#endif
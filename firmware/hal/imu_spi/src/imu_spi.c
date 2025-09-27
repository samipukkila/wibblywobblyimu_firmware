#include "imu_spi.h"

#include <FreeRTOS.h>
#include <stdbool.h>
#include <stm32f1xx_hal.h>
#include <string.h>
#include <task.h>

#include "gpio.h"
#include "spi.h"

#define IMU_SPI_READ_BUF_LEN (IMU_SPI_MAX_READ_LEN + 1u)

static uint8_t s_dma_send_buffer[IMU_SPI_READ_BUF_LEN] = {0};
static uint8_t s_dma_receive_buffer[IMU_SPI_READ_BUF_LEN] = {0};
static bool s_dma_in_progress = false;

static ImuSpi_ReadDmaReadyFunction s_dma_read_ready_callback = NULL;

static ImuSpi_OnInterruptFunction s_int1_callback = NULL;
static ImuSpi_OnInterruptFunction s_int2_callback = NULL;

int32_t ImuSpi_WriteSync(void *handle, uint8_t reg, const uint8_t *bufp,
                         uint16_t len) {
  (void)handle;
  if (len != 1) {
    return 1;
  }
  if (bufp == NULL) {
    return 1;
  }
  if (s_dma_in_progress) {
    return 1;
  }

  uint8_t send_buffer[2] = {reg, bufp[0]};

  HAL_GPIO_WritePin(imu_cs_GPIO_Port, imu_cs_Pin, GPIO_PIN_RESET);
  HAL_StatusTypeDef retval = HAL_SPI_Transmit(&hspi1, send_buffer, 2u, 1000u);
  HAL_GPIO_WritePin(imu_cs_GPIO_Port, imu_cs_Pin, GPIO_PIN_SET);

  if (retval != HAL_OK) {
    return 1;
  }

  return 0;
}

int32_t ImuSpi_ReadSync(void *handle, uint8_t reg, uint8_t *bufp,
                        uint16_t len) {
  (void)handle;
  if (bufp == NULL) {
    return 1;
  }
  if (len > IMU_SPI_MAX_READ_LEN) {
    return 1;
  }
  if (s_dma_in_progress) {
    return 1;
  }

  uint8_t send_buffer[IMU_SPI_READ_BUF_LEN] = {0};
  uint8_t receive_buffer[IMU_SPI_READ_BUF_LEN] = {0};

  send_buffer[0] = (reg | 0x80);

  HAL_GPIO_WritePin(imu_cs_GPIO_Port, imu_cs_Pin, GPIO_PIN_RESET);
  HAL_StatusTypeDef retval = HAL_SPI_TransmitReceive(
      &hspi1, send_buffer, receive_buffer, len + 1u, 1000u);
  HAL_GPIO_WritePin(imu_cs_GPIO_Port, imu_cs_Pin, GPIO_PIN_SET);

  if (retval != HAL_OK) {
    return 1;
  }

  // Skip the first byte which is the register address
  memcpy(bufp, receive_buffer + 1, len);

  return 0;
}

void ImuSpi_Delay(uint32_t ms) { vTaskDelay(pdMS_TO_TICKS(ms)); }

int32_t ImuSpi_ReadDma(uint8_t reg, uint16_t len,
                       ImuSpi_ReadDmaReadyFunction read_ready_callback) {
  if (len > IMU_SPI_MAX_READ_LEN) {
    return 1;
  }
  if (s_dma_in_progress) {
    return 1;
  }

  s_dma_read_ready_callback = read_ready_callback;
  s_dma_send_buffer[0] = (reg | 0x80);

  HAL_GPIO_WritePin(imu_cs_GPIO_Port, imu_cs_Pin, GPIO_PIN_RESET);

  HAL_StatusTypeDef retval = HAL_SPI_TransmitReceive_DMA(
      &hspi1, s_dma_send_buffer, s_dma_receive_buffer, len + 1u);

  if (retval != HAL_OK) {
    HAL_GPIO_WritePin(imu_cs_GPIO_Port, imu_cs_Pin, GPIO_PIN_SET);
    return 1;
  }

  s_dma_in_progress = true;

  return 0;
}

void ImuSpi_SetInt1Callback(ImuSpi_OnInterruptFunction callback) {
  s_int1_callback = callback;
}

void ImuSpi_SetInt2Callback(ImuSpi_OnInterruptFunction callback) {
  s_int2_callback = callback;
}

void __attribute__((used)) HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi) {
  if (hspi->Instance == hspi1.Instance) {
    HAL_GPIO_WritePin(imu_cs_GPIO_Port, imu_cs_Pin, GPIO_PIN_SET);
    s_dma_in_progress = false;

    if (s_dma_read_ready_callback != NULL) {
      // Skip the first byte which is the register
      // address
      s_dma_read_ready_callback(s_dma_receive_buffer + 1,
                                hspi->RxXferSize - 1u);
    }
  }
}

void __attribute__((used)) HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
  if (GPIO_Pin == imu_int1_Pin) {
    if (s_int1_callback != NULL) {
      s_int1_callback();
    }
  } else if (GPIO_Pin == imu_int2_Pin) {
    if (s_int2_callback != NULL) {
      s_int2_callback();
    }
  }
}
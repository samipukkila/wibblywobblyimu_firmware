#include "imu_driver.h"

#include "FreeRTOS.h"
#include "debug_markers.h"
#include "imu_execution_analyzers.h"
#include "imu_spi.h"
#include "lsm6dsr_reg.h"
#include "queue.h"
#include "return_codes.h"

#define BOOT_TIME_MS (10u)
#define DEG_IN_RAD (0.0174532925f)
#define G_IN_MS2 (9.80665f)

#define IMU_RAW_OUTPUT_QUEUE_LENGTH 1u
#define IMU_RAW_OUTPUT_ITEM_SIZE 12u

static QueueHandle_t s_imu_raw_output_queue;
static StaticQueue_t s_imu_raw_output_queue_data;
uint8_t s_imu_raw_output_queue_storage[IMU_RAW_OUTPUT_QUEUE_LENGTH *
                                       IMU_RAW_OUTPUT_ITEM_SIZE];

static const stmdev_ctx_t s_imu_ctx = {
    .write_reg = ImuSpi_WriteSync,
    .read_reg = ImuSpi_ReadSync,
    .mdelay = ImuSpi_Delay,
    .handle = NULL,
};

uint8_t ImuDriver_Config(void) {
  uint8_t who_am_i_res = 0;
  if (lsm6dsr_device_id_get(&s_imu_ctx, &who_am_i_res) != 0) {
    return RETURN_CODE_ERROR;
  }
  if (who_am_i_res != LSM6DSR_ID) {
    return RETURN_CODE_ERROR;
  }

  if (lsm6dsr_reset_set(&s_imu_ctx, PROPERTY_ENABLE) != 0) {
    return RETURN_CODE_ERROR;
  }

  uint8_t rst = 0u;
  do {
    if (lsm6dsr_reset_get(&s_imu_ctx, &rst) != 0) {
      return RETURN_CODE_ERROR;
    }
  } while (rst);

  if (lsm6dsr_i3c_disable_set(&s_imu_ctx, LSM6DSR_I3C_DISABLE) != 0) {
    return RETURN_CODE_ERROR;
  }
  if (lsm6dsr_block_data_update_set(&s_imu_ctx, PROPERTY_ENABLE) != 0) {
    return RETURN_CODE_ERROR;
  }

  if (lsm6dsr_xl_data_rate_set(&s_imu_ctx, LSM6DSR_XL_ODR_833Hz) != 0) {
    return RETURN_CODE_ERROR;
  }
  if (lsm6dsr_gy_data_rate_set(&s_imu_ctx, LSM6DSR_GY_ODR_833Hz) != 0) {
    return RETURN_CODE_ERROR;
  }

  if (lsm6dsr_xl_power_mode_set(&s_imu_ctx, LSM6DSR_HIGH_PERFORMANCE_MD) != 0) {
    return RETURN_CODE_ERROR;
  }
  if (lsm6dsr_gy_power_mode_set(&s_imu_ctx, LSM6DSR_GY_HIGH_PERFORMANCE) != 0) {
    return RETURN_CODE_ERROR;
  }

  if (lsm6dsr_xl_full_scale_set(&s_imu_ctx, LSM6DSR_2g) != 0) {
    return RETURN_CODE_ERROR;
  }
  if (lsm6dsr_gy_full_scale_set(&s_imu_ctx, LSM6DSR_125dps) != 0) {
    return RETURN_CODE_ERROR;
  }

  if (lsm6dsr_xl_filter_lp2_set(&s_imu_ctx, PROPERTY_DISABLE) != 0) {
    return RETURN_CODE_ERROR;
  }
  if (lsm6dsr_gy_filter_lp1_set(&s_imu_ctx, PROPERTY_DISABLE) != 0) {
    return RETURN_CODE_ERROR;
  }

  if (lsm6dsr_pin_polarity_set(&s_imu_ctx, LSM6DSR_ACTIVE_HIGH) != 0) {
    return RETURN_CODE_ERROR;
  }

  lsm6dsr_pin_int1_route_t int1_route = {PROPERTY_DISABLE};
  int1_route.int1_ctrl.int1_drdy_xl = PROPERTY_ENABLE;
  int1_route.int1_ctrl.int1_drdy_g = PROPERTY_ENABLE;
  if (lsm6dsr_pin_int1_route_set(&s_imu_ctx, &int1_route) != 0) {
    return RETURN_CODE_ERROR;
  }

  return RETURN_CODE_OK;
}

float ImuDriver_RawAccelToMs2(int16_t input) {
  return lsm6dsr_from_fs2g_to_mg(input) / 1000.0f * G_IN_MS2;
}

float ImuDriver_RawGyroToRadPerSec(int16_t input) {
  return lsm6dsr_from_fs125dps_to_mdps(input) / 1000.0f * DEG_IN_RAD;
}

static imu_output_t ImuDriver_RawDataToOutput(
    const uint8_t raw_data[IMU_RAW_OUTPUT_ITEM_SIZE]) {
  uint16_t angular_velocity_x = (int16_t)raw_data[1];
  angular_velocity_x = (angular_velocity_x * 256) + (int16_t)raw_data[0];

  uint16_t angular_velocity_y = (int16_t)raw_data[3];
  angular_velocity_y = (angular_velocity_y * 256) + (int16_t)raw_data[2];

  uint16_t angular_velocity_z = (int16_t)raw_data[5];
  angular_velocity_z = (angular_velocity_z * 256) + (int16_t)raw_data[4];

  uint16_t acceleration_x = (int16_t)raw_data[7];
  acceleration_x = (acceleration_x * 256) + (int16_t)raw_data[6];

  uint16_t acceleration_y = (int16_t)raw_data[9];
  acceleration_y = (acceleration_y * 256) + (int16_t)raw_data[8];

  uint16_t acceleration_z = (int16_t)raw_data[11];
  acceleration_z = (acceleration_z * 256) + (int16_t)raw_data[10];

  imu_output_t imu_out = {
      .angular_velocity =
          {
              ImuDriver_RawGyroToRadPerSec(angular_velocity_x),
              ImuDriver_RawGyroToRadPerSec(angular_velocity_y),
              ImuDriver_RawGyroToRadPerSec(angular_velocity_z),
          },
      .acceleration = {
          ImuDriver_RawAccelToMs2(acceleration_x),
          ImuDriver_RawAccelToMs2(acceleration_y),
          ImuDriver_RawAccelToMs2(acceleration_z),
      }};

  return imu_out;
}

imu_output_t ImuDriver_WaitForData(void) {
  uint8_t raw_data_buffer[IMU_RAW_OUTPUT_ITEM_SIZE];

  (void)xQueueReceive(s_imu_raw_output_queue, raw_data_buffer, portMAX_DELAY);
  ExecutionAnalyzer_End(&g_imu_exec_int_2_decoding);
  DebugMarkers_SetDbg1(false);

  ExecutionAnalyzer_Begin(&g_imu_exec_data_decoding);
  imu_output_t imu_out = ImuDriver_RawDataToOutput(raw_data_buffer);
  ExecutionAnalyzer_End(&g_imu_exec_data_decoding);

  return imu_out;
}

static void ImuDriver_DataReadCallback(uint8_t *data, uint16_t len) {
  if (len != IMU_RAW_OUTPUT_ITEM_SIZE) {
    return;
  }
  ExecutionAnalyzer_Begin(&g_imu_exec_read_receive_int);
  BaseType_t xHigherPriorityTaskWoken;

  (void)xQueueSendToBackFromISR(s_imu_raw_output_queue, data,
                                &xHigherPriorityTaskWoken);

  ExecutionAnalyzer_End(&g_imu_exec_read_receive_int);
  if (xHigherPriorityTaskWoken) {
    portYIELD_FROM_ISR(pdTRUE);
  }
}

static void ImuDriver_Int1Callback(void) {
  ExecutionAnalyzer_Begin(&g_imu_exec_read_start_int);
  ExecutionAnalyzer_Begin(&g_imu_exec_int_2_decoding);
  DebugMarkers_SetDbg1(true);

  ImuSpi_ReadDma(LSM6DSR_OUTX_L_G, 12u, ImuDriver_DataReadCallback);

  ExecutionAnalyzer_End(&g_imu_exec_read_start_int);
}

static void ImuDriver_Int2Callback(void) {}

uint8_t ImuDriver_Init(void) {
  s_imu_raw_output_queue = xQueueCreateStatic(
      IMU_RAW_OUTPUT_QUEUE_LENGTH, IMU_RAW_OUTPUT_ITEM_SIZE,
      s_imu_raw_output_queue_storage, &s_imu_raw_output_queue_data);

  if (s_imu_raw_output_queue == NULL) {
    return RETURN_CODE_ERROR;
  }

  ImuSpi_SetInt1Callback(ImuDriver_Int1Callback);
  ImuSpi_SetInt2Callback(ImuDriver_Int2Callback);

  s_imu_ctx.mdelay(BOOT_TIME_MS);
  const uint8_t retval = ImuDriver_Config();

  return retval;
}

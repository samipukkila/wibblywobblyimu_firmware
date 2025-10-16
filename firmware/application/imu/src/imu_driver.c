#include "imu_driver.h"

#include "FreeRTOS.h"
#include "imu_delay_analyzer.h"
#include "imu_spi.h"
#include "lsm6dsr_reg.h"
#include "profiler.h"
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

static float fclamp(float value, float min, float max) {
  if (value < min) {
    return min;
  }
  if (value > max) {
    return max;
  }

  return value;
}

float ImuDriver_RawAccelToMs2(int16_t input) {
  const float converted_value = lsm6dsr_from_fs2g_to_mg(input);

  // https://community.st.com/t5/mems-sensors/lsm6dsr-gyro-sensor-angular-rate-sensitvity-and-calculation/td-p/81508
  const float clamped_value = fclamp(converted_value, -2000.0f, 2000.0f);

  return clamped_value / 1000.0f * G_IN_MS2;
}

float ImuDriver_RawGyroToRadPerSec(int16_t input) {
  const float converted_value = lsm6dsr_from_fs125dps_to_mdps(input);

  // https://community.st.com/t5/mems-sensors/lsm6dsr-gyro-sensor-angular-rate-sensitvity-and-calculation/td-p/81508
  const float clamped_value = fclamp(converted_value, -125000.0f, 125000.0f);

  return clamped_value / 1000.0f * DEG_IN_RAD;
}

static inline int16_t ImuDriver_DecodeInt16(uint8_t lsb, int8_t msb) {
  int16_t converted_value = (int16_t)lsb | (((int16_t)msb) << 8);
  return converted_value;
}

static imu_output_t ImuDriver_RawDataToOutput(
    const uint8_t raw_data[IMU_RAW_OUTPUT_ITEM_SIZE]) {
  int16_t angular_velocity_x = ImuDriver_DecodeInt16(raw_data[0], raw_data[1]);
  int16_t angular_velocity_y = ImuDriver_DecodeInt16(raw_data[2], raw_data[3]);
  int16_t angular_velocity_z = ImuDriver_DecodeInt16(raw_data[4], raw_data[5]);

  int16_t acceleration_x = ImuDriver_DecodeInt16(raw_data[6], raw_data[7]);
  int16_t acceleration_y = ImuDriver_DecodeInt16(raw_data[8], raw_data[9]);
  int16_t acceleration_z = ImuDriver_DecodeInt16(raw_data[10], raw_data[11]);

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

FUNC_PROF_DECLARE(ImuDriver_WaitForData);
imu_output_t ImuDriver_WaitForData(void) {
  uint8_t raw_data_buffer[IMU_RAW_OUTPUT_ITEM_SIZE];

  (void)xQueueReceive(s_imu_raw_output_queue, raw_data_buffer, portMAX_DELAY);
  FUNC_PROF_BEGIN(ImuDriver_WaitForData);

  imu_output_t imu_out = ImuDriver_RawDataToOutput(raw_data_buffer);

  FUNC_PROF_END(ImuDriver_WaitForData);
  return imu_out;
}

FUNC_PROF_DECLARE(ImuDriver_DataReadCallback);
static void ImuDriver_DataReadCallback(uint8_t *data, uint16_t len) {
  if (len != IMU_RAW_OUTPUT_ITEM_SIZE) {
    return;
  }
  FUNC_PROF_BEGIN(ImuDriver_DataReadCallback);
  BaseType_t xHigherPriorityTaskWoken;

  (void)xQueueSendToBackFromISR(s_imu_raw_output_queue, data,
                                &xHigherPriorityTaskWoken);

  FUNC_PROF_END(ImuDriver_DataReadCallback);
  if (xHigherPriorityTaskWoken) {
    portYIELD_FROM_ISR(pdTRUE);
  }
}

FUNC_PROF_DECLARE(ImuDriver_Int1Callback);
static void ImuDriver_Int1Callback(void) {
  FUNC_PROF_BEGIN(ImuDriver_Int1Callback);

  ImuDelayAnalyzer_OnImuReadout();

  ImuSpi_ReadDma(LSM6DSR_OUTX_L_G, 12u, ImuDriver_DataReadCallback);

  FUNC_PROF_END(ImuDriver_Int1Callback);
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

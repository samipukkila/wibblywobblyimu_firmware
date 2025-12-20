#include "imu_sample_ready_isr.h"

#include "Imu_SampleReadyIsr_signals.h"
#include "imu_driver.h"
#include "imu_spi.h"
#include "lsm6dsr_reg.h"
#include "profiler.h"
#include "stdbool.h"
#include "stdint.h"
#include "tick_us.h"

FUNC_PROF_DECLARE(Imu_SampleReadyIsr_DataReadCallback);
static void Imu_SampleReadyIsr_DataReadCallback(uint8_t *data, uint16_t len) {
  if (len != sizeof(imu_raw_t)) {
    return;
  }
  FUNC_PROF_BEGIN(Imu_SampleReadyIsr_DataReadCallback);
  bool high_prio_task_woken;
  imu_raw_t *data_ptr = (imu_raw_t *)data;
  Imu_SampleReadyIsr_ImuRaw_write_force(*data_ptr, &high_prio_task_woken);

  FUNC_PROF_END(Imu_SampleReadyIsr_DataReadCallback);
  if (high_prio_task_woken) {
    portYIELD_FROM_ISR(pdTRUE);
  }
}

FUNC_PROF_DECLARE(Imu_SampleReadyIsr_Int1Callback);
static void Imu_SampleReadyIsr_Int1Callback(void) {
  FUNC_PROF_BEGIN(Imu_SampleReadyIsr_Int1Callback);
  bool high_prio_task_woken;

  uint32_t imu_readout_time = TickUs_Micros();
  (void)Imu_SampleReadyIsr_ImuDataTimestamp_write_force(imu_readout_time,
                                                        &high_prio_task_woken);

  ImuSpi_ReadDma(LSM6DSR_OUTX_L_G, 12u, Imu_SampleReadyIsr_DataReadCallback);

  FUNC_PROF_END(Imu_SampleReadyIsr_Int1Callback);
  if (high_prio_task_woken) {
    portYIELD_FROM_ISR(pdTRUE);
  }
}

static void Imu_SampleReadyIsr_Int2Callback(void) {}

void Imu_SampleReadyIsr_Init(void) {
  ImuSpi_SetInt1Callback(Imu_SampleReadyIsr_Int1Callback);
  ImuSpi_SetInt2Callback(Imu_SampleReadyIsr_Int2Callback);
}

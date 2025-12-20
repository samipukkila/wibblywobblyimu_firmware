#include "imu_tasks.h"

#include "FreeRTOS.h"
#include "Imu_Raw2Physical_signals.h"
#include "imu_driver.h"
#include "imu_sample_ready_isr.h"

void Imu_Raw2Physical_Init(void) {
  Imu_SampleReadyIsr_Init();
  (void)ImuDriver_Init();
}

void Imu_Raw2Physical(void *parameters) {
  (void)parameters;
  imu_raw_t raw_data;
  imu_float_t physical_data;

  while (1) {
    (void)Imu_Raw2Physical_ImuRaw_pop_block(&raw_data);
    physical_data = ImuDriver_RawDataToOutput(raw_data);
    (void)Imu_Raw2Physical_ImuPhysical_write_force(physical_data);
  }
}

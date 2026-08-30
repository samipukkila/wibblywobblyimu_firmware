#include "imu_tasks.h"

#include "FreeRTOS.h"
#include "Imu_Raw2Physical_signals.h"
#include "imu_driver.h"
#include "imu_sample_ready_isr.h"

volatile float g_test_acceleration_x;
volatile float g_test_acceleration_y;
volatile float g_test_acceleration_z;
volatile float g_test_angular_velocity_x;
volatile float g_test_angular_velocity_y;
volatile float g_test_angular_velocity_z;

volatile uint32_t g_test_sample_counter;

static void Imu_SetTestVariables(const imu_float_t physical_data) {
  g_test_acceleration_x = physical_data.acceleration[0];
  g_test_acceleration_y = physical_data.acceleration[1];
  g_test_acceleration_z = physical_data.acceleration[2];
  g_test_angular_velocity_x = physical_data.angular_velocity[0];
  g_test_angular_velocity_y = physical_data.angular_velocity[1];
  g_test_angular_velocity_z = physical_data.angular_velocity[2];
  g_test_sample_counter++;
}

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
    Imu_SetTestVariables(physical_data);
    (void)Imu_Raw2Physical_ImuPhysical_write_force(physical_data);
  }
}

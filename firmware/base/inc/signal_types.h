#ifndef SIGNAL_TYPES_H_
#define SIGNAL_TYPES_H_
#include <stdint.h>

typedef struct {
  float acceleration[3];      // X, Y, Z axes m/s^2
  float angular_velocity[3];  // X, Y, Z axes rad/s
} imu_float_t;

typedef struct {
  uint8_t data[12];
} imu_raw_t;

typedef struct {
  uint32_t accel_avg_delay_us;
  uint32_t gyro_avg_delay_us;
} imu_delay_record_t;

typedef enum {
  CAN_BUS_STATUS_OK = 0,
  CAN_BUS_STATUS_ERROR,
} can_bus_status_t;

#endif

#include "debug_markers.h"

#include "gpio.h"
#include "main.h"

void DebugMarkers_SetDbg1(bool high) {
  HAL_GPIO_WritePin(dbg1_GPIO_Port, dbg1_Pin,
                    high ? GPIO_PIN_SET : GPIO_PIN_RESET);
}
void DebugMarkers_SetDbg2(bool high) {
  HAL_GPIO_WritePin(dbg2_GPIO_Port, dbg2_Pin,
                    high ? GPIO_PIN_SET : GPIO_PIN_RESET);
}
void DebugMarkers_SetDbg3(bool high) {
  HAL_GPIO_WritePin(dbg3_GPIO_Port, dbg3_Pin,
                    high ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

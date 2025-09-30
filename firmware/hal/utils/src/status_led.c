#include "status_led.h"

#include "gpio.h"
#include "tim.h"

#define SLOW_BLINK_TOGGLE_COUNT 1000u
#define FAST_BLINK_TOGGLE_COUNT 100u

static volatile StatusLed_Pattern current_pattern = STATUS_LED_PATTERN_OFF;
static volatile uint32_t toggle_counter = 0u;

void StatusLed_SetPattern(StatusLed_Pattern pattern) {
  current_pattern = pattern;
}

void StatusLed_ISR(void) {
  switch (current_pattern) {
    case STATUS_LED_PATTERN_BLINK_SLOW:
      if (SLOW_BLINK_TOGGLE_COUNT < toggle_counter) {
        HAL_GPIO_TogglePin(led_GPIO_Port, led_Pin);
        toggle_counter = 0u;
      }
      break;
    case STATUS_LED_PATTERN_BLINK_FAST:
      if (FAST_BLINK_TOGGLE_COUNT < toggle_counter) {
        HAL_GPIO_TogglePin(led_GPIO_Port, led_Pin);
        toggle_counter = 0u;
      }
      break;
    case STATUS_LED_PATTERN_CONSTANT:
      HAL_GPIO_WritePin(led_GPIO_Port, led_Pin, GPIO_PIN_SET);
      break;
    case STATUS_LED_PATTERN_OFF:
    default:
      HAL_GPIO_WritePin(led_GPIO_Port, led_Pin, GPIO_PIN_RESET);
      break;
  }

  toggle_counter++;
}
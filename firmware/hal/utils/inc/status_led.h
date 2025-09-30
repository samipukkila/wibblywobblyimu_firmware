#ifndef STATUS_LED_H_
#define STATUS_LED_H_

typedef enum {
  STATUS_LED_PATTERN_OFF = 0,
  STATUS_LED_PATTERN_CONSTANT,
  STATUS_LED_PATTERN_BLINK_SLOW,
  STATUS_LED_PATTERN_BLINK_FAST,
} StatusLed_Pattern;

void StatusLed_SetPattern(StatusLed_Pattern pattern);

#endif
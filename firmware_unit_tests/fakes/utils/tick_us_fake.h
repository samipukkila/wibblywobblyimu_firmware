#ifndef TICK_US_FAKE_H_
#define TICK_US_FAKE_H_

#include "fff.h"
#include "tick_us.h"

#ifdef __cplusplus
extern "C" {
#endif

FAKE_VALUE_FUNC(uint32_t, TickUs_GetTicks);
FAKE_VALUE_FUNC(uint32_t, TickUs_MaxTicks);

#ifdef __cplusplus
}
#endif

#endif /* TICK_US_FAKE_H_ */

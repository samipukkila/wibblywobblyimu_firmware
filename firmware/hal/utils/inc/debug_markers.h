#ifndef DEBUG_MARKERS_H_
#define DEBUG_MARKERS_H_

#include <stdbool.h>

/**
 * @brief Set the state of the DBG1 debug marker pin.
 *
 * @param high Whether to set the pin high or low
 */
void DebugMarkers_SetDbg1(bool high);

/**
 * @brief Set the state of the DBG2 debug marker pin.
 *
 * @param high Whether to set the pin high or low
 */
void DebugMarkers_SetDbg2(bool high);

/**
 * @brief Set the state of the DBG3 debug marker pin.
 *
 * @param high Whether to set the pin high or low
 */
void DebugMarkers_SetDbg3(bool high);

#endif
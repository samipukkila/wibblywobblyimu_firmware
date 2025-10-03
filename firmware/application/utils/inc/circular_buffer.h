#ifndef CIRCULAR_BUFFER_H_
#define CIRCULAR_BUFFER_H_
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
  uint8_t *buffer;
  uint16_t item_size;
  uint16_t buffer_length;

  uint16_t head;

  bool full;
} CircularBuffer_t;

#define CIRCULARBUFFER_INIT(DATA_BUFFER)                                      \
  {                                                                           \
    .buffer = (uint8_t *)DATA_BUFFER, .item_size = sizeof(DATA_BUFFER[0]),    \
    .buffer_length = sizeof(DATA_BUFFER) / sizeof(DATA_BUFFER[0]), .head = 0, \
    .full = false                                                             \
  }

uint8_t CircularBuffer_PutBack(CircularBuffer_t *cb, const void *const item);
uint16_t CircularBuffer_Size(const CircularBuffer_t *const cb);

#endif
#include "circular_buffer.h"

#include <string.h>

#include "return_codes.h"

uint8_t CircularBuffer_PutBack(CircularBuffer_t *cb, const void *const item) {
  if (cb == NULL || item == NULL || cb->buffer == NULL || cb->item_size == 0 ||
      cb->buffer_length == 0) {
    return RETURN_CODE_ERROR;
  }

  uint8_t *target = cb->buffer + (cb->head * cb->item_size);
  memcpy(target, item, cb->item_size);

  if ((cb->head + 1) == cb->buffer_length) {
    cb->full = true;
  }

  cb->head = (cb->head + 1) % cb->buffer_length;

  return RETURN_CODE_OK;
}

uint16_t CircularBuffer_Size(const CircularBuffer_t *const cb) {
  if (cb == NULL || cb->buffer == NULL || cb->item_size == 0 ||
      cb->buffer_length == 0) {
    return 0;
  }

  if (cb->full) {
    return cb->buffer_length;
  } else {
    return cb->head;
  }

  return 0;
}

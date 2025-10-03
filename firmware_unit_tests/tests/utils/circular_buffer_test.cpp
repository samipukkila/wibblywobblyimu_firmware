#include <fff.h>
#include <gtest/gtest.h>

extern "C" {
#include "circular_buffer.h"
#include "return_codes.h"
}

DEFINE_FFF_GLOBALS;

TEST(CircularBuffer_Size, AddingOneItemSucceeds) {
  // Given a circular buffer is initialized
  uint16_t buffer_data[3];
  CircularBuffer_t buffer = CIRCULARBUFFER_INIT(buffer_data);

  // When one item is added
  constexpr uint16_t value_to_add1 = 1u;
  CircularBuffer_PutBack(&buffer, &value_to_add1);

  // Then the first queue item should match
  EXPECT_EQ(buffer_data[0], value_to_add1);
}

TEST(CircularBuffer_Size, AddingMoreItemsOverflows) {
  // Given a circular buffer is initialized
  uint16_t buffer_data[3];
  CircularBuffer_t buffer = CIRCULARBUFFER_INIT(buffer_data);

  // When four items are added to a queue of length three
  constexpr uint16_t value_to_add1 = 1u;
  constexpr uint16_t value_to_add2 = 2u;
  constexpr uint16_t value_to_add3 = 3u;
  constexpr uint16_t value_to_add4 = 4u;
  CircularBuffer_PutBack(&buffer, &value_to_add1);
  CircularBuffer_PutBack(&buffer, &value_to_add2);
  CircularBuffer_PutBack(&buffer, &value_to_add3);
  CircularBuffer_PutBack(&buffer, &value_to_add4);

  // Then the first item is overwritten with the fourth item
  EXPECT_EQ(buffer_data[0], value_to_add4);
  EXPECT_EQ(buffer_data[1], value_to_add2);
  EXPECT_EQ(buffer_data[2], value_to_add3);
}

TEST(CircularBuffer_Size, ZeroItemsAddedLeadsToZeroSize) {
  // Given a circular buffer is initialized
  uint16_t buffer_data[3];
  CircularBuffer_t buffer = CIRCULARBUFFER_INIT(buffer_data);

  // When no items have been added

  // Then the size should be zero
  EXPECT_EQ(CircularBuffer_Size(&buffer), 0u);
}

TEST(CircularBuffer_Size, OneItemAddedLeadsToSizeOne) {
  // Given a circular buffer is initialized
  uint16_t buffer_data[3];
  CircularBuffer_t buffer = CIRCULARBUFFER_INIT(buffer_data);

  // When one item is added
  constexpr uint16_t value_to_add = 10u;
  CircularBuffer_PutBack(&buffer, &value_to_add);

  // Then the size should be one
  EXPECT_EQ(CircularBuffer_Size(&buffer), 1u);
}

TEST(CircularBuffer_Size, AddingMoreItemsLeadsToBufferLengthSize) {
  // Given a circular buffer is initialized
  uint16_t buffer_data[3];
  CircularBuffer_t buffer = CIRCULARBUFFER_INIT(buffer_data);

  // When four items are added to queue of length three
  constexpr uint16_t value_to_add = 10u;
  CircularBuffer_PutBack(&buffer, &value_to_add);
  CircularBuffer_PutBack(&buffer, &value_to_add);
  CircularBuffer_PutBack(&buffer, &value_to_add);
  CircularBuffer_PutBack(&buffer, &value_to_add);

  // Then the size should be three
  EXPECT_EQ(CircularBuffer_Size(&buffer), 3u);
}

add_test(
  TEST_NAME
    profiler_test
  SRCS
    profiler_test.cpp
    ${FW_ROOT}/application/utils/src/profiler.c
  HDRS
    ${FW_ROOT}/application/utils/inc/
)


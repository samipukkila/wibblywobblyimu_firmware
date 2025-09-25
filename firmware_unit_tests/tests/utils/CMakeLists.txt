add_test(
  TEST_NAME
    add_tests
  SRCS
    add_tests.cpp
    ${FW_ROOT}/utils/src/add.c
  HDRS
    ${FW_ROOT}/utils/inc/
)

# Test using FFF fake for add.c - shows how to fake a module entirely
add_test(
  TEST_NAME
    add_fake_tests
  SRCS
    add_fake_tests.cpp
    # Note: No add.c here - we're using the fake instead
  HDRS
    ${FW_ROOT}/utils/inc/
    ${TESTS_ROOT}/3rdparty/fff/
)

# Test using calculator module with fake add dependency
add_test(
  TEST_NAME
    calculator_with_fake_add_tests
  SRCS
    calculator_with_fake_add_tests.cpp
    ${FW_ROOT}/utils/src/calculator.c
    # Note: No add.c here - we're using the fake instead
  HDRS
    ${FW_ROOT}/utils/inc/
    ${TESTS_ROOT}/3rdparty/fff/
)


add_test(
  TEST_NAME
    execution_analyzer_test
  SRCS
    execution_analyzer_test.cpp
    ${FW_ROOT}/application/utils/src/execution_analyzer.c
  HDRS
    ${FW_ROOT}/application/utils/inc/
)

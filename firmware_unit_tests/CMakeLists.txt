cmake_minimum_required(VERSION 3.14)
project(WibblyWobblyImuFirmwareTests)

set(TESTS_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(FW_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/../firmware)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

SET(CMAKE_C_FLAGS  "-g -O0 -Wall -Wextra -Werror -Wno-unused-parameter -Wno-missing-field-initializers")
SET(CMAKE_CXX_FLAGS  "${CMAKE_C_FLAGS}")

add_subdirectory(${TESTS_ROOT}/3rdparty/googletest googletest)

enable_testing()

include(GoogleTest)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

function(add_test)
  set(options OPTIONAL)
  set(oneValueArgs TEST_NAME)
  set(multiValueArgs SRCS HDRS)
  cmake_parse_arguments(PARSE_ARGV 0 arg
      "${options}" "${oneValueArgs}" "${multiValueArgs}"
  )

  add_executable(${arg_TEST_NAME}
    ${arg_SRCS}
  )

  target_include_directories(${arg_TEST_NAME} PUBLIC
    ${arg_HDRS}
    ${TESTS_ROOT}/3rdparty/fff/
    ${TESTS_ROOT}/fakes/
  )

  target_link_libraries(
    ${arg_TEST_NAME}
    GTest::gtest_main
  )

  gtest_discover_tests(${arg_TEST_NAME})
endfunction()

add_subdirectory(tests/utils)
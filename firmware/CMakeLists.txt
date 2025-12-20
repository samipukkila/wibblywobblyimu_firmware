cmake_minimum_required(VERSION 3.22)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

set(CMAKE_PROJECT_NAME firmware)

include("cubemx/cmake/gcc-arm-none-eabi.cmake")

set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

project(${CMAKE_PROJECT_NAME} C ASM)
message("Build type: " ${CMAKE_BUILD_TYPE})

add_executable(${CMAKE_PROJECT_NAME})

add_subdirectory(cubemx/cmake/stm32cubemx)
add_subdirectory(freertos_integration)
add_subdirectory(3rdparty)
add_subdirectory(base)
add_subdirectory(application)
add_subdirectory(hal)

target_link_libraries(wibblywobblyimu_hal
    freertos_kernel
    stm32cubemx
)

target_link_libraries(wibblywobblyimu_application
    stm32cubemx
    freertos_kernel
    lsm6dsr_driver
    wibblywobblyimu_hal
    wibblywobblyimu_cantools_generated
    wibblywobblyimu_base
)

target_link_libraries(wibblywobblyimu_base
    freertos_kernel
    wibblywobblyimu_application
)


target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    main.c
)

target_link_libraries(${CMAKE_PROJECT_NAME}
    wibblywobblyimu_base
)

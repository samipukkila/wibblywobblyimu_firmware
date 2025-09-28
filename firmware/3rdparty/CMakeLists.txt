set(FREERTOS_PORT GCC_ARM_CM3 CACHE STRING "")
set(FREERTOS_HEAP 4 CACHE STRING "")

add_subdirectory(freertos-kernel freertos-kernel)

target_sources(freertos_kernel PRIVATE
    freertos-kernel/portable/ThirdParty/GCC/RP2040/idle_task_static_memory.c
)

add_library(lsm6dsr_driver
    "lsm6dsr-driver/lsm6dsr_reg.c"
)

target_include_directories(lsm6dsr_driver
    PUBLIC
        "lsm6dsr-driver"
)

add_library(wibblywobblyimu_cantools_generated
    "cantools_generated/wibbly_wobbly_imu_can.c"
)

target_include_directories(wibblywobblyimu_cantools_generated
    PUBLIC
        "cantools_generated"
)
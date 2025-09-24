set(FREERTOS_PORT GCC_ARM_CM3 CACHE STRING "")
set(FREERTOS_HEAP 4 CACHE STRING "")

add_subdirectory(freertos-kernel freertos-kernel)

target_sources(freertos_kernel PRIVATE
    freertos-kernel/portable/ThirdParty/GCC/RP2040/idle_task_static_memory.c
)

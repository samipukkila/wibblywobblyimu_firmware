

file(GLOB PROJECT_INCLUDE_DIRECTORIES
    */inc
)

file(GLOB PROJECT_SOURCES
    */src/*.c
)

add_library(wibblywobblyimu_hal
    ${PROJECT_SOURCES}
)

target_include_directories(wibblywobblyimu_hal PUBLIC
    ${PROJECT_INCLUDE_DIRECTORIES}
)


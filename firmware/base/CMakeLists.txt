file(GLOB PROJECT_INCLUDE_DIRECTORIES
    */inc
    inc
)

file(GLOB PROJECT_SOURCES
    */src/*.c
)

add_library(wibblywobblyimu_base
    ${PROJECT_SOURCES}
)

target_include_directories(wibblywobblyimu_base PUBLIC
    ${PROJECT_INCLUDE_DIRECTORIES}
)


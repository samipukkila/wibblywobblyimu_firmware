

file(GLOB PROJECT_INCLUDE_DIRECTORIES
    */inc
)

file(GLOB PROJECT_SOURCES
    */src/*.c
)

add_library(wibblywobblyimu_application
    ${PROJECT_SOURCES}
)

target_include_directories(wibblywobblyimu_application PUBLIC
    ${PROJECT_INCLUDE_DIRECTORIES}
)


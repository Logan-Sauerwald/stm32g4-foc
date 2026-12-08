add_library(drivers STATIC
    src/clock.c
    src/systick.c
)

target_include_directories(drivers
    PUBLIC include
)

target_link_libraries(drivers
    PRIVATE cmsis foc_warnings
)

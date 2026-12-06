add_library(foc_core STATIC
    src/math_utils.c
)

target_include_directories(foc_core
    PUBLIC include
)

target_link_libraries(foc_core
    PRIVATE foc_warnings
)

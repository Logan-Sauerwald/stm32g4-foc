add_library(foc_core STATIC
    src/math_utils.c
)

target_include_directories(foc_core
    PUBLIC include
)

target_compile_options(foc_core
    PRIVATE -Wall -Wextra -Wconversion -Wshadow -Wdouble-promotion
)

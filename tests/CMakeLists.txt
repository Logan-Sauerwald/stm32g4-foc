add_executable(test_math_utils
    test_math_utils.c
)

target_link_libraries(test_math_utils
    PRIVATE foc_core unity
)

target_compile_options(test_math_utils
    PRIVATE -Wall -Wextra -Werror
)

add_test(NAME math_utils COMMAND test_math_utils)

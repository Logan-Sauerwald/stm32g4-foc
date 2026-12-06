# Shared compiler warnings for this project's own code.
# Link a target to foc_warnings (PRIVATE) to opt in.

option(FOC_WERROR "Treat compiler warnings as errors" ON)

add_library(foc_warnings INTERFACE)

target_compile_options(foc_warnings INTERFACE
    -Wall
    -Wextra
    -Wpedantic
    -Wconversion
    -Wshadow
    -Wdouble-promotion
    -Wfloat-equal
    -Wundef
    -Wcast-align
    -Wcast-qual
    -Wpointer-arith
    -Wstrict-prototypes
    -Wmissing-prototypes
    -Wredundant-decls
    -Wformat=2
)

if(FOC_WERROR)
    target_compile_options(foc_warnings INTERFACE -Werror)
endif()

add_executable(firmware
    main.c
)

target_link_libraries(firmware PRIVATE platform foc_core)

target_compile_options(firmware PRIVATE
    -Wall -Wextra -Wconversion -Wshadow -Wdouble-promotion
)

set(LINKER_SCRIPT ${PROJECT_SOURCE_DIR}/platform/stm32g431rb.ld)

target_link_options(firmware PRIVATE
    -T${LINKER_SCRIPT}
    -Wl,-Map=${CMAKE_CURRENT_BINARY_DIR}/firmware.map
    -Wl,--print-memory-usage
    # No MMU on Cortex-M: segment permissions aren't enforced, so the
    # W^X check that applies to OS programs is irrelevant here.
    -Wl,--no-warn-rwx-segments
)

set_target_properties(firmware PROPERTIES
    SUFFIX ".elf"
    LINK_DEPENDS ${LINKER_SCRIPT}
)

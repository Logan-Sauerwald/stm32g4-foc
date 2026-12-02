# CMSIS: Arm core headers + ST device headers, and the chip selection.
# INTERFACE = headers only, nothing to compile.
add_library(cmsis INTERFACE)

target_include_directories(cmsis SYSTEM INTERFACE
    ${PROJECT_SOURCE_DIR}/external/cmsis_6/CMSIS/Core/Include
    ${PROJECT_SOURCE_DIR}/external/cmsis-device-g4/Include
)

target_compile_definitions(cmsis INTERFACE STM32G431xx)

# Startup code and SystemInit. OBJECT library: linked in as plain object
# files, never as an archive (see notes).
add_library(platform OBJECT
    startup_stm32g431xx.s
    system_stm32g4xx.c
)

target_link_libraries(platform PUBLIC cmsis)

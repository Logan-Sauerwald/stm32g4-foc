cmake_minimum_required(VERSION 3.25)

project(stm32g4_foc
    VERSION 0.1.0
    DESCRIPTION "From-scratch FOC for a gimbal BLDC on STM32G4"
    LANGUAGES C
)

# C11, strictly: no GNU extensions
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Write compile_commands.json for clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(cmake/warnings.cmake)

add_subdirectory(core)

# Unit tests run on the host PC only, never on the STM32
if(CMAKE_CROSSCOMPILING)
    # Firmware build: startup code is assembly
    enable_language(ASM)
    add_subdirectory(platform)
    add_subdirectory(drivers)
    add_subdirectory(app)
else()
    # Host build: unit tests only
    enable_testing()
    add_subdirectory(external/unity)
    add_subdirectory(tests)
endif()

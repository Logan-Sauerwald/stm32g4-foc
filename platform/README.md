# platform

Chip-level support for the STM32G431:

- `startup_stm32g431xx.s` — vector table and reset handler (adapted from ST's
  cmsis-device-g4 v1.2.6 template)
- `system_stm32g4xx.c` — `SystemInit()`: FPU enable, `SystemCoreClock`
  (adapted from the same template)
- linker script — memory map and section placement

The CMSIS headers themselves stay unmodified in `external/` as submodules.
Target only.

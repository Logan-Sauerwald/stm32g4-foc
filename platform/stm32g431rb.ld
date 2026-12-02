/*
 * Linker script for the STM32G431RB (Nucleo-G431RB).
 *
 * Memory map from RM0440:
 *   Flash     0x08000000  128 KB
 *   SRAM1+2   0x20000000   22 KB  (16 KB + 6 KB, contiguous)
 *   CCM SRAM  0x10000000   10 KB  (zero-wait-state; reserved for fast code later)
 *
 * Defines the symbols platform/startup_stm32g431xx.s depends on:
 *   _estack, _sidata, _sdata, _edata, _sbss, _ebss
 */

/* First code to run. Also roots --gc-sections, so nothing reachable
   from the reset handler is discarded. */
ENTRY(Reset_Handler)

/* No heap: the firmware never calls malloc. */
_Min_Heap_Size = 0x000;

/* Minimum free RAM reserved for the stack. The link fails if variables
   leave less than this. */
_Min_Stack_Size = 0x800; /* 2 KB */

MEMORY{
    FLASH(rx) : ORIGIN = 0x08000000,
    LENGTH = 128K RAM(xrw) : ORIGIN = 0x20000000,
    LENGTH = 22K CCMRAM(xrw) : ORIGIN = 0x10000000,
    LENGTH = 10K
}

/* Stack starts at the top of RAM and grows down. */
_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    /* Vector table: must be first in flash. The core reads the initial
       stack pointer and reset handler address from here at power-on. */
    .isr_vector:
    {
        .= ALIGN(4);
        KEEP(*(.isr_vector)).= ALIGN(4);
    }
    > FLASH

            /* Code */
            .text:
    {
        .= ALIGN(4);
        *(.text) * (.text *)KEEP(*(.init)) KEEP(*(.fini)).= ALIGN(4);
        _etext =.;
    }
    > FLASH

            /* Constants and string literals */
            .rodata:
    {
        .= ALIGN(4);
        *(.rodata) * (.rodata *).= ALIGN(4);
    }
    > FLASH

            /* Stack-unwinding tables from the C library */
            .ARM.exidx
        : {*(.ARM.exidx *)} > FLASH

                                  /* Initialization function tables, walked by __libc_init_array */
                                  .preinit_array:
    {
        PROVIDE_HIDDEN(__preinit_array_start =.);
        KEEP(*(.preinit_array *))
        PROVIDE_HIDDEN(__preinit_array_end =.);
    }
    > FLASH

            .init_array:
    {
        PROVIDE_HIDDEN(__init_array_start =.);
        KEEP(*(SORT(.init_array.*)))
        KEEP(*(.init_array *))
        PROVIDE_HIDDEN(__init_array_end =.);
    }
    > FLASH

            .fini_array:
    {
        PROVIDE_HIDDEN(__fini_array_start =.);
        KEEP(*(SORT(.fini_array.*)))
        KEEP(*(.fini_array *))
        PROVIDE_HIDDEN(__fini_array_end =.);
    }
    > FLASH

            /* Flash address of .data's initial values (its LMA) */
            _sidata = LOADADDR(.data);

    /* Initialized variables: run from RAM, initial values stored in flash.
       The startup code copies _sidata -> [_sdata, _edata). */
    .data:
    {
        .= ALIGN(4);
        _sdata =.;
        *(.data) * (.data *).= ALIGN(4);
        _edata =.;
    }
    > RAM AT > FLASH

                   /* Zero-initialized variables. The startup code clears [_sbss, _ebss). */
                   .bss:
    {
        .= ALIGN(4);
        _sbss =.;
        __bss_start__ = _sbss;
        *(.bss) * (.bss *)*(COMMON).= ALIGN(4);
        _ebss =.;
        __bss_end__ = _ebss;
    }
    > RAM

            /* Space check only: reserves heap + minimum stack after .bss so the
               link fails with "region RAM overflowed" if they don't fit. The real
               stack runs downward from _estack. */
            ._user_heap_stack:
    {
        .= ALIGN(8);
        PROVIDE(end =.);
        PROVIDE(_end =.);
        .=.+ _Min_Heap_Size;
        .=.+ _Min_Stack_Size;
        .= ALIGN(8);
    }
    > RAM

            /* Keep ARM build attributes for tools like readelf (not loaded to the chip) */
            .ARM.attributes 0:
    {
        *(.ARM.attributes)
    }
}

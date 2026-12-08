#ifndef DRIVERS_CLOCK_H
#define DRIVERS_CLOCK_H

/** System clock frequency after clock_init(), in Hz. */
#define CLOCK_SYSCLK_HZ 170000000U

/**
 * @brief Switch SYSCLK from HSI16 (the reset default) to 170 MHz via the PLL.
 *
 * HSI16 / M(4) * N(85) / R(2) = 170 MHz. Enables Range 1 boost mode and
 * 4 flash wait states before raising the clock. AHB, APB1 and APB2 all
 * run at 170 MHz afterwards, and SystemCoreClock is updated.
 *
 * Call exactly once, first thing in main(), with the chip in its reset
 * clock state (PLL off, running from HSI16).
 */
void clock_init(void);

#endif /* DRIVERS_CLOCK_H */

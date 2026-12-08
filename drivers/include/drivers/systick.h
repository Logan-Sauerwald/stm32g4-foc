#ifndef DRIVERS_SYSTICK_H
#define DRIVERS_SYSTICK_H

#include <stdint.h>

/**
 * @brief Start the SysTick timer with a 1 ms interrupt.
 *
 * @param core_clock_hz Current HCLK frequency (pass SystemCoreClock after clock_init()).
 */
void systick_init(uint32_t core_clock_hz);

/**
 * @brief Milliseconds since systick_init(). Wraps after ~49.7 days.
 *
 * Compute elapsed time as (systick_millis() - start) using uint32_t;
 * the unsigned subtraction stays correct across the wrap.
 */
uint32_t systick_millis(void);

/**
 * @brief Busy-wait for at least @p ms milliseconds.
 */
void systick_delay_ms(uint32_t ms);

#endif /* DRIVERS_SYSTICK_H */

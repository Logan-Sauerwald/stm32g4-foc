#include "drivers/systick.h"

#include <stdint.h>

#include "stm32g4xx.h"

#define TICKS_PER_SECOND 1000U

/* Written by SysTick_Handler, read by everything else: must be volatile.
 * A 32-bit aligned read is a single instruction on Cortex-M, so readers
 * can never see a half-updated value. */
static volatile uint32_t s_millis = 0U;

/* Called from the vector table. Overrides the weak alias to Default_Handler in
 * the startup file. No header declares it, so declare it here to satisfy
 * -Wmissing-prototypes. The name must match the vector table exactly. */
void SysTick_Handler(void);

void SysTick_Handler(void)
{
    s_millis++;
}

void systick_init(uint32_t core_clock_hz)
{
    SysTick->CTRL = 0U;                                      /* stop while configuring */
    SysTick->LOAD = (core_clock_hz / TICKS_PER_SECOND) - 1U; /* counts LOAD..0 = LOAD+1 cycles */
    SysTick->VAL = 0U;                                       /* clear current count */

    /* Lowest priority: anything time-critical (the current loop) must be able to preempt it */
    NVIC_SetPriority(SysTick_IRQn, (1UL << __NVIC_PRIO_BITS) - 1UL);

    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | /* count the processor clock (HCLK) */
                    SysTick_CTRL_TICKINT_Msk |   /* interrupt on reaching zero */
                    SysTick_CTRL_ENABLE_Msk;     /* start */
}

uint32_t systick_millis(void)
{
    return s_millis;
}

void systick_delay_ms(uint32_t ms)
{
    const uint32_t start = systick_millis();

    /* +1: the first tick may arrive almost immediately, so wait one extra
     * tick to guarantee at least ms milliseconds have passed. */
    while ((systick_millis() - start) < (ms + 1U))
    {
    }
}

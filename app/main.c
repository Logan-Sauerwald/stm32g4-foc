#include <stdint.h>

#include "stm32g4xx.h"

#include "drivers/clock.h"

static void delay(uint32_t count)
{
    for (volatile uint32_t i = 0U; i < count; i++)
    {
    }
}

int main(void)
{
    clock_init();

    /* Enable the GPIOA peripheral clock */
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
    (void)RCC->AHB2ENR; /* read back so the clock is running before GPIOA is touched */

    /* PA5 (user LED LD2) as general-purpose output: MODE5 = 01 */
    GPIOA->MODER = (GPIOA->MODER & ~GPIO_MODER_MODE5_Msk) | GPIO_MODER_MODE5_0;

    while (1)
    {
        GPIOA->BSRR = GPIO_BSRR_BS5; /* set PA5: LED on */
        delay(400000U);
        GPIOA->BSRR = GPIO_BSRR_BR5; /* reset PA5: LED off */
        delay(400000U);
    }
}

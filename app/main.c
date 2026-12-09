#include <stdint.h>

#include "stm32g4xx.h"

#include "drivers/clock.h"
#include "drivers/systick.h"

int main(void)
{
    clock_init();
    systick_init(SystemCoreClock);

    /* Enable the GPIOA peripheral clock */
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
    (void)RCC->AHB2ENR; /* read back so the clock is running before GPIOA is touched */

    /* PA5 (user LED LD2) as general-purpose output: MODE5 = 01 */
    GPIOA->MODER = (GPIOA->MODER & ~GPIO_MODER_MODE5_Msk) | GPIO_MODER_MODE5_0;

    while (1)
    {
        GPIOA->BSRR = GPIO_BSRR_BS5; /* LED on */
        systick_delay_ms(500U);
        GPIOA->BSRR = GPIO_BSRR_BR5; /* LED off */
        systick_delay_ms(500U);
    }
}

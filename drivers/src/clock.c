#include "drivers/clock.h"

#include <stdint.h>

#include "stm32g4xx.h"

/* PLL: HSI16 / M * N / R = 16 MHz / 4 * 85 / 2 = 170 MHz
 * PLL input 4 MHz, VCO 340 MHz: both within RM0440 limits. */
#define PLL_M 4U
#define PLL_N 85U
#define PLL_R 2U

/* Register field encodings (RM0440, RCC chapter) */
#define PLLCFGR_PLLSRC_HSI16 2U
#define CFGR_SW_PLL          3U
#define CFGR_HPRE_DIV1       0U
#define CFGR_HPRE_DIV2       8U

/* RM0440: 4 wait states for 136-170 MHz in Range 1 boost mode */
#define FLASH_WAIT_STATES 4U

/* Busy-wait of at least 1 us. At 85 MHz (HCLK during the AHB /2 step),
 * each iteration takes several cycles, so 100 iterations is well over 1 us. */
static void wait_at_least_1us(void)
{
    for (volatile uint32_t i = 0U; i < 100U; i++)
    {
    }
}

void clock_init(void)
{
    /* 1. Clock the PWR peripheral so its registers can be written */
    RCC->APB1ENR1 |= RCC_APB1ENR1_PWREN;
    (void)RCC->APB1ENR1;

    /* 2. Voltage regulator: Range 1 boost mode (R1MODE = 0), needed above 150 MHz */
    PWR->CR5 &= ~PWR_CR5_R1MODE;

    /* 3. Flash wait states and prefetch BEFORE raising the clock.
     *    Read back until the new latency is in effect. */
    FLASH->ACR = (FLASH->ACR & ~FLASH_ACR_LATENCY_Msk) |
                 (FLASH_WAIT_STATES << FLASH_ACR_LATENCY_Pos) | FLASH_ACR_PRFTEN;
    while ((FLASH->ACR & FLASH_ACR_LATENCY_Msk) != (FLASH_WAIT_STATES << FLASH_ACR_LATENCY_Pos))
    {
    }

    /* 4. Configure the PLL (it is off after reset). Only the R output is enabled. */
    RCC->PLLCFGR = (PLLCFGR_PLLSRC_HSI16 << RCC_PLLCFGR_PLLSRC_Pos) |
                   ((PLL_M - 1U) << RCC_PLLCFGR_PLLM_Pos) | (PLL_N << RCC_PLLCFGR_PLLN_Pos) |
                   (((PLL_R / 2U) - 1U) << RCC_PLLCFGR_PLLR_Pos) | RCC_PLLCFGR_PLLREN;

    /* 5. Start the PLL and wait for it to lock */
    RCC->CR |= RCC_CR_PLLON;
    while ((RCC->CR & RCC_CR_PLLRDY) == 0U)
    {
    }

    /* 6. AHB prescaler /2 for the boost-mode transition */
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_HPRE_Msk) | (CFGR_HPRE_DIV2 << RCC_CFGR_HPRE_Pos);

    /* 7. Switch SYSCLK to the PLL and wait until the hardware confirms it */
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW_Msk) | (CFGR_SW_PLL << RCC_CFGR_SW_Pos);
    while ((RCC->CFGR & RCC_CFGR_SWS_Msk) != (CFGR_SW_PLL << RCC_CFGR_SWS_Pos))
    {
    }

    /* 8. Let the regulator settle at 85 MHz */
    wait_at_least_1us();

    /* 9. AHB prescaler back to /1: full 170 MHz */
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_HPRE_Msk) | (CFGR_HPRE_DIV1 << RCC_CFGR_HPRE_Pos);

    /* 10. Tell the rest of the firmware the new clock speed */
    SystemCoreClock = CLOCK_SYSCLK_HZ;
}

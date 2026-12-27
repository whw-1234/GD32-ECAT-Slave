/**
 * ============================================================================
 *  bsp_clock.c — GD32 系统时钟：HXTAL 25MHz -> PLL -> SYSCLK 168MHz
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 分频链: 25M /PSC(25)=1M, xN(336)=336M, /P(2)=168M(SYSCLK), /Q(7)=48M。
 *      APB1=/4=42M(定时器x2=84M), APB2=/2=84M(x2=168M)。
 *   2. **GD32 与 STM32 的关键差异**: GD32F407 Flash 带加速缓存，
 *      高频下无需像 STM32 那样配置 Flash 等待周期——没有对应代码是正常的。
 *   3. GD32 无 ST 式 CSS->NMI 机制，改用 HXTAL 稳定标志轮询（自检里查）。
 * ============================================================================
 */
#include "bsp_clock.h"
#include "board.h"

void bsp_clock_init(void)
{
    /* 外部高速晶振 */
    rcu_osci_on(RCU_HXTAL);
    if (rcu_osci_stab_wait(RCU_HXTAL) != SUCCESS) {
        Error_Handler();
    }

    /* PLL: 25M /25 = 1M, x336 = 336M, /2 = 168M, /7 = 48M(USB 备用) */
    if (rcu_pll_config(RCU_PLLSRC_HXTAL, 25u, 336u, 2u, 7u) != SUCCESS) {
        Error_Handler();
    }
    rcu_osci_on(RCU_PLL_CK);
    if (rcu_osci_stab_wait(RCU_PLL_CK) != SUCCESS) {
        Error_Handler();
    }

    /* 总线分频 */
    rcu_ahb_clock_config(RCU_AHB_CKSYS_DIV1);
    rcu_apb1_clock_config(RCU_APB1_CKAHB_DIV4);
    rcu_apb2_clock_config(RCU_APB2_CKAHB_DIV2);

    /* 切系统时钟到 PLLP */
    rcu_system_clock_source_config(RCU_CKSYSSRC_PLLP);
    if (rcu_system_clock_source_get() != RCU_SCSS_PLLP) {
        Error_Handler();
    }

    /* GD32 差异: 无 Flash 等待周期配置（硬件加速缓存自动处理） */
}

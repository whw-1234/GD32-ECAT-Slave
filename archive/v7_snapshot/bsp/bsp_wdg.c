/**
 * ============================================================================
 *  bsp_wdg.c — 独立看门狗实现（IWDG，LSI≈32kHz）
 * ----------------------------------------------------------------------------
 *  要点: 超时 = 3s（prescaler 64 -> 500Hz，reload 1500）。
 *        喂狗不在中断里做、不在定时器里无脑做——策略见头文件与各架构主循环。
 * ============================================================================
 */
#include "bsp_wdg.h"
#include "bsp_sys.h"
#include "stm32f4xx_hal.h"

void bsp_wdg_init(void)
{
    /* 目标 3s: LSI≈32k / 64 分频 = 500Hz -> reload = 1500 */
    IWDG->KR  = 0xCCCCu;            /* 启动(硬件自动启用 LSI) */
    IWDG->KR  = 0x5555u;            /* 解锁寄存器 */
    IWDG->PR  = IWDG_PRESCALER_64;
    while (IWDG->SR != 0u)
    {
        /* 等 PVU/RVU 更新完成 */
    }
    IWDG->KR  = 0x5555u;
    IWDG->RLR = (WDG_TIMEOUT_MS * 500u) / 1000u;
    while (IWDG->SR != 0u)
    {
    }
    IWDG->KR  = 0xAAAAu;            /* 刷新一次生效 */
}

void bsp_wdg_feed(void)
{
    IWDG->KR = 0xAAAAu;
}

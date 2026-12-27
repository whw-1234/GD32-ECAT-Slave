/**
 * ============================================================================
 *  bsp_wdg.c — FWDGT 实现（GD32 SPL: fwdgt_config(reload, prescaler) 单函数）
 * ============================================================================
 */
#include "bsp_wdg.h"
#include "bsp_sys.h"
#include "gd32f4xx_fwdgt.h"

void bsp_wdg_init(void)
{
    fwdgt_write_enable();
    (void)fwdgt_config(1500u, FWDGT_PSC_DIV64);     /* 40k/64 = 625Hz -> 2.4s */
    fwdgt_enable();
}

void bsp_wdg_feed(void)
{
    fwdgt_counter_reload();
}

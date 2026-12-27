/**
 * ============================================================================
 *  bsp_sys.h — 驱动层内部的跨架构约定（GD32 版）
 * ----------------------------------------------------------------------------
 *  差异: GD32 LSI ≈ 40kHz（STM32 32kHz），看门狗同参数下超时更短=更安全。
 * ============================================================================
 */
#ifndef BSP_SYS_H
#define BSP_SYS_H

#include <stdbool.h>
#include <stdint.h>

uint32_t sys_time_ms(void);             /* 每架构 sys_glue.c 实现 */
void sys_tick_inc(void);                /* SysTick 中断里调用(裸机) */

#define WDG_TIMEOUT_MS   2400u          /* FWDGT: 40kHz/64=625Hz, reload 1500 -> 2.4s */

#endif /* BSP_SYS_H */

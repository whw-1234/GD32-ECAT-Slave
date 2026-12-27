/**
 * ============================================================================
 *  bsp_clock.h — GD32 系统时钟初始化接口
 * ============================================================================
 */
#ifndef BSP_CLOCK_H
#define BSP_CLOCK_H

void bsp_clock_init(void);            /* HXTAL 25M -> PLL -> SYSCLK 168MHz */

#endif /* BSP_CLOCK_H */

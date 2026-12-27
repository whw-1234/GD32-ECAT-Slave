/**
 * ============================================================================
 *  bsp_clock.h — 系统时钟初始化接口
 * ============================================================================
 */
#ifndef BSP_CLOCK_H
#define BSP_CLOCK_H

#include <stdbool.h>
#include "stm32f4xx_hal.h"

void bsp_clock_init(void);            /* HSE 25M -> PLL -> SYSCLK 168MHz */
bool bsp_clock_css_failed(void);      /* 晶振失效(CSS 触发)标志 */

/* 晶振频率 25MHz 定义在 stm32f4xx_hal_conf.h 的 HSE_VALUE（CubeMX 约定位置） */

#endif /* BSP_CLOCK_H */

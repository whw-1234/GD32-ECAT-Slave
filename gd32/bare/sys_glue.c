/**
 * ============================================================================
 *  sys_glue.c — 裸机架构的 port 补全（GD32 版）
 * ----------------------------------------------------------------------------
 *  时间源: SysTick 1ms 中断递增计数（it.c 的 SysTick_Handler 调 sys_tick_inc）。
 *  临界区: PRIMASK 保存/关中断/恢复（单层使用，不嵌套）。
 * ============================================================================
 */
#include "app_port.h"
#include "bsp_sys.h"
#include "bsp_uart.h"
#include "gd32f4xx.h"

static volatile uint32_t s_ms;

uint32_t sys_time_ms(void)
{
    return s_ms;
}

void sys_tick_inc(void)
{
    s_ms++;
}

uint32_t port_time_ms(void)
{
    return sys_time_ms();
}

void port_log_out(const char *data, uint16_t len)
{
    bsp_uart_write((const uint8_t *)data, len);
}

void port_crit_enter(void)
{
    __disable_irq();
}

void port_crit_exit(void)
{
    __enable_irq();
}

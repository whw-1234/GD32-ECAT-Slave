/**
 * ============================================================================
 *  sys_glue.c — 裸机架构的 port 补全（时间源/日志口/临界区）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 单上下文：日志直发天然原子（无并发者）；临界区 = PRIMASK 保存/恢复，
 *      单层使用不嵌套（pimg 快照是唯一使用者）。
 *   2. 时间源 = HAL_GetTick（SysTick 1ms）。
 * ============================================================================
 */
#include "app_port.h"
#include "bsp_sys.h"
#include "bsp_uart.h"
#include "stm32f4xx_hal.h"

uint32_t sys_time_ms(void)
{
    return HAL_GetTick();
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

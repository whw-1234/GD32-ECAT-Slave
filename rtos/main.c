/**
 * ============================================================================
 *  main.c — RTOS 入口：驱动初始化 + 内核对象 + 启动调度器
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 顺序铁律同裸机：时钟 -> 日志 -> GPIO -> 看门狗 -> RTOS 对象/任务。
 *   2. SysTick 已归 FreeRTOS，HAL 时间基迁 TIM7（hal_timebase.c）——
 *      不迁的后果：HAL 所有超时函数失效。
 * ============================================================================
 */
#include "bsp_clock.h"
#include "bsp_uart.h"
#include "bsp_gpio.h"
#include "bsp_wdg.h"
#include "esc_if.h"
#include "bsp_blackbox.h"
#include "ecat_slv.h"
#include "app_rtos_main.h"
#include "app_error.h"

int main(void)
{
    HAL_Init();
    bsp_clock_init();
    bsp_uart_init();
    bsp_gpio_init();
    bsp_wdg_init();
    bsp_blackbox_init();
    error_set_blackbox_hook(bsp_blackbox_write);
    (void)esc_hw_init();
    ecat_slv_init();
    ecat_slv_dc_init(1000000u);             /* SYNC0 1ms [B] 单位 ns */
    esc_hw_irq_init();

    app_rtos_modules_init();
    app_rtos_start();               /* 建任务 + 启动调度器（不返回） */

    while (1)
    {
        /* 调度器启动失败才会到这里 */
    }
}

void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}

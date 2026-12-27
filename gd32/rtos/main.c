/**
 * ============================================================================
 *  main.c — GD32 RTOS 入口：驱动初始化 + 内核对象 + 启动调度器
 * ----------------------------------------------------------------------------
 *  差异说明: GD32 版无 HAL，因此不需要"HAL 时基迁 TIM7"——
 *  FreeRTOS 占用 SysTick，sys_time_ms 直接取任务 tick。
 * ============================================================================
 */
#include "bsp_clock.h"
#include "bsp_uart.h"
#include "bsp_gpio.h"
#include "bsp_wdg.h"
#include "bsp_blackbox.h"
#include "bsp_sys.h"
#include "esc_if.h"
#include "ecat_slv.h"
#include "app_error.h"
#include "app_rtos_main.h"
#include "gd32f4xx.h"

int main(void)
{
    bsp_clock_init();
    bsp_uart_init();
    bsp_gpio_init();
    bsp_wdg_init();
    bsp_blackbox_init();
    error_set_blackbox_hook(bsp_blackbox_write);
    (void)esc_hw_init();
    ecat_slv_init();
    esc_hw_irq_init();

    app_rtos_modules_init();
    app_rtos_start();               /* 建任务 + 启动调度器（不返回） */

    while (1) {
        /* 调度器启动失败才会到这里 */
    }
}

void Error_Handler(void)
{
    __disable_irq();
    while (1) {
    }
}

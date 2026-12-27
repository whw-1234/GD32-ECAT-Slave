/**
 * ============================================================================
 *  main.c — GD32 裸机入口：驱动初始化编排 + 主循环
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 时钟先于一切 -> 日志尽早 -> GPIO -> 看门狗 -> ESC -> APP 层。
 *   2. SysTick 在时钟初始化之后配置（SystemCoreClock 已是 168MHz）。
 *   3. 喂狗策略(裸机版)：主循环每轮喂。
 * ============================================================================
 */
#include "bsp_clock.h"
#include "bsp_uart.h"
#include "bsp_gpio.h"
#include "bsp_wdg.h"
#include "bsp_blackbox.h"
#include "bsp_sys.h"
#include "board.h"
#include "esc_if.h"
#include "ecat_slv.h"
#include "app_main.h"
#include "app_error.h"
#include "app_sched.h"
#include "app_state.h"
#include "app_port.h"
#include "bsp_oled.h"
#include "gd32f4xx.h"

/* OLED 状态页后台任务（架构编排层职责：胶水豁免 bsp 依赖） */
static void oled_task(void)
{
    oled_info_t info;
    info.al_state  = (uint8_t)port_ecat_al_state();
    info.app_state = (uint8_t)app_state_get();
    info.err_mask  = error_active_mask();
    info.heartbeat = 0u;
    info.wd_ok_ms  = (uint8_t)(info.al_state == 0x08u);
    bsp_oled_show(&info);
}

int main(void)
{
    bsp_clock_init();
    SystemCoreClockUpdate();
    if (SysTick_Config(SystemCoreClock / 1000u) != 0u) {
        Error_Handler();
    }
    bsp_uart_init();
    bsp_gpio_init();
    bsp_wdg_init();
    bsp_blackbox_init();
    error_set_blackbox_hook(bsp_blackbox_write);
    (void)esc_hw_init();
    ecat_slv_init();
    esc_hw_irq_init();

    app_main_init();                /* APP 层编排（含自检/状态机首事件） */

    {
        static const app_task_t oled = { "oled", 200u, oled_task };
        app_sched_reg(&oled);
    }

    while (1) {
        app_main_poll();
        bsp_wdg_feed();
    }
}

void Error_Handler(void)
{
    __disable_irq();
    while (1) {
        /* init 期致命错误：停机便于调试器接管 */
    }
}

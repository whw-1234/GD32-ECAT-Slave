/**
 * ============================================================================
 *  main.c — 裸机入口：驱动初始化编排 + 主循环
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 顺序铁律：时钟先于一切 -> 日志尽早 -> GPIO -> 看门狗 -> APP 层。
 *   2. 喂狗策略(裸机版)：主循环每轮喂——调度器停转即复位；更严格的
 *      "关键任务活性检查"喂狗策略见 rtos 版 app_wdg。
 *   3. 初始化期任何一步失败走 Error_Handler（停机给调试器接管）。
 * ============================================================================
 */
#include "bsp_clock.h"
#include "bsp_uart.h"
#include "bsp_gpio.h"
#include "bsp_wdg.h"
#include "esc_if.h"
#include "ecat_slv.h"
#include "app_main.h"

int main(void)
{
    HAL_Init();
    bsp_clock_init();
    bsp_uart_init();
    bsp_gpio_init();
    bsp_wdg_init();
    (void)esc_hw_init();
    ecat_slv_init();
    ecat_slv_dc_init(1000000u);             /* SYNC0 1ms [B] 单位 ns */
    esc_hw_irq_init();

    app_main_init();                /* APP 层编排（含自检/状态机首事件） */

    while (1) {
        app_main_poll();
        bsp_wdg_feed();
    }
}

void Error_Handler(void)
{
    __disable_irq();
    while (1) {
        /* init 期致命错误：停机便于调试器接管（V7 接错误管理器后改进） */
    }
}

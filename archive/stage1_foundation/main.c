/**
 * ============================================================================
 *  main.c — 初始化编排 + 主循环 + 应用状态机骨架
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 初始化顺序有讲究: 时钟先于一切 -> 日志尽早(失败可见) -> 业务模块最后，
 *      且每个模块 init 内部自己完成"外设配置 + 任务登记"，main 只管编排。
 *   2. 应用状态机(S1 只搭骨架): INIT/SELFTEST/RUN/FAULT 四态，各阶段的
 *      业务都挂在 RUN 态上；FAULT 态的进入/恢复由 S2 错误码管理器驱动。
 *   3. 主循环 = sched_poll() 一句话。EtherCAT 周期任务(S4)由中断触发，
 *      不在主循环时间片里。
 * ============================================================================
 */
#include "board.h"
#include "bsp_clock.h"
#include "bsp_uart.h"
#include "log.h"
#include "sched.h"
#include "app_key.h"
#include "app_buzzer.h"

#define FW_NAME     "gd32-ecat-slave"
#define FW_VERSION  "0.1.0-S1"

typedef enum {
    APP_ST_INIT = 0,        /* 初始化中 */
    APP_ST_SELFTEST,        /* 自检 */
    APP_ST_RUN,             /* 正常运行 */
    APP_ST_FAULT,           /* 故障(S2 实现) */
} app_state_t;

static app_state_t s_app_state = APP_ST_INIT;

/* 按键事件 -> 蜂鸣器动作（应用层的"缝合"示范） */
static void on_key_event(key_id_t id, key_evt_t evt)
{
    if (evt == KEY_EVT_PRESS) {
        app_buzzer_play(id == KEY_ID_1 ? BUZZ_ONCE : BUZZ_DOUBLE);
        LOG_I("key", "KEY%d press", (int)id + 1);
    } else if (evt == KEY_EVT_LONG_PRESS) {
        app_buzzer_play(BUZZ_LONG);
        LOG_I("key", "KEY%d long press", (int)id + 1);
    }
}

static void selftest_report(void)
{
    LOG_I("fw", "%s v%s", FW_NAME, FW_VERSION);
    LOG_I("clk", "SYSCLK=%luMHz", HAL_RCC_GetSysClockFreq() / 1000000u);
    LOG_I("clk", "APB1=%luMHz APB2=%luMHz",
          HAL_RCC_GetPCLK1Freq() / 1000000u, HAL_RCC_GetPCLK2Freq() / 1000000u);
    if (bsp_clock_css_failed()) {
        LOG_E("clk", "HSE lost, running on HSI!");
        s_app_state = APP_ST_FAULT;
        return;
    }
    s_app_state = APP_ST_RUN;
    LOG_I("fw", "selftest pass -> RUN");
}

int main(void)
{
    HAL_Init();
    bsp_clock_init();
    bsp_uart_init();
    log_init();

    s_app_state = APP_ST_SELFTEST;
    selftest_report();

    app_key_init(on_key_event);
    app_buzzer_init();
    app_buzzer_play(BUZZ_ONCE);         /* 开机自检提示音 */

    while (1) {
        sched_poll();
    }
}

void Error_Handler(void)
{
    __disable_irq();
    while (1) {
        /* 初始化期致命错误：停机便于调试器接管 */
    }
}

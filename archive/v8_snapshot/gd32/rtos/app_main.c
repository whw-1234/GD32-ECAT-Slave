/**
 * ============================================================================
 *  app_main.c — TaskApp：业务决策任务（RTOS 版）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. **所有权原则**：应用状态机/错误管理/参数只有 TaskApp 一个写者，
 *      其他任务只能通过队列发事件——因此这些模块不需要任何锁。
 *   2. init 顺序仍按依赖：参数最先，日志生效级别，错误管理就位，
 *      自检发状态机第一个事件——与裸机版完全一致，仅执行上下文变成任务。
 *   3. 主循环 = 阻塞等按键事件队列。TaskApp 无周期任务——周期活
 *      全在 TaskKey/TaskECat/TaskBuzz 里，决策任务只在有事时醒。
 * ============================================================================
 */
#include "app_main.h"
#include "app_rtos.h"
#include "app_log.h"
#include "app_param.h"
#include "app_error.h"
#include "app_key.h"
#include "app_buzzer.h"
#include "app_state.h"
#include "app_wdg.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#define FW_NAME     "gd32-ecat-slave"
#define FW_VERSION  "0.3.0-rtos-v3"

static bool app_selftest(void)
{
    if (param_corrupt_on_boot())
    {
        error_raise(ERR_PARAM_CORRUPT);
    }
    return true;
}

static void handle_key_evt(uint8_t key_id, uint8_t evt)
{
    switch (evt)
    {
    case KEY_EVT_PRESS:
        app_buzzer_play(key_id == (uint8_t)KEY_ID_1 ? BUZZ_ONCE : BUZZ_DOUBLE);
        LOG_I("key", "KEY%u press", key_id + 1u);
        break;
    case KEY_EVT_LONG_PRESS:
        if (key_id == (uint8_t)KEY_ID_1)
        {
            error_raise(ERR_DEMO_FAULT);
        }
        else
        {
            error_clear_all();
        }
        break;
    default:    /* RELEASE 无业务动作 */
        break;
    }
}

void app_main_task(void *pv)
{
    (void)pv;
    rtos_key_evt_t e;

    /* ---- 初始化序列（调度器已运行；队列/互斥量已就绪） ---- */
    param_init();
    app_log_set_level((log_level_t)param_get(PID_LOG_LEVEL));
    LOG_I("fw", "%s v%s", FW_NAME, FW_VERSION);
    error_init();
    app_state_dispatch(app_selftest() ? APP_EV_SELFTEST_PASS : APP_EV_SELFTEST_FAIL);

    /* ---- 决策主循环：只在有事时醒 ---- */
    for (;;)
    {
        if (xQueueReceive(app_rtos_q_key(), &e, pdMS_TO_TICKS(1000u)) == pdTRUE)
        {
            handle_key_evt(e.key_id, e.evt);
        }
        app_wdg_notify(WDG_WHO_APP);        /* 1s 至少报一次平安(队列空也报) */
    }
}

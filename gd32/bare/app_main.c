/**
 * ============================================================================
 *  app_main.c — APP 层编排实现
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 初始化顺序 = 依赖顺序：参数最先(业务模块 init 时要读参数)，
 *      日志次之(日志级别也是参数——先按默认级别打，参数加载后生效)，
 *      错误管理在自检之前就位(自检失败要上报)。
 *   2. 自检 = 参数完整性(V2)。FAULT 级自检失败直接进 FAULT 态；
 *      参数损坏是 WARN 级(默认值兜底继续跑)，只记错误不停车。
 *   3. EtherCAT 周期任务在桩期用 5ms 轮询；S4 接 ESC 后一行切换为中断驱动。
 *   4. 按键语义: KEY1长按=raise ERR_DEMO_FAULT，KEY2长按=error_clear_all。
 * ============================================================================
 */
#include "app_main.h"
#include "app_sched.h"
#include "app_log.h"
#include "app_param.h"
#include "app_error.h"
#include "app_key.h"
#include "app_buzzer.h"
#include "app_state.h"
#include "app_ecat.h"

#define FW_NAME     "gd32-ecat-slave"
#define FW_VERSION  "0.3.0-app-v3"

static bool app_selftest(void)
{
    /* V2 自检: 参数区完整性。损坏已在 param_init 里兜底为默认值，
     * 这里只上报事实，不扩大事态。 */
    if (param_corrupt_on_boot())
    {
        error_raise(ERR_PARAM_CORRUPT);
    }
    return true;
}

static void on_key_event(key_id_t id, key_evt_t evt)
{
    if (evt == KEY_EVT_PRESS)
    {
        app_buzzer_play(id == KEY_ID_1 ? BUZZ_ONCE : BUZZ_DOUBLE);
    }
    else if (evt == KEY_EVT_LONG_PRESS)
    {
        if (id == KEY_ID_1)
        {
            error_raise(ERR_DEMO_FAULT);
        }
        else
        {
            error_clear_all();
        }
    }
}

void app_main_init(void)
{
    app_sched_init();
    param_init();
    app_log_init();
    app_log_set_level((log_level_t)param_get(PID_LOG_LEVEL));
    LOG_I("fw", "%s v%s", FW_NAME, FW_VERSION);

    error_init();

    /* 业务模块先就位，再发状态机第一个事件——事件动作可能用到它们 */
    app_key_init(on_key_event);
    app_buzzer_init();
    app_ecat_init();          /* EtherCAT 周期任务(桩期轮询，S4 改中断驱动) */

    app_state_dispatch(app_selftest() ? APP_EV_SELFTEST_PASS : APP_EV_SELFTEST_FAIL);
}

void app_main_poll(void)
{
    app_sched_poll();
}

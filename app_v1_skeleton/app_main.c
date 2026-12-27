/**
 * ============================================================================
 *  app_main.c — APP 层编排实现
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 初始化顺序 = 依赖顺序：调度器最先(其他模块要登记任务)，
 *      日志次之(后面模块的失败要可见)，业务模块最后。
 *   2. 自检是状态机的第一个事件源：V1 恒 PASS，V2 起接入真实检查。
 *   3. 按键语义(V1): KEY1长按=模拟故障，KEY2长按=清故障——只为走通状态机，
 *      V2 换成错误码管理器后此语义保留。
 * ============================================================================
 */
#include "app_main.h"
#include "app_sched.h"
#include "app_log.h"
#include "app_key.h"
#include "app_buzzer.h"
#include "app_state.h"

#define FW_NAME     "gd32-ecat-slave"
#define FW_VERSION  "0.1.0-app-v1"

static bool app_selftest(void)
{
    /* V1: 桩环境下恒过。真实自检(参数CRC/ESC存在性)在 V2/S3 加入。 */
    return true;
}

static void on_key_event(key_id_t id, key_evt_t evt)
{
    if (evt == KEY_EVT_PRESS) {
        app_buzzer_play(id == KEY_ID_1 ? BUZZ_ONCE : BUZZ_DOUBLE);
    } else if (evt == KEY_EVT_LONG_PRESS) {
        if (id == KEY_ID_1) {
            app_state_dispatch(APP_EV_FAULT_SET);       /* V1: 模拟故障 */
        } else {
            app_state_dispatch(APP_EV_FAULT_CLEAR);
        }
    }
}

void app_main_init(void)
{
    app_sched_init();
    app_log_init();
    LOG_I("fw", "%s v%s", FW_NAME, FW_VERSION);

    /* 业务模块先就位，再发状态机第一个事件——事件动作可能用到它们 */
    app_key_init(on_key_event);
    app_buzzer_init();

    app_state_dispatch(app_selftest() ? APP_EV_SELFTEST_PASS : APP_EV_SELFTEST_FAIL);
}

void app_main_poll(void)
{
    app_sched_poll();
}

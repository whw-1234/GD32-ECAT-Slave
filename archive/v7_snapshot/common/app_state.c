/**
 * ============================================================================
 *  app_state.c — 应用状态机实现（迁移表 = 结构体数组 + 函数指针）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 一切迁移写在 s_trans[] 表里，dispatch() 只做"查表执行"——
 *      新增状态/事件 = 加表行，不改控制流。
 *   2. 动作函数（act_*）只做"进入新状态该做的事"，不判断旧状态。
 *   3. 非法迁移：工业固件的habit——不静默吞掉，打警告日志留痕。
 * ============================================================================
 */
#include <stddef.h>
#include "app_state.h"
#include "app_log.h"
#include "app_buzzer.h"

static app_state_t s_state = APP_ST_INIT;

typedef void (*app_action_fn)(app_state_t from, app_state_t to);

typedef struct
{
    app_state_t   state;        /* 当前状态 */
    app_event_t   event;        /* 触发事件 */
    app_state_t   next;         /* 下一状态 */
    app_action_fn action;       /* 迁移动作（可为 NULL） */
} app_trans_t;

static void act_to_run(app_state_t from, app_state_t to)
{
    (void)from; (void)to;
    app_buzzer_play(BUZZ_ONCE);
    LOG_I("app", "enter RUN");
}

static void act_to_fault(app_state_t from, app_state_t to)
{
    (void)from; (void)to;
    app_buzzer_play(BUZZ_LONG);
    LOG_E("app", "enter FAULT");
}

static const app_trans_t s_trans[] = {
    { APP_ST_INIT,  APP_EV_SELFTEST_PASS, APP_ST_RUN,   act_to_run   },
    { APP_ST_INIT,  APP_EV_SELFTEST_FAIL, APP_ST_FAULT, act_to_fault },
    { APP_ST_RUN,   APP_EV_FAULT_SET,     APP_ST_FAULT, act_to_fault },
    { APP_ST_FAULT, APP_EV_FAULT_CLEAR,   APP_ST_RUN,   act_to_run   },
};

app_state_t app_state_get(void)
{
    return s_state;
}

const char *app_state_name(app_state_t st)
{
    static const char *names[] = { "INIT", "RUN", "FAULT" };
    return (st > APP_ST_FAULT) ? "?" : names[st];
}

const char *app_event_name(app_event_t ev)
{
    static const char *names[] = {
        "SELFTEST_PASS", "SELFTEST_FAIL", "FAULT_SET", "FAULT_CLEAR",
    };
    return (ev > APP_EV_FAULT_CLEAR) ? "?" : names[ev];
}

void app_state_dispatch(app_event_t ev)
{
    for (unsigned i = 0; i < sizeof(s_trans) / sizeof(s_trans[0]); i++)
    {
        const app_trans_t *t = &s_trans[i];
        if (t->state == s_state && t->event == ev)
        {
            LOG_I("app", "%s --%s--> %s",
                  app_state_name(s_state), app_event_name(ev), app_state_name(t->next));
            s_state = t->next;
            if (t->action != NULL)
            {
                t->action(s_state, t->next);
            }
            return;
        }
    }
    LOG_W("app", "illegal trans: %s --%s--", app_state_name(s_state), app_event_name(ev));
}

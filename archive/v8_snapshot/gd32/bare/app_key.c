/**
 * ============================================================================
 *  app_key.c — 按键状态机实现
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 消抖 = 连续 KEY_DEBOUNCE_MS 采样一致才确认，放进状态机而不是
 *      "按下后延时"——后者对长抖动碰运气。
 *   2. 长按用 held == KEY_LONG_MS 精确单次触发（10ms 采样 x 1000ms 恰好命中，
 *      若改采样周期需保证 KEY_LONG_MS 是采样周期的整数倍）。
 * ============================================================================
 */
#include "app_key.h"
#include "app_port.h"
#include "app_sched.h"
#include "app_param.h"

/* 消抖/长按阈值来自参数表(param_init 先于 app_key_init)。
 * 长按用 >= + 单次标志：调度抖动导致 held 跳过阈值也不会丢事件
 * （V1 的 == 写法有此缺陷，V2 已修正）。 */

typedef enum
{
    KEY_ST_IDLE = 0,
    KEY_ST_DEBOUNCE,
    KEY_ST_PRESSED,
} key_state_t;

typedef struct
{
    key_state_t state;
    uint32_t    t_enter;        /* 进入当前状态的时刻 */
    bool        long_fired;     /* 本次按下长按事件是否已发（>= 语义防重发） */
} key_ctx_t;

static key_ctx_t s_key[APP_KEY_NUM];
static key_cb_t  s_cb;

static void key_task(void)
{
    uint32_t now = port_time_ms();

    for (uint32_t i = 0; i < APP_KEY_NUM; i++)
    {
        key_ctx_t *k = &s_key[i];
        bool down = port_key_pressed((uint8_t)i);
        uint32_t held = now - k->t_enter;

        switch (k->state)
        {
        case KEY_ST_IDLE:
            if (down)
            {
                k->state  = KEY_ST_DEBOUNCE;
                k->t_enter = now;
            }
            break;

        case KEY_ST_DEBOUNCE:
            if (down)
            {
                if (held >= param_get(PID_KEY_DEBOUNCE_MS))
                {
                    k->state  = KEY_ST_PRESSED;
                    k->t_enter = now;
                    k->long_fired = false;
                    if (s_cb != NULL)
                    {
                        s_cb((key_id_t)i, KEY_EVT_PRESS);
                    }
                }
            }
            else
            {
                k->state = KEY_ST_IDLE;         /* 抖动，忽略 */
            }
            break;

        case KEY_ST_PRESSED:
            if (down)
            {
                if (!k->long_fired &&
                    held >= param_get(PID_KEY_LONG_MS)) {
                    k->long_fired = true;
                    if (s_cb != NULL)
                    {
                        s_cb((key_id_t)i, KEY_EVT_LONG_PRESS);
                    }
                }
            }
            else if (held >= param_get(PID_KEY_DEBOUNCE_MS))
            {
                k->state  = KEY_ST_IDLE;
                k->t_enter = now;
                if (s_cb != NULL)
                {
                    s_cb((key_id_t)i, KEY_EVT_RELEASE);
                }
            }
            break;                              /* 释放初期抖动: 保持 PRESSED */

        default:
            k->state = KEY_ST_IDLE;
            break;
        }
    }
}

bool app_key_pressed_raw(key_id_t id)
{
    return (id < APP_KEY_NUM) ? (s_key[id].state == KEY_ST_PRESSED) : false;
}

void app_key_init(key_cb_t cb)
{
    static const app_task_t task = { "key", 10u, key_task };

    for (uint32_t i = 0; i < APP_KEY_NUM; i++)
    {
        s_key[i].state      = KEY_ST_IDLE;
        s_key[i].t_enter    = 0u;
        s_key[i].long_fired = false;
    }
    s_cb = cb;
    app_sched_reg(&task);
}

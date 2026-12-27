/**
 * ============================================================================
 *  app_key.c — 按键任务化：10ms 采样状态机 + 事件入队 + 电平快照
 * ----------------------------------------------------------------------------
 *  相对裸机版的变化:
 *   1. 不再向调度器注册任务 —— 模块导出 app_key_task()，任务创建集中在
 *      app_rtos_main（谁建任务一张表看全）。
 *   2. 事件不再走回调 —— 入队列发给 TaskApp（跨任务通信走队列，不走函数
 *      指针，天然线程安全）。
 *   3. 新增电平快照 s_level_bits（pimg 要的是"稳定电平"不是"事件"）——
 *      单字节读写在 Cortex-M 上天然原子，读者无需加锁（写者唯一）。
 * ============================================================================
 */
#include "app_key.h"
#include "app_port.h"
#include "app_rtos.h"
#include "app_param.h"
#include "app_log.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#define KEY_SAMPLE_MS  10u

typedef enum
{
    KEY_ST_IDLE = 0,
    KEY_ST_DEBOUNCE,
    KEY_ST_PRESSED,
} key_state_t;

typedef struct
{
    key_state_t state;
    TickType_t  t_enter;
    bool        long_fired;
} key_ctx_t;

static key_ctx_t s_key[APP_KEY_NUM];
static uint8_t   s_level_bits;          /* 稳定电平快照: bit0=KEY1 bit1=KEY2 */

static void level_set(uint32_t id, bool pressed)
{
    if (pressed)
    {
        s_level_bits |= (uint8_t)(1u << id);
    }
    else
    {
        s_level_bits &= (uint8_t)~(1u << id);
    }
}

static void key_fsm_tick(void)
{
    TickType_t now = xTaskGetTickCount();

    for (uint32_t i = 0; i < APP_KEY_NUM; i++)
    {
        key_ctx_t *k = &s_key[i];
        bool down = port_key_pressed((uint8_t)i);
        TickType_t held = now - k->t_enter;

        switch (k->state)
        {
        case KEY_ST_IDLE:
            if (down)
            {
                k->state = KEY_ST_DEBOUNCE;
                k->t_enter = now;
            }
            break;

        case KEY_ST_DEBOUNCE:
            if (down)
            {
                if (held >= (TickType_t)param_get(PID_KEY_DEBOUNCE_MS))
                {
                    k->state = KEY_ST_PRESSED;
                    k->t_enter = now;
                    k->long_fired = false;
                    level_set(i, true);
                    rtos_key_evt_t e = { (uint8_t)i, KEY_EVT_PRESS };
                    if (xQueueSend(app_rtos_q_key(), &e, 0) != pdTRUE)
                    {
                        LOG_W("key", "evt queue full, PRESS dropped");
                    }
                }
            }
            else
            {
                k->state = KEY_ST_IDLE;
            }
            break;

        case KEY_ST_PRESSED:
            if (down)
            {
                if (!k->long_fired &&
                    held >= (TickType_t)param_get(PID_KEY_LONG_MS)) {
                    k->long_fired = true;
                    rtos_key_evt_t e = { (uint8_t)i, KEY_EVT_LONG_PRESS };
                    if (xQueueSend(app_rtos_q_key(), &e, 0) != pdTRUE)
                    {
                        LOG_W("key", "evt queue full, LONG dropped");
                    }
                }
            }
            else if (held >= (TickType_t)param_get(PID_KEY_DEBOUNCE_MS))
            {
                k->state = KEY_ST_IDLE;
                k->t_enter = now;
                level_set(i, false);
                rtos_key_evt_t e = { (uint8_t)i, KEY_EVT_RELEASE };
                xQueueSend(app_rtos_q_key(), &e, 0);
            }
            break;

        default:
            k->state = KEY_ST_IDLE;
            break;
        }
    }
}

/* --- 任务体：创建集中在 app_rtos_main，模块只提供入口 --- */
void app_key_task(void *pv)
{
    (void)pv;
    TickType_t wake = xTaskGetTickCount();

    for (;;)
    {
        vTaskDelayUntil(&wake, pdMS_TO_TICKS(KEY_SAMPLE_MS));
        key_fsm_tick();
    }
}

bool app_key_pressed_raw(key_id_t id)
{
    /* 单字节对齐读 = 原子；写者唯一(TaskKey)，无需锁 */
    return (id < APP_KEY_NUM) && ((s_level_bits & (uint8_t)(1u << id)) != 0u);
}

uint8_t app_key_level_bits(void)
{
    return s_level_bits;
}

void app_key_init(void)
{
    for (uint32_t i = 0; i < APP_KEY_NUM; i++)
    {
        s_key[i].state = KEY_ST_IDLE;
        s_key[i].t_enter = 0u;
        s_key[i].long_fired = false;
    }
    s_level_bits = 0u;
}

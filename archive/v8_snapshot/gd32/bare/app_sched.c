/**
 * ============================================================================
 *  app_sched.c — 协作调度器实现
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 到期判断用减法 (now - last >= period)：天然免疫 tick 回绕，
 *      直接比 now>=deadline 会在 49.7 天后全部停摆——经典坑。
 *   2. s_irq_pending 用 volatile：中断置位/主循环清零，单字节读改写在这里
 *      是安全的；若变成多字节共享数据则必须另加临界区。
 * ============================================================================
 */
#include "app_sched.h"
#include "app_port.h"

#define APP_SCHED_MAX 16u

static const app_task_t *s_tab[APP_SCHED_MAX];
static uint32_t          s_cnt;
static uint32_t          s_last[APP_SCHED_MAX];

static volatile bool     s_irq_pending = false;
static app_sched_fn_t    s_irq_fn      = NULL;

void app_sched_init(void)
{
    s_cnt         = 0;
    s_irq_fn      = NULL;
    s_irq_pending = false;
}

void app_sched_reg(const app_task_t *task)
{
    if (task != NULL && task->fn != NULL && s_cnt < APP_SCHED_MAX)
    {
        s_tab[s_cnt]  = task;
        s_last[s_cnt] = port_time_ms();
        s_cnt++;
    }
}

void app_sched_arm_irq_task(app_sched_fn_t fn)
{
    s_irq_fn = fn;
}

void app_sched_kick_irq(void)
{
    s_irq_pending = true;
}

uint32_t app_sched_now_ms(void)
{
    return port_time_ms();
}

void app_sched_poll(void)
{
    if (s_irq_pending && s_irq_fn != NULL)
    {
        s_irq_pending = false;
        s_irq_fn();
    }

    uint32_t now = port_time_ms();
    for (uint32_t i = 0; i < s_cnt; i++)
    {
        if ((now - s_last[i]) >= s_tab[i]->period_ms)
        {
            s_last[i] = now;
            s_tab[i]->fn();
        }
    }
}

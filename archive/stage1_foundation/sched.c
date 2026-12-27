/**
 * ============================================================================
 *  sched.c — 协作调度器实现
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 时间片算法: now - last_run >= period 即到期，跑完把 last_run 对齐到 now。
 *      用减法比较（不用 now>=deadline）是为了规避 32 位 tick 回绕问题。
 *   2. volatile 的 s_irq_pending: 中断里置位、主循环里读取，跨执行流共享
 *      的单一标志，volatile 足够（不需要关中断——写一次布尔位是原子的）。
 * ============================================================================
 */
#include "sched.h"
#include "stm32f4xx_hal.h"

#define SCHED_MAX_TASKS 16u

static const sched_task_t *s_tasks[SCHED_MAX_TASKS];
static uint32_t            s_task_cnt;
static uint32_t            s_last_run[SCHED_MAX_TASKS];

static volatile bool       s_irq_pending = false;
static sched_fn_t          s_irq_fn      = NULL;

void sched_init(void)
{
    s_task_cnt   = 0;
    s_irq_fn     = NULL;
    s_irq_pending = false;
}

void sched_reg(const sched_task_t *task)
{
    if (task != NULL && task->fn != NULL && s_task_cnt < SCHED_MAX_TASKS) {
        s_tasks[s_task_cnt]    = task;
        s_last_run[s_task_cnt] = HAL_GetTick();
        s_task_cnt++;
    }
}

void sched_arm_irq_task(sched_fn_t fn)
{
    s_irq_fn = fn;
}

void sched_kick_irq_task(void)
{
    s_irq_pending = true;
}

uint32_t sched_now_ms(void)
{
    return HAL_GetTick();
}

void sched_poll(void)
{
    uint32_t now;
    uint32_t i;

    /* 中断任务优先：EtherCAT 周期抖动优先级最高 */
    if (s_irq_pending && s_irq_fn != NULL) {
        s_irq_pending = false;
        s_irq_fn();
    }

    now = HAL_GetTick();
    for (i = 0; i < s_task_cnt; i++) {
        if ((now - s_last_run[i]) >= s_tasks[i]->period_ms) {
            s_last_run[i] = now;
            s_tasks[i]->fn();
        }
    }
}

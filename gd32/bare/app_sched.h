/**
 * ============================================================================
 *  app_sched.h — 协作调度器：时间片轮询 + 函数指针任务表
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 任务 = {名字, 周期, 回调}，模块 init 时登记；主循环永不修改任务表。
 *   2. 任务纪律：跑完就回，禁止阻塞等待。
 *   3. 中断触发型任务（S4 EtherCAT 周期）：ISR 置标志 -> poll 优先派发。
 * ============================================================================
 */
#ifndef APP_SCHED_H
#define APP_SCHED_H

#include <stdbool.h>
#include <stdint.h>

typedef void (*app_sched_fn_t)(void);

typedef struct
{
    const char     *name;
    uint32_t        period_ms;
    app_sched_fn_t  fn;
} app_task_t;

void     app_sched_init(void);
void     app_sched_reg(const app_task_t *task);
void     app_sched_poll(void);

/* 中断型任务（V3 起 EtherCAT 周期使用） */
void     app_sched_arm_irq_task(app_sched_fn_t fn);
void     app_sched_kick_irq(void);     /* ISR 中调用 */

uint32_t app_sched_now_ms(void);

#endif /* APP_SCHED_H */

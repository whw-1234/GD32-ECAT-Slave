/**
 * ============================================================================
 *  sched.h — 协作调度器：时间片轮询 + 函数指针任务表
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 每个"任务"= {周期, 回调函数}，全部登记在一张表里——新增功能
 *      = 加一行注册，主循环永不修改。
 *   2. 主循环调 sched_poll()：到期的任务按登记顺序执行；任务必须"跑完就回"，
 *      绝不允许阻塞等待——这是协作调度的唯一纪律。
 *   3. S4 的 EtherCAT 周期任务不吃时间片，由 ESC 中断置标志后
 *      sched_irq_task() 优先派发，保证 1ms 周期抖动最小。
 * ============================================================================
 */
#ifndef SCHED_H
#define SCHED_H

#include <stdbool.h>
#include <stdint.h>

typedef void (*sched_fn_t)(void);

typedef struct {
    const char *name;       /* 任务名，联调时可打印 */
    uint32_t    period_ms;  /* 执行周期 */
    sched_fn_t  fn;         /* 任务函数指针 */
} sched_task_t;

void sched_init(void);
void sched_reg(const sched_task_t *task);   /* 各模块 init 时登记自己的任务 */
void sched_poll(void);                      /* 主循环里反复调用 */

/* 中断触发型任务：置标志后由 poll 优先执行（S4 EtherCAT 用） */
void sched_arm_irq_task(sched_fn_t fn);
void sched_kick_irq_task(void);             /* 中断里调用（ISR 安全） */

uint32_t sched_now_ms(void);

#endif /* SCHED_H */

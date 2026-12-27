/**
 * ============================================================================
 *  app_rtos.h — RTOS 基础设施：队列/互斥量的唯一登记处 + 任务参数表
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 所有队列/互斥量集中在这里创建——谁跟谁通信，一张表看全。
 *   2. 任务不做任何"资源创建"，只消费 main 在调度器启动前造好的对象
 *      （RTOS 铁律：内核对象先于使用者存在）。
 *   3. 本项目的并发哲学：**所有权优先于锁**——状态只有一个写者(TaskApp)；
 *      任务间传数据只走队列；锁只用在两处（日志口互斥量、过程映像快照
 *      临界区），理由见 README 并发矩阵。
 * ============================================================================
 */
#ifndef APP_RTOS_H
#define APP_RTOS_H

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

/* --- 事件类型：TaskKey -> TaskApp 的按键事件（队列载荷） --- */
typedef struct {
    uint8_t key_id;         /* key_id_t */
    uint8_t evt;            /* key_evt_t */
} rtos_key_evt_t;

/* --- 访问器（模块只拿句柄，不见创建细节） --- */
QueueHandle_t     app_rtos_q_key(void);       /* 按键事件 -> TaskApp   */
QueueHandle_t     app_rtos_q_buzz(void);      /* 蜂鸣请求 -> TaskBuzz  */
SemaphoreHandle_t app_rtos_mtx_log(void);     /* 日志行原子输出         */

void app_rtos_objects_init(void);            /* 调度器启动前调用一次   */

/* --- FreeRTOS 契约钩子（在 app_rtos.c 实现） --- */
void vApplicationMallocFailedHook(void);
void vApplicationStackOverflowHook(TaskHandle_t task, char *name);
void vAssertCalled(unsigned long line, const char *file);
void Error_Handler(void);

#endif /* APP_RTOS_H */

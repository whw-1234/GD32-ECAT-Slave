/**
 * ============================================================================
 *  app_rtos.c — RTOS 基础设施实现 + FreeRTOS 契约钩子
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 三个钩子(断言/栈溢出/malloc失败)不是可选装饰——工业固件里它们是
 *      "配置错误的第一报警器"，全都立刻进 FAULT 并留日志。
 *   2. 队列深度取舍：按键事件 8 深(连按不丢)、蜂鸣请求 4 深(请求有节拍，
 *      堆积无意义, 满了丢弃新请求)——深度反映"上游爆发 vs 下游节拍"。
 * ============================================================================
 */
#include "app_rtos.h"
#include "app_log.h"

static QueueHandle_t     s_q_key;
static QueueHandle_t     s_q_buzz;
static SemaphoreHandle_t s_mtx_log;

void app_rtos_objects_init(void)
{
    s_q_key  = xQueueCreate(8u, sizeof(rtos_key_evt_t));
    s_q_buzz = xQueueCreate(4u, sizeof(uint8_t));
    s_mtx_log = xSemaphoreCreateMutex();
    configASSERT(s_q_key != NULL);
    configASSERT(s_q_buzz != NULL);
    configASSERT(s_mtx_log != NULL);
}

QueueHandle_t app_rtos_q_key(void)       { return s_q_key;  }
QueueHandle_t app_rtos_q_buzz(void)      { return s_q_buzz; }
SemaphoreHandle_t app_rtos_mtx_log(void) { return s_mtx_log; }

/* ---------------- FreeRTOS 契约钩子 ---------------- */

void vApplicationMallocFailedHook(void)
{
    LOG_E("rtos", "malloc failed!");
    Error_Handler();
}

void vApplicationStackOverflowHook(TaskHandle_t task, char *name)
{
    (void)task;
    LOG_E("rtos", "stack overflow: %s", (name != NULL) ? name : "?");
    Error_Handler();
}

void vAssertCalled(unsigned long line, const char *file)
{
    LOG_E("rtos", "assert %s:%lu", file, line);
    __disable_irq();
    while (1) {
    }
}

void Error_Handler(void)
{
    /* 致命错误统一入口(RTOS 版): 留一句日志后停机，调试器可接管 */
    LOG_E("rtos", "fatal error, halt");
    __disable_irq();
    while (1) {
    }
}

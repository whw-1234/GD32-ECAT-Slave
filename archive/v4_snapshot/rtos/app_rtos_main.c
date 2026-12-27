/**
 * ============================================================================
 *  app_rtos_main.c — 任务/对象总装（调度器启动点）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 启动三段式: 造内核对象(app_rtos_objects_init) → 建任务(本文件
 *      任务表) → 启动调度器(不再返回)。
 *   2. 任务表: 名字/优先级/栈全部在这——调并发问题先看这张表。
 *   3. main() 的驱动层初始化(时钟/串口)必须先于本文件全部动作——
 *      modules_init 里的 buzz_out 会直接操作硬件，顺序错了就是裸寄存器访问；
 *      HAL 时间基在 RTOS 版迁到 TIM7(SysTick 归 FreeRTOS)，见 README。
 * ============================================================================
 */
#include "app_rtos_main.h"
#include "app_rtos.h"
#include "app_log.h"
#include "app_key.h"
#include "app_buzzer.h"
#include "app_ecat.h"
#include "app_main.h"
#include "app_wdg.h"
#include "FreeRTOS.h"
#include "task.h"

/* ---------------- 任务表：唯一登记处 ---------------- */
typedef struct {
    const char    *name;
    TaskFunction_t fn;
    UBaseType_t    prio;        /* 数值越大越高 */
    uint16_t       stack_words;
} rtos_task_desc_t;

static const rtos_task_desc_t s_tasks[] = {
    { "ecat",  app_ecat_task,   4u, 512u },   /* 最高: 周期实时 */
    { "app",   app_main_task,   3u, 512u },   /* 决策 */
    { "key",   app_key_task,    2u, 256u },   /* 10ms 采样 */
    { "buzz",  app_buzzer_task, 1u, 256u },   /* 节拍执行 */
    { "wdg",   app_wdg_task,    1u, 256u },   /* 最低: 活性检查喂狗 */
};

void app_rtos_start(void)
{
    app_rtos_objects_init();

    for (uint32_t i = 0; i < sizeof(s_tasks) / sizeof(s_tasks[0]); i++) {
        BaseType_t ok = xTaskCreate(s_tasks[i].fn, s_tasks[i].name,
                                    s_tasks[i].stack_words, NULL,
                                    s_tasks[i].prio, NULL);
        configASSERT(ok == pdPASS);
    }
    LOG_I("rtos", "scheduler starting (%u tasks)", (unsigned)(sizeof(s_tasks) / sizeof(s_tasks[0])));

    vTaskStartScheduler();      /* 不再返回 */
}

/* ---- 各模块 init（任务体第一行各自调用）: 见各模块 task 函数 ---- */
void app_rtos_modules_init(void)
{
    app_key_init();             /* 按键状态上下文复位 */
    app_buzzer_init();          /* 蜂鸣器无状态, 留接口对称 */
}

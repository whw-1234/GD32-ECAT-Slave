/**
 * ============================================================================
 *  app_buzzer.c — 蜂鸣器任务化：请求队列 + 独占节拍
 * ----------------------------------------------------------------------------
 *  相对裸机版的变化:
 *   1. 裸机版用 10ms 轮询任务走节拍；RTOS 版蜂鸣器任务**阻塞等请求**，
 *      收到请求才醒、节拍用 vTaskDelayUntil——无请求时零 CPU 占用，
 *      这是 RTOS 相对轮询的本质优势。
 *   2. port_beep_set 现在只有一个调用者(TaskBuzz)——硬件独占，
 *      主站请求和本地按键请求都汇入队列，无竞争。
 * ============================================================================
 */
#include "app_buzzer.h"
#include "app_port.h"
#include "app_rtos.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#define BUZZ_ON_MS    80u
#define BUZZ_OFF_MS   120u
#define BUZZ_LONG_MS  1000u

typedef struct
{
    uint8_t  beeps;
    uint32_t on_ms;
    uint32_t off_ms;
} buzz_step_t;

static const buzz_step_t s_table[BUZZ_NUM] = {
    { 1u, BUZZ_ON_MS,   0u           },      /* BUZZ_ONCE   */
    { 2u, BUZZ_ON_MS,   BUZZ_OFF_MS  },      /* BUZZ_DOUBLE */
    { 1u, BUZZ_LONG_MS, 0u           },      /* BUZZ_LONG   */
};

static void buzz_out(bool on)
{
    port_beep_set(on);
}

void app_buzzer_task(void *pv)
{
    (void)pv;
    uint8_t mode;

    for (;;)
    {
        if (xQueueReceive(app_rtos_q_buzz(), &mode, portMAX_DELAY) != pdTRUE)
        {
            continue;
        }
        if (mode >= BUZZ_NUM)
        {
            continue;
        }
        const buzz_step_t *st = &s_table[mode];
        TickType_t wake = xTaskGetTickCount();

        for (uint8_t left = st->beeps; left > 0u; left--)
        {
            buzz_out(true);
            vTaskDelayUntil(&wake, pdMS_TO_TICKS(st->on_ms));
            buzz_out(false);
            if (left > 1u && st->off_ms > 0u)
            {
                vTaskDelayUntil(&wake, pdMS_TO_TICKS(st->off_ms));
            }
        }
    }
}

void app_buzzer_init(void)
{
    /* RTOS 版蜂鸣器无静态上下文(节拍在任务栈里)，init 仅为接口对称 */
    buzz_out(false);
}

void app_buzzer_play(buzz_mode_t mode)
{
    /* 请求满则丢弃并静默——蜂鸣提示音丢弃无害，不值得阻塞调用者 */
    (void)xQueueSend(app_rtos_q_buzz(), (const void *)&mode, 0);
}

void app_buzzer_stop(void)
{
    /* 先清空队列再静音：否则残留请求会让 TaskBuzz 醒来后重新响。
     * xQueueReset 只允许任务上下文调用——stop 本就只在任务里用。 */
    (void)xQueueReset(app_rtos_q_buzz());
    buzz_out(false);
}

/**
 * ============================================================================
 *  app_buzzer.c — 蜂鸣器实现（模式表驱动）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 发声模式压成一张 struct 表：{几响, 响多久, 停多久}。新增报警样式
 *      = 加一行表项；播放器只认表不认模式含义——表驱动的好处。
 *   2. 全程非阻塞：蜂鸣器 10ms 任务里走"节拍器"，响/停切换按时间推进；
 *      S2 的故障分级报警直接映射到这张表。
 * ============================================================================
 */
#include "app_buzzer.h"
#include "board.h"
#include "sched.h"
#include "stm32f4xx_hal.h"

#define BUZZ_ON_MS    80u
#define BUZZ_OFF_MS   120u
#define BUZZ_LONG_MS  1000u

typedef struct {
    uint8_t  beeps;         /* 响几声 */
    uint32_t on_ms;
    uint32_t off_ms;        /* 声与声之间的间隔 */
} buzz_step_t;

static const buzz_step_t s_table[BUZZ_NUM] = {
    { 1u, BUZZ_ON_MS,   0 },            /* BUZZ_ONCE   */
    { 2u, BUZZ_ON_MS,   BUZZ_OFF_MS },  /* BUZZ_DOUBLE */
    { 1u, BUZZ_LONG_MS, 0 },            /* BUZZ_LONG   */
};

static const buzz_step_t *s_cur;        /* 正在播放的模式 */
static uint8_t            s_beep_left;  /* 剩余响数 */
static bool               s_is_on;
static uint32_t           s_seg_left;   /* 当前响/停段剩余的节拍数(10ms/格) */

static inline void buzz_out(bool on)
{
    HAL_GPIO_WritePin(BUZZ_PORT, BUZZ_PIN, on ? GPIO_PIN_SET : GPIO_PIN_RESET);
    s_is_on = on;
}

static void buzz_task(void)
{
    if (s_cur == NULL) {
        return;
    }
    if (s_seg_left > 0u) {              /* 当前段未走完，只倒数 */
        s_seg_left--;
        return;
    }

    /* 一段走完 -> 切换响/停 */
    if (s_is_on) {
        s_beep_left--;
        if (s_beep_left == 0u) {
            s_cur = NULL;               /* 播完 */
        }
        buzz_out(false);
        s_seg_left = (s_cur != NULL) ? s_cur->off_ms / 10u : 0u;
    } else {
        buzz_out(true);
        s_seg_left = s_cur->on_ms / 10u;
    }
}

void app_buzzer_init(void)
{
    GPIO_InitTypeDef gpio = {0};
    static const sched_task_t s_task = { "buzzer", 10u, buzz_task };

    BUZZ_GPIO_CLK_EN();
    gpio.Pin   = BUZZ_PIN;
    gpio.Mode  = GPIO_MODE_OUTPUT_PP;
    gpio.Pull  = GPIO_NOPULL;
    gpio.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(BUZZ_PORT, &gpio);
    buzz_out(false);

    sched_reg(&s_task);
}

void app_buzzer_play(buzz_mode_t mode)
{
    if (mode < BUZZ_NUM) {
        s_cur       = &s_table[mode];
        s_beep_left = s_table[mode].beeps;
        s_seg_left  = 0u;
        buzz_out(false);
    }
}

void app_buzzer_stop(void)
{
    s_cur = NULL;
    buzz_out(false);
}

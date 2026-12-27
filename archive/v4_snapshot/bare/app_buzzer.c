/**
 * ============================================================================
 *  app_buzzer.c — 蜂鸣器实现（模式表 + 节拍器）
 * ----------------------------------------------------------------------------
 *  要点:
 *   1. 发声模式 = 表 {响几声, 响多久, 间隔}；新增报警样式 = 加一行表项。
 *   2. 非阻塞：10ms 任务走节拍，一格=10ms；播放期间再来 play 直接换曲。
 * ============================================================================
 */
#include "app_buzzer.h"
#include "app_port.h"
#include "app_sched.h"

#define BUZZ_ON_MS    80u
#define BUZZ_OFF_MS   120u
#define BUZZ_LONG_MS  1000u

typedef struct {
    uint8_t  beeps;
    uint32_t on_ms;
    uint32_t off_ms;
} buzz_step_t;

static const buzz_step_t s_table[BUZZ_NUM] = {
    { 1u, BUZZ_ON_MS,   0u           },      /* BUZZ_ONCE   */
    { 2u, BUZZ_ON_MS,   BUZZ_OFF_MS  },      /* BUZZ_DOUBLE */
    { 1u, BUZZ_LONG_MS, 0u           },      /* BUZZ_LONG   */
};

static const buzz_step_t *s_cur;
static uint8_t            s_left;           /* 剩余响数 */
static bool               s_on;
static uint32_t           s_seg;            /* 当前段剩余节拍数(10ms/格) */

static void buzz_out(bool on)
{
    port_beep_set(on);
    s_on = on;
}

static void buzz_task(void)
{
    if (s_cur == NULL) {
        return;
    }
    if (s_seg > 0u) {
        s_seg--;
        return;
    }

    if (s_on) {                             /* 一声结束 */
        s_left--;
        if (s_left == 0u) {
            s_cur = NULL;
        }
        buzz_out(false);
        s_seg = (s_cur != NULL) ? s_cur->off_ms / 10u : 0u;
    } else {                                /* 开始一声 */
        buzz_out(true);
        s_seg = s_cur->on_ms / 10u;
    }
}

void app_buzzer_init(void)
{
    static const app_task_t task = { "buzzer", 10u, buzz_task };

    buzz_out(false);
    app_sched_reg(&task);
}

void app_buzzer_play(buzz_mode_t mode)
{
    if (mode < BUZZ_NUM) {
        s_cur   = &s_table[mode];
        s_left  = s_table[mode].beeps;
        s_seg   = 0u;
        buzz_out(false);
    }
}

void app_buzzer_stop(void)
{
    s_cur = NULL;
    buzz_out(false);
}

/**
 * ============================================================================
 *  app_key.c — 按键状态机实现
 * ----------------------------------------------------------------------------
 *  状态机（每键独立，10ms 采样一次，由调度器驱动）:
 *
 *    IDLE ──按下──> DEBOUNCE ──稳定按下──> PRESSED ──释放──> DEBOUNCE ──> IDLE
 *                        │持续按下超过 KEY_LONG_MS│              │读数又跳变│
 *                        └──> 产生 LONG_PRESS ────┘            └─回 IDLE─┘
 *
 *  要点:
 *   1. 消抖放进状态机（连续 N 次采样一致才确认），而不是"按下后延时 10ms"——
 *      前者在任何抖动模式下都成立，后者只是碰运气。
 *   2. 事件通过函数指针回调上抛，按键模块不知道蜂鸣器/显示的存在——
 *      方向永远是从下往上"通知"，从上往下"调用"。
 * ============================================================================
 */
#include "app_key.h"
#include "board.h"
#include "sched.h"
#include "stm32f4xx_hal.h"

#define KEY_DEBOUNCE_MS   30u      /* 30ms = 3 次采样一致 */
#define KEY_LONG_MS       1000u

typedef enum {
    KEY_ST_IDLE = 0,
    KEY_ST_DEBOUNCE,
    KEY_ST_PRESSED,
} key_state_t;

typedef struct {
    GPIO_TypeDef *port;
    uint16_t      pin;
    key_state_t   state;
    uint32_t      t_stamp;      /* 进入当前状态的时刻 */
} key_ctx_t;

static key_ctx_t s_keys[KEY_NUM] = {
    { KEY1_PORT, KEY1_PIN, KEY_ST_IDLE, 0 },
    { KEY2_PORT, KEY2_PIN, KEY_ST_IDLE, 0 },
};

static key_cb_t s_cb;

static bool key_is_down(const key_ctx_t *k)
{
    return HAL_GPIO_ReadPin(k->port, k->pin) == GPIO_PIN_RESET;
}

static void key_task(void)
{
    uint32_t now = HAL_GetTick();
    uint32_t i;

    for (i = 0; i < KEY_NUM; i++) {
        key_ctx_t *k = &s_keys[i];
        uint32_t   held = now - k->t_stamp;

        switch (k->state) {
        case KEY_ST_IDLE:
            if (key_is_down(k)) {
                k->state  = KEY_ST_DEBOUNCE;
                k->t_stamp = now;
            }
            break;

        case KEY_ST_DEBOUNCE:
            if (key_is_down(k)) {
                if (held >= KEY_DEBOUNCE_MS) {
                    k->state = KEY_ST_PRESSED;
                    k->t_stamp = now;
                    if (s_cb != NULL) {
                        s_cb((key_id_t)i, KEY_EVT_PRESS);
                    }
                }
            } else {
                k->state = KEY_ST_IDLE;     /* 抖动，当作没按 */
            }
            break;

        case KEY_ST_PRESSED:
            if (key_is_down(k)) {
                if (held == KEY_LONG_MS) {          /* == 只报一次 */
                    if (s_cb != NULL) {
                        s_cb((key_id_t)i, KEY_EVT_LONG_PRESS);
                    }
                }
            } else if (held >= KEY_DEBOUNCE_MS) {
                k->state = KEY_ST_IDLE;
                k->t_stamp = now;
                if (s_cb != NULL) {
                    s_cb((key_id_t)i, KEY_EVT_RELEASE);
                }
            } else {
                k->state = KEY_ST_DEBOUNCE;         /* 松开抖动区 */
            }
            break;

        default:
            k->state = KEY_ST_IDLE;
            break;
        }
    }
}

void app_key_init(key_cb_t cb)
{
    GPIO_InitTypeDef gpio = {0};
    static const sched_task_t s_key_task = { "key", 10u, key_task };

    KEY_GPIO_CLK_EN();
    gpio.Pin  = KEY1_PIN | KEY2_PIN;
    gpio.Mode = GPIO_MODE_INPUT;
    gpio.Pull = GPIO_NOPULL;                /* 板载 4.7K 上拉，MCU 浮空 */
    HAL_GPIO_Init(KEY1_PORT, &gpio);

    s_cb = cb;
    sched_reg(&s_key_task);
}

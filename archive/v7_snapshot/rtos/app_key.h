/**
 * ============================================================================
 *  app_key.h — 按键任务：状态机 + 事件入队 + 电平快照
 * ----------------------------------------------------------------------------
 *  状态机（每键独立，10ms 采样）:
 *    IDLE --按下--> DEBOUNCE --稳定--> PRESSED --释放--> IDLE
 *                        \\__抖动--> IDLE        \\__按住超时--> LONG_PRESS(仅一次)
 * ============================================================================
 */
#ifndef APP_KEY_H
#define APP_KEY_H

#include <stdbool.h>
#include <stdint.h>

typedef enum
{
    KEY_ID_1 = 0,           /* BUTTON1 (PC2) */
    KEY_ID_2,               /* BUTTON2 (PC3) */
} key_id_t;

typedef enum
{
    KEY_EVT_PRESS = 0,
    KEY_EVT_RELEASE,
    KEY_EVT_LONG_PRESS,
} key_evt_t;


#define APP_KEY_NUM 2u  /* 按键数，与原理图 BUTTON1/2 对应 */

/* RTOS 版: 事件改走队列(TaskKey->TaskApp)，不再用回调；
 * 任务体 app_key_task 由 app_rtos_main 统一创建。 */
void app_key_init(void);
void app_key_task(void *pv);
bool app_key_pressed_raw(key_id_t id);   /* 当前稳定电平（消抖后），供过程映像采样 */
uint8_t app_key_level_bits(void);        /* 全部按键电平快照（一次性读，保证同拍） */

#endif /* APP_KEY_H */

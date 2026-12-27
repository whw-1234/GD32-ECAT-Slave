/**
 * ============================================================================
 *  app_key.h — 按键模块：状态机 + 事件回调
 * ============================================================================
 */
#ifndef APP_KEY_H
#define APP_KEY_H

#include <stdint.h>

typedef enum {
    KEY_ID_1 = 0,           /* BUTTON1 (PC2) */
    KEY_ID_2,               /* BUTTON2 (PC3) */
} key_id_t;

typedef enum {
    KEY_EVT_PRESS = 0,      /* 稳定按下（消抖后） */
    KEY_EVT_RELEASE,        /* 稳定释放 */
    KEY_EVT_LONG_PRESS,     /* 按住超过 KEY_LONG_MS（只报一次） */
} key_evt_t;

typedef void (*key_cb_t)(key_id_t id, key_evt_t evt);

void app_key_init(key_cb_t cb);   /* 注册事件回调，回调在调度器上下文执行 */

#endif /* APP_KEY_H */

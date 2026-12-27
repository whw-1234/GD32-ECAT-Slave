/**
 * ============================================================================
 *  app_buzzer.h — 蜂鸣器：模式表驱动，非阻塞
 * ============================================================================
 */
#ifndef APP_BUZZER_H
#define APP_BUZZER_H

#include <stdint.h>

typedef enum {
    BUZZ_ONCE = 0,      /* 单响短音 */
    BUZZ_DOUBLE,        /* 双响 */
    BUZZ_LONG,          /* 长鸣 1s */
    BUZZ_NUM,
} buzz_mode_t;

void app_buzzer_init(void);
void app_buzzer_play(buzz_mode_t mode);    /* 非阻塞，模式表按节拍自动执行 */
void app_buzzer_stop(void);

#endif /* APP_BUZZER_H */

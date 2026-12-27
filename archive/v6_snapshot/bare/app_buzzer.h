/**
 * ============================================================================
 *  app_buzzer.h — 蜂鸣器：模式表驱动，非阻塞
 * ============================================================================
 */
#ifndef APP_BUZZER_H
#define APP_BUZZER_H

typedef enum {
    BUZZ_ONCE = 0,      /* 单响 */
    BUZZ_DOUBLE,        /* 双响 */
    BUZZ_LONG,          /* 长鸣 1s */
    BUZZ_NUM,
} buzz_mode_t;

void app_buzzer_init(void);
void app_buzzer_play(buzz_mode_t mode);
void app_buzzer_stop(void);

#endif /* APP_BUZZER_H */

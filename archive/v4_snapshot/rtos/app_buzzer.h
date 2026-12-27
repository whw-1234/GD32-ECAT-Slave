/**
 * ============================================================================
 *  app_buzzer.h — 蜂鸣器任务：请求队列 + 独占节拍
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

/* RTOS 版: play() 入队(TaskApp/TaskECat 都可调)，节拍由 TaskBuzz 执行；
 * 硬件 port_beep_set 只被 TaskBuzz 一个任务调用——独占，无竞争。 */
void app_buzzer_init(void);
void app_buzzer_task(void *pv);
void app_buzzer_play(buzz_mode_t mode);  /* 非阻塞入队，队列满则丢弃 */
void app_buzzer_stop(void);              /* 清队列+静音，任务上下文调用 */

#endif /* APP_BUZZER_H */

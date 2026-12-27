/**
 * ============================================================================
 *  app_log.h — 日志前端：级别过滤 + 统一格式
 * ----------------------------------------------------------------------------
 *  要点: 全项目统一 LOG_x 宏打日志；传输走 port_log_out，前端不关心物理口。
 * ============================================================================
 */
#ifndef APP_LOG_H
#define APP_LOG_H

typedef enum
{
    LOG_LEVEL_DEBUG = 0,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERROR,
} log_level_t;

void        app_log_init(void);
void        app_log_set_level(log_level_t lv);
log_level_t app_log_get_level(void);
void        app_log_write(log_level_t lv, const char *tag, const char *fmt, ...)
                 __attribute__((format(printf, 3, 4)));

#define LOG_D(tag, ...) app_log_write(LOG_LEVEL_DEBUG, tag, __VA_ARGS__)
#define LOG_I(tag, ...) app_log_write(LOG_LEVEL_INFO,  tag, __VA_ARGS__)
#define LOG_W(tag, ...) app_log_write(LOG_LEVEL_WARN,  tag, __VA_ARGS__)
#define LOG_E(tag, ...) app_log_write(LOG_LEVEL_ERROR, tag, __VA_ARGS__)

#endif /* APP_LOG_H */
